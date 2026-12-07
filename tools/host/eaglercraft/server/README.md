# The Eaglercraft test server (cavekit-eaglercraft.md R5, T-669, host side)

A Minecraft server on the host that each Eaglercraft client of `../clients.json` joins from each shell, over `ws://`
and over `wss://` with the host's own certificate trusted. Nothing of it is in the repository but the scripts and the
manifest: the server and its plugins are fetched from their upstreams into the host cache, and Mojang's server jar is
under Mojang's EULA, which only the owner accepts.

## What runs

One Java process: **Paper 1.12.2** (build 1620, the last) with **EaglercraftXServer** on the Bukkit platform. One
server serves all three clients, as the plugin's author ships it in his universal distribution
(`github.com/Eaglercraft-Templates/Eaglercraft-Server-Paper`, which this follows without its AuthMe and
SkinsRestorer). No proxy: on Bukkit the plugin injects into the server's own listener.

| client (`clients.json`) | path to the server |
|---|---|
| `eaglerx-1.12.2` | EaglercraftXServer (Eaglercraft protocol), the server's own 1.12.2 |
| `eaglerx-1.8.8` | EaglercraftXServer, then ViaRewind + ViaBackwards (1.8 on a 1.12.2 server) |
| `eagler-1.5.2` | EaglerXRewind (1.5.2 packets to an EaglercraftX 1.8 connection), then as 1.8.8 |

| file (`server.json`) | release | source | licence |
|---|---|---|---|
| Paper | 1.12.2 build 1620 | PaperMC's download API (`fill.papermc.io` v3), its SHA-256 | GPL-3.0 (some patches also MIT); paperclip MIT |
| Mojang's server jar | 1.12.2 | Mojang's version manifest (`piston-meta.mojang.com`), its sha1; SHA-256 = paperclip's originalHash | Mojang proprietary, Minecraft EULA |
| EaglercraftXServer | 1.1.1 (2026-08-01) | `github.com/lax1dude/eaglerxserver` release asset, its digest | lax1dude and ayunami2000's LICENSE ("All Rights Reserved" + warranty disclaimer); README: "no limitations on what you are allowed to do with the source" |
| EaglercraftXRewind | 1.0.3 (asset of 1.1.1) | same release | same |
| ViaVersion, ViaBackwards | 5.12.3 (2026-11-24) | `github.com/ViaVersion/*` release assets, their digests | GPL-3.0 |
| ViaRewind | 4.2.0 (2026-09-18) | same | GPL-3.0 |

`server-fetch.py` fetches each into `~/.cache/jihad-eaglercraft/server/dl/`, checks size and SHA-256 against the digest
pinned in `server.json` (and Mojang's sha1; an entry without a pinned digest fails before anything is fetched: nothing
is trusted on first use, and `server.json` is never written), copies it into the server's directory and checks it again, then runs paperclip with `-Dpaperclip.patchonly=true`
to patch Mojang's jar into `cache/patched_1.12.2.jar` (paperclip exits before the server's main: its bytecode, read
2026-12-07) and checks the result against paperclip's own patchedHash. The server runs from that patched jar.

Java: the sdkman candidate `17.0.19-tem` (`server.json`; `JIHAD_EAGLER_JAVA` overrides). EaglercraftXServer needs 17
or later; 1.12.2 has no Java version check of its own. Heap 512 MB to 1 GB.

## Files

- `server.json`: the files above (URL, size, SHA-256, destination, source, licence), the address, the port, the Java,
  the test players.
- `server-fetch.py`: the fetch, check, place and patch (`--check` fetches nothing).
- `server.sh up|down|status|check|fetch|cmd`: the server's life (below).
- `config/`: what is written into the server's directory at every `up` (`server.properties` from
  `server.properties.in`; `bukkit.yml`; `permissions.yml`; EaglercraftXServer's `settings.yml` and `listener.yml`; ViaVersion's and
  bStats' `config.yml`). Each is partial: the server and the plugins add their other keys with their defaults.
- `ConfigCheck.java`: `check` parses those files with the patched jar's SnakeYAML and Gson (what CraftBukkit, the
  plugin and ViaVersion read them with) and `java.util.Properties`; no Minecraft class loads.

On the host (`$JIHAD_EAGLER_CACHE`, default `~/.cache/jihad-eaglercraft`): `server/dl/` the downloads, `server/ca/` the
host CA (kept: the device trusts it), `server/run/` the server's directory (world, logs, `eula.txt`, `tls/`, the pid
file, the console FIFO). Deleting `run/` gives a new world; never delete `ca/` unless the device is to trust a new CA.

## The EULA (the owner's step, once)

`up` reads `~/.cache/jihad-eaglercraft/server/run/eula.txt`, the file the Minecraft server reads at every start (and
would create, `eula=false`, at its first). Until it says `eula=true`, the server is not started (Java has run only to
report its version and, at the first fetch, for paperclip's patch step, neither of which starts Minecraft); `up` prints
that path and this line, and exits 3:

    printf 'eula=true\n' > ~/.cache/jihad-eaglercraft/server/run/eula.txt

The owner runs it after reading https://aka.ms/MinecraftEULA, if they agree. No script here writes that file or passes
`-Dcom.mojang.eula.agree`. `check` and `status` report whether it has been done.

## Ports

One TCP port on one address: **192.168.1.245:46188** (`server.json`). EaglercraftXServer's listener there, with
`enable_tls` on and `require_tls` off, tells each connection by its first bytes: plain HTTP is `ws://`, a TLS
ClientHello is `wss://`, anything else a Java client (`dual_stack`). So the URIs are `ws://192.168.1.245:46188` and
`wss://192.168.1.245:46188`. Query and RCON are off; nothing else is bound. 46188 is not on the engine's banned-port
list (UXP `nsIOService.cpp` `gBadPortList`). Java binds the address as an IPv4-mapped IPv6 socket, so `ss` shows
`[::ffff:192.168.1.245]:46188`.

Offline mode, `white-list=true`: only `server.json`'s player names join (`JihadEnyo`, `JihadMochi`, `JihadMojo`,
`JihadTest1`, `JihadTest2`; case matters, the whitelist is keyed by the offline UUID of the exact name). Offline mode
checks no account, so the whitelist goes by name alone: **any host that can reach 192.168.1.245 (the LAN, and anything
routed to it) can join as `JihadEnyo`** by typing that name. It keeps strangers' default names out, not a person who
knows a test name; run the server only for a round and `down` it after. No operators.
A flat world, peaceful, no Nether or End, view distance 4, at most 8 players. The plugin's rate limits are off for
192.168.1.0/24 and Bukkit's connection throttle is 0, so several cards of one TouchPad and quick rejoins are not
refused. The plugin's update checker, update-certificate relay, skin downloads and voice are off, as are ViaVersion's
update check and bStats. Paper's `/version` (with `/ver`, `/about`) asks ci.destroystokyo.com and api.github.com for
updates and its permission is default true: `permissions.yml` defines `bukkit.command.version` with `default: false`
before CraftBukkit registers its own (Paper loads that file first, and `DefaultPermissions.registerPermission` keeps a
node already defined: both read from the patched jar's bytecode), so no player can run it. The plugins' own commands are
operators' only, and there are none. So nothing a player does makes the server reach the internet; a `/version` typed
on the console (`server.sh cmd version`) still would.

## The wss certificate

Issued by **the host's own CA**, made by `server.sh` once in `server/ca/` (never a public CA):

- The CA: RSA 3072, two years, `O=Jihad test, CN=Jihad host CA (192.168.1.245)`; basicConstraints critical CA:TRUE
  pathlen 0; keyUsage critical keyCertSign, cRLSign; no subjectAltName, no extendedKeyUsage, so Jihad's CA question
  (cavekit-proxies-certs.md R6) offers it and its webOS import (R4) would take it. **Name constraints** (critical,
  permitted only): `IP:192.168.1.245/255.255.255.255` and `DNS:invalid`. So for a TLS server its key can vouch for
  exactly one thing: the address 192.168.1.245, on any port, whatever answers there. It cannot vouch for any other
  address (a router at 192.168.1.1, any LAN or internet host) or for any DNS name outside the reserved `.invalid`
  domain, which no real site has; `check` shows openssl refusing certificates it signs for 192.168.1.1, 1.1.1.1 and
  example.com. (Other name kinds, such as e-mail addresses and URIs, are not constrained; websites are not identified by
  them.) The key is mode 600 in a 700 directory. A CA in the cache that is not exactly this (one made by an earlier
  `server.sh` with the /24 constraint, a key that is not its certificate's, half missing, or within 30 days of its end)
  is deleted and made again, never reused, and the device must trust the new one (and Remove the old one).
  `ca.der` is made again whenever it is absent or not `ca.crt`.
- The server's certificate (`run/tls/`): RSA 2048, 397 days (or the CA's remaining life if shorter), subjectAltName `IP:192.168.1.245`, extendedKeyUsage
  serverAuth; its CN is a phrase, not a host name. The key is PKCS#8 PEM, as the plugin's Netty reads it.
  `up` issues a new one when it is missing, within 30 days of its end, not from this CA, for another address, or not
  matching its key; the plugin reloads it when it changes.
- The device trusts the CA once per shell (each shell has its own profile), as R6 does it: serve its DER as a
  certificate, e.g. `tools/test-servers/cert-server.py --port 8896 /jihad-host-ca.crt=$HOME/.cache/jihad-eaglercraft/server/ca/ca.der`,
  open `http://192.168.1.245:8896/jihad-host-ca.crt` in the card, check the SHA-256 it shows against `server.sh status`,
  answer Yes, and stop the cert server. Settings, Security lists it with a Remove.

## A round

    tools/host/eaglercraft/server/server.sh check     # what needs no EULA: checksums, configs, chain, port plan
    tools/host/eaglercraft/server/server.sh up        # refuses until the EULA step; then starts, waits for "Done"
    tools/host/eaglercraft/server/server.sh status    # running, the URIs, the CA's fingerprint; exit 0 up, 3 down
    tools/host/eaglercraft/server/server.sh cmd list  # a line to the server's console (cmd kick JihadEnyo: R5's drop)
    tools/host/eaglercraft/server/server.sh down      # "stop" on the console, then TERM, then KILL, to the recorded pid

`up` is idempotent (an `up` server says so). The server runs detached (`setsid`), its console a FIFO
(`run/console.fifo`), its output `run/logs/console.out` and `run/logs/latest.log`. `down` and `cmd` act only on the pid
in `run/server.pid`, and only while that pid's command line is this server's patched jar, checked again right before
the TERM and before the KILL: never a pattern or a wildcard. `up`, `down`, `check` and `fetch` take `flock -n` on
`run/server.lock`, so a second one at the same time refuses instead of starting a second server; the server itself does
not hold the lock. A host restart ends the server; `up` again.

On the device (the device half of T-669): trust the CA in each shell (above); in each client set the profile's
username to that shell's name (`JihadEnyo`, `JihadMochi`, `JihadMojo`); Multiplayer, add `ws://192.168.1.245:46188`
and join; then `wss://192.168.1.245:46188`. Two shells joined at once see each other move and chat (R5's second
criterion); `server.sh cmd kick <name>` drops one, which returns to its menu with the message, and joins again (the
third). Eaglercraft 1.5.2 sp2.01 needs WebGL 2 (docs/rounds/t665-2026-11-18), which this device lacks: the server
serves it, but its join is expected to stay a recorded limit.

## Verified on the host (2026-12-07, without the EULA)

`server.sh check` in a scratch cache: every download's size and SHA-256 equal to its upstream's published digest
(Mojang's sha1 too); paperclip's patch reproduced its patchedHash (`30d3843b...`); every config file parsed by the
patched jar's SnakeYAML and Gson and by `Properties`, and every key set in them present in the plugins' own config code
(EaglercraftXServer v1.1.1 `EaglerConfigLoader`, ViaVersion 5.12.3's `config.yml`, CraftBukkit's `bukkit.yml`); the
whitelist's UUIDs equal Java's `UUID.nameUUIDFromBytes`; the server certificate verifies against the host CA
(`openssl verify -purpose sslserver -verify_ip 192.168.1.245`), its key is PKCS#8, Paper's Netty 4.1.24 builds its TLS
context from the two files (TLS 1.2, ECDHE-RSA-AES-GCM among the suites), and `jihadCerts.js`'s own reading of the CA
finds a root it may trust; openssl refuses what the CA signs for 192.168.1.1, 1.1.1.1 and example.com; 192.168.1.245
is on `eno1` and 46188 is free. `up` refused at the EULA (exit 3, the server not started, no `eula.txt` written). The detach, pid, console and stop path ran against a stand-in jar on the port:
`up`, `status`, `cmd`, `down` (console stop), and a recorded pid that is not the server left alone.

**Waits on the EULA:** the first real start (the plugins loading on 1.12.2 with Java 17, the TLS listener answering,
a host-side join). **Waits on the device:** the CA trusted in each shell, and every join of R5.
