# on the device: the typed test passwords of the R3 scripts (jihad-login-script.html never shows a password, so no page
# text echoed by the inject channel can hold one) searched for in every log the daemons, the system and the shells keep.
# A hit is printed as its file and the line's first 160 characters with the password masked.
W="s3cret88 h1story55 r3move77 wr0ngpass ag4inpass d3lete99 l3ftpass n0page11"
F=$(ls /var/palm/jihad/*/*.log /var/palm/jihad/*/*/*.log /media/internal/jihad/*.log /var/log/messages* /tmp/*.log 2>/dev/null)
echo "files searched: $(echo $F | wc -w)"
n=0
for w in $W; do
  for f in $F; do
    grep -a -- "$w" "$f" 2>/dev/null | head -3 | while read -r l; do echo "HIT $w in $f: $(echo "$l" | sed "s/$w/<pw>/g" | cut -c1-160)"; done
  done
done
echo "searched for $(echo $W | wc -w) passwords"
