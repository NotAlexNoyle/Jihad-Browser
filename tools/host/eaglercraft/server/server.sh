#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# server.sh up|down|status|check|fetch|cmd COMMAND -- the Eaglercraft test server of cavekit-eaglercraft.md R5 (T-669),
# host side. One Paper 1.12.2 server with EaglercraftXServer (+ EaglerXRewind for 1.5.2, ViaVersion/ViaBackwards/
# ViaRewind for 1.8) serves the three clients of ../clients.json on one port of 192.168.1.245: ws:// and wss:// (TLS is
# told from plain HTTP by its first bytes), offline mode, a whitelist of server.json's test players only. The wss
# certificate is issued by the host's own CA (made here once, name-constrained to the LAN's /24; the device trusts it
# through cavekit-proxies-certs.md R6), never a public CA. Mojang's EULA is the owner's to accept: up refuses until
# eula.txt says so, and never starts the server before (Java runs earlier only for its version and paperclip's patch,
# neither of which starts Minecraft). Stopped by the recorded pid (checked against its command line before every
# signal), never by a pattern. up, down, check and fetch take a lock (flock on run/server.lock), so two cannot overlap.
#   up      fetch and check the files, the EULA, the address and port, the certificates, the configs; start; wait for Done
#   down    "stop" on the server's console, then TERM, then KILL, each to the recorded pid only
#   status  running or not, the EULA, the URIs, the certificates; exit 0 when running, 3 when not
#   check   everything up checks that needs no EULA (checksums, configs parsed by the server's own libraries, the chain
#           against the host CA, the port plan); starts nothing
#   fetch   server-fetch.py: the files of server.json into the host cache, checked, placed, patched
#   cmd     one line to the running server's console (e.g. `cmd kick JihadEnyo` for R5's dropped connection)
# Paths: $JIHAD_EAGLER_CACHE (default ~/.cache/jihad-eaglercraft)/server/{dl,ca,run}; Java $JIHAD_EAGLER_JAVA or
# server.json's sdkman candidate.
set -u
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../.." && pwd)"
CACHE="${JIHAD_EAGLER_CACHE:-$HOME/.cache/jihad-eaglercraft}"; SRV="$CACHE/server"
RUN="$SRV/run"; CA="$SRV/ca"; TLS="$RUN/tls"; PIDF="$RUN/server.pid"; FIFO="$RUN/console.fifo"; OUT="$RUN/logs/console.out"
JAR="$RUN/cache/patched_1.12.2.jar"
mf() { python3 -I -c 'import json,sys; print(json.load(open(sys.argv[1]))[sys.argv[2]])' "$HERE/server.json" "$1"; }
ADDR="$(mf address)"; PORT="$(mf port)"; JAVA="${JIHAD_EAGLER_JAVA:-$HOME/.sdkman/candidates/java/$(mf java)/bin/java}"
NEIGHBOUR="${ADDR%.*}.1"; [ "$NEIGHBOUR" = "$ADDR" ] && NEIGHBOUR="${ADDR%.*}.2"
JOPTS=(-Xms512M -Xmx1G -XX:+UseG1GC -Djava.awt.headless=true -Dfile.encoding=UTF-8 -DPaper.IgnoreJavaVersion=true
       -Deaglerxserver.configFormat=yml -Dlog4j2.formatMsgNoLookups=true)

say() { echo "server: $*"; }

# The recorded pid, alive, and running our patched jar: then PID is set. Nothing else is ever signalled.
running() {
  PID=""; [ -s "$PIDF" ] || return 1
  local p; p="$(cat "$PIDF")"
  case "$p" in ''|*[!0-9]*) return 1;; esac
  kill -0 "$p" 2>/dev/null || return 1
  tr '\0' '\n' < "/proc/$p/cmdline" 2>/dev/null | grep -qxF -- "$JAR" || return 1
  PID="$p"
}
# PID still alive and still this server's jar: checked again right before every signal.
same_server() { kill -0 "$PID" 2>/dev/null && tr '\0' '\n' < "/proc/$PID/cmdline" 2>/dev/null | grep -qxF -- "$JAR"; }
# Java binds an IPv4 address as an IPv4-mapped IPv6 socket where IPv6 is on: ss shows [::ffff:A]:P.
listening() { ss -ltnH "( sport = :$PORT )" 2>/dev/null | grep -qF -e " $ADDR:$PORT " -e "[::ffff:$ADDR]:$PORT "; }

java_ok() {
  [ -x "$JAVA" ] || { say "no Java at $JAVA (sdkman candidate $(mf java), or set JIHAD_EAGLER_JAVA)"; return 1; }
  local v; v="$("$JAVA" -XshowSettings:properties -version 2>&1 | sed -n 's/^ *java.specification.version = //p')"
  [ "${v%%.*}" -ge 17 ] 2>/dev/null || { say "$JAVA is Java $v; EaglercraftXServer needs 17 or later"; return 1; }
}

fetch() { python3 -I "$HERE/server-fetch.py" --root "$SRV" --java "$JAVA" "$@"; }

eula_ok() { [ -f "$RUN/eula.txt" ] && grep -qiE '^[[:space:]]*eula[[:space:]]*[=:][[:space:]]*true$' "$RUN/eula.txt"; }
eula_refuse() {
  mkdir -p "$RUN"
  say "Mojang's Minecraft EULA has not been accepted in this server's eula.txt, so the server was not started."
  echo "  The file, which the Minecraft server reads at every start (and would itself create, eula=false, at its first):"
  echo "    $RUN/eula.txt"
  echo "  Read https://aka.ms/MinecraftEULA . Only if you agree to it, run this one line yourself:"
  printf "    printf 'eula=true\\\\n' > '%s'\n" "$RUN/eula.txt"
  echo "  then $0 up again. No script of this repository writes that line."
}

addr_ok() {
  ip -4 -o addr show 2>/dev/null | grep -qF " $ADDR/" && return 0
  say "$ADDR is not an address of this host (ip -4 addr); the TouchPad reaches the server there"; return 1
}
port_free() {
  listening || ss -ltnH "( sport = :$PORT )" 2>/dev/null | grep -q . || return 0
  say "port $PORT is already taken: $(ss -ltnpH "( sport = :$PORT )" 2>/dev/null | head -1)"; return 1
}

# The host CA: RSA 3072, two years, a root that names no site (no subjectAltName, no extendedKeyUsage) and signs
# certificates (keyCertSign), as Jihad's CA question (cavekit-proxies-certs.md R6) and its webOS import (R4) want one.
# Name constraints (critical): the one IP address $ADDR, and DNS names only under the reserved "invalid" domain. So for a
# TLS server its key vouches for $ADDR (any port) and nothing else; `check` shows openssl refusing what it signs for any
# other address or name. A CA that fails any of that (an older /24 one, a key that is not its own, within 30 days of its
# end, half missing) is removed and made again, never reused; the device must then trust the new one.
CA_DAYS=730
ca_constraint_ok() {
  local nc; nc="$(openssl x509 -in "$CA/ca.crt" -noout -ext nameConstraints 2>/dev/null | tr -d ' ')"
  printf '%s\n' "$nc" | grep -qx 'X509v3NameConstraints:critical' && printf '%s\n' "$nc" | grep -qx 'Permitted:' \
    && ! printf '%s\n' "$nc" | grep -q '^Excluded' && [ "$(printf '%s\n' "$nc" | grep -c '^IP:')" = 1 ] \
    && printf '%s\n' "$nc" | grep -qxF "IP:$ADDR/255.255.255.255" && [ "$(printf '%s\n' "$nc" | grep -c '^DNS:')" = 1 ] \
    && printf '%s\n' "$nc" | grep -qxF 'DNS:invalid'
}
ca_ok() {
  [ -s "$CA/ca.key" ] && [ -s "$CA/ca.crt" ] || { CA_WHY="it is missing or half missing"; return 1; }
  [ "$(openssl pkey -in "$CA/ca.key" -pubout 2>/dev/null)" = "$(openssl x509 -in "$CA/ca.crt" -noout -pubkey 2>/dev/null)" ] \
    || { CA_WHY="its key is not its certificate's"; return 1; }
  ca_constraint_ok || { CA_WHY="its name constraints are not exactly IP:$ADDR/255.255.255.255 and DNS:invalid"; return 1; }
  openssl x509 -in "$CA/ca.crt" -noout -checkend 2592000 >/dev/null || { CA_WHY="it ends within 30 days"; return 1; }
}
# ca.der (what the device is offered) made again whenever it is absent or not ca.crt, and checked.
ca_der() {
  local want; want="$(openssl x509 -in "$CA/ca.crt" -noout -fingerprint -sha256)" || return 1
  [ -s "$CA/ca.der" ] && [ "$(openssl x509 -inform DER -in "$CA/ca.der" -noout -fingerprint -sha256 2>/dev/null)" = "$want" ] && return 0
  rm -f "$CA/ca.der"
  openssl x509 -in "$CA/ca.crt" -outform DER -out "$CA/ca.der" \
    && [ "$(openssl x509 -inform DER -in "$CA/ca.der" -noout -fingerprint -sha256 2>/dev/null)" = "$want" ] \
    || { rm -f "$CA/ca.der"; say "ca.der could not be made from ca.crt"; return 1; }
}
ensure_ca() {
  mkdir -p "$CA" && chmod 700 "$CA" || return 1
  if ! ca_ok; then
    if [ -e "$CA/ca.key" ] || [ -e "$CA/ca.crt" ]; then
      say "replacing the host CA ($CA_WHY); the device must trust the new one, and Remove the old one in Settings, Security"
      rm -f "$CA/ca.key" "$CA/ca.crt" "$CA/ca.der" "$CA/ca.cnf"
    fi
    cat > "$CA/ca.cnf" <<EOF
[req]
distinguished_name = dn
prompt = no
[dn]
[v3_ca]
basicConstraints = critical, CA:TRUE, pathlen:0
keyUsage = critical, keyCertSign, cRLSign
subjectKeyIdentifier = hash
nameConstraints = critical, permitted;IP:$ADDR/255.255.255.255, permitted;DNS:invalid
EOF
    ( umask 077 && openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:3072 -out "$CA/ca.key" 2>/dev/null ) || { say "no CA key made"; return 1; }
    openssl req -x509 -new -key "$CA/ca.key" -sha256 -days "$CA_DAYS" -set_serial "0x$(openssl rand -hex 16)" \
      -subj "/O=Jihad test/CN=Jihad host CA ($ADDR)" -config "$CA/ca.cnf" -extensions v3_ca -out "$CA/ca.crt" \
      || { rm -f "$CA/ca.key" "$CA/ca.crt"; say "no CA certificate made"; return 1; }
    ca_ok || { say "the new CA fails its own test ($CA_WHY)"; return 1; }
    say "made the host CA $CA/ca.crt (sha256 $(openssl x509 -in "$CA/ca.crt" -noout -fingerprint -sha256 | cut -d= -f2)); the device trusts it once per shell"
  fi
  ca_der
}

# sign_leaf KEY SAN OUT DAYS: a server certificate from the host CA for SAN (CA:FALSE, serverAuth). Its CN is a
# phrase, not a host name (OpenSSL checks a host-name CN against the DNS constraint).
sign_leaf() {
  local d; d="$(dirname "$3")"
  cat > "$d/leaf.cnf" <<EOF
[req]
distinguished_name = dn
prompt = no
[dn]
[v3_leaf]
basicConstraints = critical, CA:FALSE
keyUsage = critical, digitalSignature, keyEncipherment
extendedKeyUsage = serverAuth
subjectAltName = $2
subjectKeyIdentifier = hash
authorityKeyIdentifier = keyid
EOF
  openssl req -new -key "$1" -subj "/O=Jihad test/CN=Jihad Eaglercraft test server" -config "$d/leaf.cnf" -out "$d/leaf.csr" \
    && openssl x509 -req -in "$d/leaf.csr" -CA "$CA/ca.crt" -CAkey "$CA/ca.key" -set_serial "0x$(openssl rand -hex 16)" \
         -days "$4" -sha256 -extfile "$d/leaf.cnf" -extensions v3_leaf -out "$3" 2>/dev/null
  local rc=$?; rm -f "$d/leaf.csr" "$d/leaf.cnf"; return $rc
}

# The server's certificate: RSA 2048, 397 days or the CA's remaining life if shorter, for IP:$ADDR only, issued again
# when missing, near its end, not from this CA, for another address, or not matching its key. The key is PKCS#8 PEM, as
# EaglercraftXServer's Netty wants.
leaf_ok() {
  [ -s "$TLS/server-key.pem" ] && [ -s "$TLS/server-cert.pem" ] && [ -s "$TLS/server-chain.pem" ] || return 1
  openssl x509 -in "$TLS/server-cert.pem" -noout -checkend 2592000 >/dev/null || return 1
  openssl verify -CAfile "$CA/ca.crt" -purpose sslserver -verify_ip "$ADDR" "$TLS/server-cert.pem" >/dev/null 2>&1 || return 1
  [ "$(openssl pkey -in "$TLS/server-key.pem" -pubout 2>/dev/null)" = "$(openssl x509 -in "$TLS/server-cert.pem" -noout -pubkey)" ]
}
ensure_leaf() {
  leaf_ok && return 0
  mkdir -p "$TLS" && chmod 700 "$TLS" || return 1
  local end days; end="$(date -d "$(openssl x509 -in "$CA/ca.crt" -noout -enddate | cut -d= -f2)" +%s)" || return 1
  days=$(( (end - $(date +%s)) / 86400 - 1 )); [ "$days" -gt 397 ] && days=397
  ( umask 077 && openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 -out "$TLS/server-key.pem" 2>/dev/null ) || return 1
  sign_leaf "$TLS/server-key.pem" "IP:$ADDR" "$TLS/server-cert.pem" "$days" || { say "no server certificate made"; return 1; }
  cp "$TLS/server-cert.pem" "$TLS/server-chain.pem"
  leaf_ok || { say "the new server certificate does not verify against the host CA"; return 1; }
  say "issued $TLS/server-cert.pem for IP:$ADDR (until $(openssl x509 -in "$TLS/server-cert.pem" -noout -enddate | cut -d= -f2))"
}

# probe_refused SAN: a certificate the host CA signs for SAN must not verify (its name constraints at work).
probe_refused() {
  local d v rc; d="$(mktemp -d "$SRV/probe.XXXXXX")" || return 1
  if ! { openssl genpkey -algorithm EC -pkeyopt ec_paramgen_curve:P-256 -out "$d/key.pem" 2>/dev/null \
         && sign_leaf "$d/key.pem" "$1" "$d/cert.pem" 2; }; then
    rm -rf "$d"; echo "FAIL no probe certificate signed for $1"; return 1
  fi
  v="$(openssl verify -CAfile "$CA/ca.crt" -purpose sslserver "$d/cert.pem" 2>&1)"; rc=$?
  rm -rf "$d"
  [ $rc -ne 0 ] || { echo "FAIL the host CA vouches for $1"; return 1; }
  echo "ok   refused: what the CA signs for $1 ($(printf '%s\n' "$v" | sed -n 's/^error [0-9]* at [0-9]* depth lookup: //p' | head -1))"
}

# The configs, from config/ and server.json, at every up: the server and the plugins add their other keys themselves.
write_configs() {
  mkdir -p "$RUN/plugins/EaglercraftXServer" "$RUN/plugins/ViaVersion" "$RUN/plugins/bStats" "$RUN/logs" || return 1
  sed -e "s/@ADDRESS@/$ADDR/" -e "s/@PORT@/$PORT/" "$HERE/config/server.properties.in" > "$RUN/server.properties"
  cp "$HERE/config/bukkit.yml" "$RUN/bukkit.yml"
  cp "$HERE/config/permissions.yml" "$RUN/permissions.yml"
  cp "$HERE/config/eaglerxserver-settings.yml" "$RUN/plugins/EaglercraftXServer/settings.yml"
  cp "$HERE/config/eaglerxserver-listener.yml" "$RUN/plugins/EaglercraftXServer/listener.yml"
  cp "$HERE/config/viaversion-config.yml" "$RUN/plugins/ViaVersion/config.yml"
  cp "$HERE/config/bstats-config.yml" "$RUN/plugins/bStats/config.yml"
  echo "[]" > "$RUN/ops.json"
  # The whitelist: server.json's players with the UUIDs an offline-mode server gives them (Java's
  # UUID.nameUUIDFromBytes("OfflinePlayer:" + name)), which is what 1.12.2's whitelist is keyed by.
  python3 -I - "$HERE/server.json" "$RUN/whitelist.json" <<'EOF'
import hashlib, json, re, sys, uuid
m = json.load(open(sys.argv[1])); out = []
for n in m["players"]:
    if not re.fullmatch(r"[A-Za-z0-9_]{3,16}", n): raise SystemExit("not a Minecraft name: %r" % n)
    b = bytearray(hashlib.md5(("OfflinePlayer:" + n).encode("utf-8")).digest())
    b[6] = (b[6] & 0x0f) | 0x30; b[8] = (b[8] & 0x3f) | 0x80
    out.append({"uuid": str(uuid.UUID(bytes=bytes(b))), "name": n})
json.dump(out, open(sys.argv[2], "w"), indent=2)
EOF
}
CONFIGS=("$RUN/server.properties" "$RUN/bukkit.yml" "$RUN/permissions.yml" "$RUN/whitelist.json" "$RUN/ops.json"
         "$RUN/plugins/EaglercraftXServer/settings.yml" "$RUN/plugins/EaglercraftXServer/listener.yml"
         "$RUN/plugins/ViaVersion/config.yml" "$RUN/plugins/bStats/config.yml")

start() {
  [ -p "$FIFO" ] || { rm -f "$FIFO"; mkfifo -m 600 "$FIFO"; } || return 1
  [ -s "$OUT" ] && mv "$OUT" "$OUT.1"
  # stdin is the console FIFO opened read-write, so the server never reads its end and `cmd`/`down` can write a line.
  # fd 9 (the lock) is closed first, or the server would hold it for its whole life and lock down out.
  ( cd "$RUN" && exec 9>&- && exec setsid nohup "$JAVA" "${JOPTS[@]}" -jar "$JAR" --nojline nogui <> "$FIFO" >> "$OUT" 2>&1 ) &
  echo $! > "$PIDF"
  local i
  for i in $(seq 1 240); do
    if ! kill -0 "$(cat "$PIDF")" 2>/dev/null; then say "the server exited while starting:"; tail -n 30 "$OUT"; rm -f "$PIDF"; return 1; fi
    if grep -q 'Done (' "$OUT" 2>/dev/null && listening; then
      say "up (pid $(cat "$PIDF")): ws://$ADDR:$PORT and wss://$ADDR:$PORT; log $RUN/logs/latest.log"; return 0
    fi
    sleep 1
  done
  say "no 'Done' within 240 s; still starting? see $OUT (pid $(cat "$PIDF"), stop with $0 down)"; return 1
}

up() {
  if running; then say "already up (pid $PID): ws://$ADDR:$PORT and wss://$ADDR:$PORT"; return 0; fi
  [ -e "$PIDF" ] && rm -f "$PIDF"
  java_ok && fetch || return 1
  if ! eula_ok; then eula_refuse; return 3; fi
  addr_ok && port_free && ensure_ca && ensure_leaf && write_configs && start
}

down() {
  if ! running; then [ -e "$PIDF" ] && rm -f "$PIDF"; say "not running"; return 0; fi
  local i; say "stopping pid $PID (console: stop)"
  timeout 5 bash -c 'printf "stop\n" > "$1"' _ "$FIFO" 2>/dev/null
  for i in $(seq 1 60); do same_server || break; sleep 1; done
  if same_server; then say "still there after 60 s: TERM"; kill -TERM "$PID"
    for i in $(seq 1 30); do same_server || break; sleep 1; done; fi
  if same_server; then say "still there after TERM: KILL"; kill -KILL "$PID"; sleep 1; fi
  if same_server; then say "pid $PID is still there; the pid file is kept"; return 1; fi
  rm -f "$PIDF"; say "down"
}

status() {
  local rc=3
  if running; then rc=0; say "running, pid $PID; $(listening && echo "listening on $ADDR:$PORT" || echo "NOT listening on $ADDR:$PORT yet")"
  else say "not running"; fi
  if eula_ok; then echo "  EULA: accepted in $RUN/eula.txt"; else echo "  EULA: not accepted ($RUN/eula.txt); up refuses"; fi
  echo "  URIs: ws://$ADDR:$PORT  wss://$ADDR:$PORT  (whitelist: $(python3 -I -c 'import json,sys; print(" ".join(json.load(open(sys.argv[1]))["players"]))' "$HERE/server.json"))"
  if [ -s "$CA/ca.crt" ]; then echo "  host CA: $CA/ca.crt, sha256 $(openssl x509 -in "$CA/ca.crt" -noout -fingerprint -sha256 | cut -d= -f2), until $(openssl x509 -in "$CA/ca.crt" -noout -enddate | cut -d= -f2)"
  else echo "  host CA: not made yet (up or check makes it)"; fi
  [ -s "$TLS/server-cert.pem" ] && echo "  server certificate: until $(openssl x509 -in "$TLS/server-cert.pem" -noout -enddate | cut -d= -f2)$(leaf_ok || echo ', NOT valid now: up issues a new one')"
  return $rc
}

# What can be known without the EULA. Starts nothing; the only Java run is paperclip's patch step (in fetch) and
# ConfigCheck, which loads SnakeYAML and Gson from the patched jar and no Minecraft class.
check() {
  local bad=0
  echo "== Java"; java_ok && echo "ok   $JAVA ($("$JAVA" -version 2>&1 | head -1))" || bad=1
  echo "== downloads (server.json: size, SHA-256, Mojang's sha1; the patched jar against paperclip's hash)"
  fetch || bad=1
  echo "== certificates"
  if ensure_ca && ensure_leaf; then
    openssl verify -CAfile "$CA/ca.crt" -purpose sslserver -verify_ip "$ADDR" "$TLS/server-cert.pem" || bad=1
    for san in "IP:$NEIGHBOUR" "IP:1.1.1.1" "DNS:example.com"; do probe_refused "$san" || bad=1; done
    openssl x509 -in "$CA/ca.crt" -noout -subject -enddate -ext basicConstraints,keyUsage,nameConstraints,subjectAltName,extendedKeyUsage 2>&1 | sed 's/^/  CA: /'
    openssl x509 -in "$TLS/server-cert.pem" -noout -subject -issuer -enddate -ext subjectAltName,extendedKeyUsage 2>&1 | sed 's/^/  server: /'
    head -1 "$TLS/server-key.pem" | grep -qx -- '-----BEGIN PRIVATE KEY-----' && echo "ok   server key is PKCS#8 PEM" || { echo "FAIL server key is not PKCS#8 PEM"; bad=1; }
    if command -v node >/dev/null; then
      # Jihad's own reading of a CA certificate (render/goanna/components/jihadCerts.js derFacts and rootShape), on the CA.
      node -e '
        const fs = require("fs"); const src = fs.readFileSync(process.argv[1], "utf8");
        const a = src.indexOf("function derFacts("), b = src.indexOf("function rootShape("), e = src.indexOf("\n}\n", b) + 2;
        const f = new Function(src.slice(a, e) + "; return [derFacts, rootShape];")();
        const facts = f[0](new Uint8Array(fs.readFileSync(process.argv[2]))); const shape = f[1](facts);
        console.log((shape ? "FAIL" : "ok  ") + " jihadCerts.js reads the CA as " + JSON.stringify(facts) + (shape ? ": " + shape : ": a root it may trust"));
        process.exit(shape ? 1 : 0);' "$ROOT/render/goanna/components/jihadCerts.js" "$CA/ca.der" || bad=1
    fi
  else bad=1; fi
  echo "== configs (parsed by the patched jar's SnakeYAML and Gson, and java.util.Properties)"
  if write_configs && [ -s "$JAR" ]; then
    "$JAVA" -cp "$JAR" "$HERE/ConfigCheck.java" "${CONFIGS[@]}" || bad=1
  else echo "FAIL configs not written or no patched jar"; bad=1; fi
  echo "== ports (planned; nothing is bound by check)"
  if addr_ok; then echo "ok   $ADDR is on $(ip -4 -o addr show | awk -v a="$ADDR" 'index($4, a"/")==1 {print $2}')"; else bad=1; fi
  if running; then echo "ok   $ADDR:$PORT is this server's (pid $PID)"; elif port_free; then echo "ok   $ADDR:$PORT is free"; else bad=1; fi
  echo "     plan: TCP $ADDR:$PORT, one listener: ws:// (HTTP upgrade), wss:// (TLS, tls/server-chain.pem), Java TCP (dual_stack);"
  echo "     no other port (query and RCON off). Not on the engine's banned-port list (UXP nsIOService gBadPortList)."
  echo "== EULA"
  if eula_ok; then echo "ok   accepted by the owner in $RUN/eula.txt"; else echo "     not accepted: up refuses until $RUN/eula.txt says eula=true"; fi
  return $bad
}

cmd() {
  running || { say "not running"; return 1; }
  [ $# -gt 0 ] || { say "cmd what?"; return 2; }
  timeout 5 bash -c 'printf "%s\n" "$2" > "$1"' _ "$FIFO" "$*" && say "sent to the console: $*"
}

# One up, down, check or fetch at a time: two ups at once would start two servers and orphan one.
locked() {
  mkdir -p "$RUN" && exec 9>>"$RUN/server.lock" || { say "no lock file $RUN/server.lock"; return 1; }
  flock -n 9 || { say "another up, down, check or fetch is running (lock $RUN/server.lock)"; return 1; }
  "$@"
}

case "${1:-}" in
  up) locked up;; down) locked down;; status) status;; check) locked check;; fetch) locked eval 'java_ok && fetch';;
  cmd) shift; cmd "$@";;
  *) echo "usage: $0 up|down|status|check|fetch|cmd COMMAND"; exit 2;;
esac
