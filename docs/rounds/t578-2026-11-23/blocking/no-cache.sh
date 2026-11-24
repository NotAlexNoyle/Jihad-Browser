# device side: Mojo's compiled cache made unreadable as a whole (its meta.json away), so the next first card compiles
f=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mojo/profile/jihad-blocklists
ls -la $f | sed 's/^/  /'
rm -f /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mojo/profile/jihad-blocklists/meta.json
echo "meta.json away: $([ -e $f/meta.json ] && echo no || echo yes)"
