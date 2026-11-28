# on the device: each shell's ALSA shim (its md5, or why there is none)
for a in net.riverstonerelay.jihad-browser net.riverstonerelay.jihad-browser-mochi net.riverstonerelay.jihad-browser-mojo; do
  echo "  $a $(md5sum /media/cryptofs/apps/usr/palm/applications/$a/deviceroot/hl/libasound.so 2>&1 | cut -c1-32)"
done
