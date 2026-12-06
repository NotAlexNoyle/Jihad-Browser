# on the device: experiment 0's second part (brief.md): the main and high profiles with B pictures and 720 rows, each
# unit given its own time (are the pictures out in display order?); pictures dumped for the host's compare against
# FFmpeg; a copy out of the decoder's buffers timed; a flush in mid-stream and on from the next key picture; two
# decoders at once. Run as the daemon runs (its loader and libraries), 60 s a decode at most.
HL=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/deviceroot/hl
W=/media/internal/jihad-omx
echo "arena lost: $(dmesg | grep -c 'arena is not initialized') line(s); uptime: $(cut -d' ' -f1 /proc/uptime) s; free: $(grep -E 'MemFree|SwapFree' /proc/meminfo | tr -s ' \n' ' ')"
cd $HL || exit 1
run() {   # NAME WIDTH HEIGHT CLIP [VAR=VALUE ...]
  local name=$1 w=$2 h=$3 clip=$4; shift 4
  echo "== $name ($clip, $*); arena lost: $(dmesg | grep -c 'arena is not initialized')"
  env "$@" ./ld-2.23.so --library-path "$HL:/usr/lib:/lib" $W/omx-probe /usr/lib/libOmxCore.so OMX.qcom.video.decoder.avc $w $h $W/$clip.h264 > $W/out-$name.txt 2>&1 &
  local p=$! i=0
  while [ $i -lt 60 ] && kill -0 $p 2>/dev/null; do sleep 1; i=$((i+1)); done
  kill -0 $p 2>/dev/null && { kill -9 $p; echo "killed after 60 s"; }
  grep -v "^component [0-9]*:\|^fed " $W/out-$name.txt | head -40
}
run main360 640 360 clip30h264-360-main OMX_PROBE_PTS=$W/clip30h264-360-main.pts OMX_PROBE_DUMP=$W/d-main360 OMX_PROBE_DUMP_AT=1,100,450
run high480 854 480 clip30h264-480-high OMX_PROBE_PTS=$W/clip30h264-480-high.pts OMX_PROBE_DUMP=$W/d-high480 OMX_PROBE_DUMP_AT=100
run high720 1280 720 clip30h264-720-high OMX_PROBE_PTS=$W/clip30h264-720-high.pts OMX_PROBE_DUMP=$W/d-high720 OMX_PROBE_DUMP_AT=100 OMX_PROBE_COPY=1
run lin360 640 360 clip30h264-360-main OMX_PROBE_PTS=$W/clip30h264-360-main.pts OMX_PROBE_FORMAT=0x15 OMX_PROBE_DUMP=$W/d-lin360 OMX_PROBE_DUMP_AT=100 OMX_PROBE_COPY=1
run flush360 640 360 clip30h264-360 OMX_PROBE_FLUSH_AT=300 OMX_PROBE_COPY=1
echo "== two at once (360 and 480, the baseline clips)"
./ld-2.23.so --library-path "$HL:/usr/lib:/lib" $W/omx-probe /usr/lib/libOmxCore.so OMX.qcom.video.decoder.avc 640 360 $W/clip30h264-360.h264 > $W/out-two-a.txt 2>&1 &
pa=$!; sleep 2
./ld-2.23.so --library-path "$HL:/usr/lib:/lib" $W/omx-probe /usr/lib/libOmxCore.so OMX.qcom.video.decoder.avc 854 480 $W/clip30h264-480.h264 > $W/out-two-b.txt 2>&1 &
pb=$!; i=0
while [ $i -lt 60 ] && { kill -0 $pa 2>/dev/null || kill -0 $pb 2>/dev/null; }; do sleep 1; i=$((i+1)); done
for p in $pa $pb; do kill -0 $p 2>/dev/null && { kill -9 $p; echo "killed $p after 60 s"; }; done
echo "-- the first:"; grep -v "^component [0-9]*:\|^fed " $W/out-two-a.txt | tail -8
echo "-- the second (started 2 s into the first):"; grep -v "^component [0-9]*:\|^fed " $W/out-two-b.txt | head -30
echo "== the kernel's lines of the decoder since"
dmesg | grep -i "vidc\|vcd\|pmem\|vdec" | tail -15
echo "arena lost: $(dmesg | grep -c 'arena is not initialized') line(s); free: $(grep -E 'MemFree|SwapFree' /proc/meminfo | tr -s ' \n' ' ')"
ls -la $W | grep raw
