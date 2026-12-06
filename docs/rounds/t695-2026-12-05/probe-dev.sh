# on the device: the OMX probe's two decodes, run as the daemon runs (its loader and libraries), 60 s each at most;
# the hardware decoder's state first (a lost pmem arena makes every decode fail until a reboot)
HL=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/deviceroot/hl
W=/media/internal/jihad-omx
echo "arena lost: $(dmesg | grep -c 'arena is not initialized') line(s); uptime: $(cut -d' ' -f1 /proc/uptime) s"
ls -la /usr/lib/libOmxCore.so /dev/msm_vidc_dec 2>&1 | sed 's/^/  /'
cd $HL || exit 1
# the third: the 360 clip with the output asked in 0x15, and the 480 clip in 0x15 (OMX_COLOR_FormatYUV420SemiPlanar: linear NV12, the one other format the open twin of this component takes: brief.md)
for c in "360 640 360 -" "360 640 360 0x15" "480 854 480 0x15"; do
  set -- $c
  echo "== decode $1 (format $4); arena lost: $(dmesg | grep -c 'arena is not initialized')"
  if [ "$4" = - ]; then F=; else F="OMX_PROBE_FORMAT=$4"; fi
  env $F ./ld-2.23.so --library-path "$HL:/usr/lib:/lib" $W/omx-probe /usr/lib/libOmxCore.so OMX.qcom.video.decoder.avc $2 $3 $W/clip30h264-$1.h264 > $W/omx-$1$4.txt 2>&1 &
  p=$!; i=0
  while [ $i -lt 60 ] && kill -0 $p 2>/dev/null; do sleep 1; i=$((i+1)); done
  kill -0 $p 2>/dev/null && { kill -9 $p; echo "killed after 60 s"; }
  grep -v "^component [0-9]*:" $W/omx-$1$4.txt | head -60
done
echo "== the kernel's lines of the decoder since"
dmesg | grep -i "vidc\|vcd\|pmem\|vdec" | tail -15
rm -rf $W
