#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# flash-video-clips.sh -- the clips of the codec and size table (cavekit-flash.md R8, T-578), made into the corpus cache: Sorenson
# Spark and H.264 (constrained baseline), each at 240, 360 and 480 lines, 20 s at 24 frames a second, a key frame a second (a seek
# lands within one), a 440 Hz tone in MP3. The picture is ffmpeg's testsrc2: every pixel changes each frame, as video does, and its
# clock makes a frame's time readable in a kept picture. VP6 has no free encoder: its sizes are the corpus's three samples.
# The clips are never stored in the repository; each is read back with ffprobe after encoding.
set -euo pipefail
OUT="${JIHAD_FLASH_CACHE:-$HOME/.cache/jihad-flash}/video"; mkdir -p "$OUT"
ff() { ffmpeg -v error -y "$@"; }
for size in 426x240:400k 640x360:700k 854x480:1200k; do
  wh=${size%%:*}; br=${size##*:}; h=${wh##*x}
  src=(-f lavfi -i "testsrc2=size=$wh:rate=24:duration=20" -f lavfi -i "sine=frequency=440:duration=20")
  ff "${src[@]}" -c:v flv -b:v "$br" -g 24 -c:a libmp3lame -ar 44100 -b:a 64k -flvflags add_keyframe_index "$OUT/gen-spark-$h.flv"
  ff "${src[@]}" -c:v libx264 -profile:v baseline -level 3.0 -pix_fmt yuv420p -b:v "$br" -g 24 -c:a libmp3lame -ar 44100 -b:a 64k -flvflags add_keyframe_index "$OUT/gen-h264-$h.flv"
  for c in spark h264; do
    f="$OUT/gen-$c-$h.flv"
    n=$(ffprobe -v error -select_streams v:0 -count_packets -show_entries stream=nb_read_packets -of csv=p=0 "$f")
    k=$(ffprobe -v error -select_streams v:0 -show_entries stream=codec_name -of csv=p=0 "$f")
    [ "$n" = 480 ] || { echo "FAIL $f: $n frames, 480 wanted"; exit 1; }
    echo "gen-$c-$h.flv $k $wh $n frames $(stat -c %s "$f") bytes"
  done
done
# R10's card behind and back (suite/flash-background-card): the same 240-line Spark clip, 120 s long, so the movie is still
# playing when the card comes back (the 20 s clip had ended by then: round finger-2026-11-17)
ff -f lavfi -i "testsrc2=size=426x240:rate=24:duration=120" -f lavfi -i "sine=frequency=440:duration=120" -c:v flv -b:v 400k -g 24 -c:a libmp3lame -ar 44100 -b:a 64k -flvflags add_keyframe_index "$OUT/gen-spark-240-120s.flv"
n=$(ffprobe -v error -select_streams v:0 -count_packets -show_entries stream=nb_read_packets -of csv=p=0 "$OUT/gen-spark-240-120s.flv")
[ "$n" = 2880 ] || { echo "FAIL gen-spark-240-120s.flv: $n frames, 2880 wanted"; exit 1; }
echo "gen-spark-240-120s.flv flv1 426x240 $n frames $(stat -c %s "$OUT/gen-spark-240-120s.flv") bytes"
# R9's ten-minute music player (suite/flash-app-music-10min): a 630 s track for mp3-player-multi (flash-serve.py's title page
# takes ?mp3=/asset/tone-630s.mp3), a 440 Hz tone that a fifth of a second of silence breaks every 5 s, so a dropout of the
# player's own reads as a longer gap than the track holds
A="${JIHAD_FLASH_CACHE:-$HOME/.cache/jihad-flash}/asset"; mkdir -p "$A"
ff -f lavfi -i "sine=frequency=440:duration=630,volume='if(lt(mod(t,5),4.8),1,0)':eval=frame" -c:a libmp3lame -ar 44100 -b:a 96k "$A/tone-630s.mp3"
echo "tone-630s.mp3 $(ffprobe -v error -show_entries format=duration -of csv=p=0 "$A/tone-630s.mp3") s"
# R14's sync clips (suite/flash-sync-video-*, T-584): 30 s of black with a white frame pair and a 1 kHz beep of 80 ms
# beginning at the same instant, sample-exact (aevalsrc), 14 times at irregular moments, each on a frame of the 24 a
# second (a white frame can begin on a frame only: a moment between two read 8 to 33 ms early): no two gaps alike, every gap
# over twice av-sync's pairing window, so a clock wrong by a whole number of gaps cannot pair a white frame with another
# one's beep and read as small (the review 2026-11-27, J-005; they were every 2 s). Each clip is decoded again and its
# own offset taken by the very onset reader av-sync uses (sound-read.py's onsets: J-011) against the white frames'
# times as ffmpeg plays the file (the MP3 encoder's delay included as a player meets it): within 5 ms (the onset
# reader's own 2 ms windows and the MP3's frames), or the clip is refused. What a round reads is then the browser's.
SYNC_T="1.0000 2.7083 4.0833 6.9167 8.2917 10.5833 12.2083 14.9167 16.4167 18.7917 20.5000 23.0833 24.5833 27.0000"
SV="color=c=black:s=426x240:r=24:d=30,drawbox=x=0:y=0:w=iw:h=ih:color=white:t=fill:enable='between(t,24/24-0.02,24/24+0.07)+between(t,65/24-0.02,65/24+0.07)+between(t,98/24-0.02,98/24+0.07)+between(t,166/24-0.02,166/24+0.07)+between(t,199/24-0.02,199/24+0.07)+between(t,254/24-0.02,254/24+0.07)+between(t,293/24-0.02,293/24+0.07)+between(t,358/24-0.02,358/24+0.07)+between(t,394/24-0.02,394/24+0.07)+between(t,451/24-0.02,451/24+0.07)+between(t,492/24-0.02,492/24+0.07)+between(t,554/24-0.02,554/24+0.07)+between(t,590/24-0.02,590/24+0.07)+between(t,648/24-0.02,648/24+0.07)'"
SA="aevalsrc='0.8*sin(2*PI*1000*t)*(between(t\\,24/24\\,24/24+0.08)+between(t\\,65/24\\,65/24+0.08)+between(t\\,98/24\\,98/24+0.08)+between(t\\,166/24\\,166/24+0.08)+between(t\\,199/24\\,199/24+0.08)+between(t\\,254/24\\,254/24+0.08)+between(t\\,293/24\\,293/24+0.08)+between(t\\,358/24\\,358/24+0.08)+between(t\\,394/24\\,394/24+0.08)+between(t\\,451/24\\,451/24+0.08)+between(t\\,492/24\\,492/24+0.08)+between(t\\,554/24\\,554/24+0.08)+between(t\\,590/24\\,590/24+0.08)+between(t\\,648/24\\,648/24+0.08))':s=44100:d=30"
ff -f lavfi -i "$SV" -f lavfi -i "$SA" -c:v flv -b:v 300k -g 24 -c:a libmp3lame -ar 44100 -b:a 64k -flvflags add_keyframe_index "$OUT/gen-sync-spark.flv"
ff -f lavfi -i "$SV" -f lavfi -i "$SA" -c:v libx264 -profile:v baseline -level 3.0 -pix_fmt yuv420p -b:v 300k -g 24 -c:a libmp3lame -ar 44100 -b:a 64k -flvflags add_keyframe_index "$OUT/gen-sync-h264.flv"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
HERE_TOOLS="${HERE_TOOLS:-$(cd "$(dirname "$0")" && pwd)}"
for c in spark h264; do
  f="$OUT/gen-sync-$c.flv"
  ffmpeg -v error -i "$f" -map 0:a -ac 1 -f s16le -ar 44100 - > "$T/a.pcm"
  ffmpeg -v error -i "$f" -map 0:v -vf "signalstats,metadata=print:key=lavfi.signalstats.YAVG:file=$T/y.txt" -f null -
  python3 -I - "$T/a.pcm" "$T/y.txt" "gen-sync-$c.flv" "$HERE_TOOLS/sound-read.py" "$SYNC_T" <<'PY'
import importlib.util, re, sys
import numpy as np
spec = importlib.util.spec_from_file_location("sound_read", sys.argv[4]); SR = importlib.util.module_from_spec(spec); spec.loader.exec_module(SR)
a = np.fromfile(sys.argv[1], dtype="<i2").astype(np.int32)
on = [x / 44100.0 for x in SR.onsets(a, 44100)]
txt = open(sys.argv[2]).read(); fl = []; prev = 0.0
for t, y in zip(re.findall(r"pts_time:([0-9.]+)", txt), re.findall(r"YAVG=([0-9.]+)", txt)):
    if float(y) > 128 and prev <= 128: fl.append(float(t))
    prev = float(y)
want = len(sys.argv[5].split())
off = [(x - y) * 1000 for x, y in zip(on, fl)]
if len(on) != want or len(fl) != want or max(abs(o) for o in off) > 5: print("FAIL %s: %d beeps, %d flashes (%d wanted), offsets %s" % (sys.argv[3], len(on), len(fl), want, off)); sys.exit(1)
print("%s: %d beeps on %d white frames at irregular moments, its own offset %.1f to %.1f ms" % (sys.argv[3], want, want, min(off), max(off)))
PY
done
# The same check as a function (a clip's file, its name), for the variants below
sync_check() {
  ffmpeg -v error -i "$1" -map 0:a -ac 1 -f s16le -ar 44100 - > "$T/a.pcm"
  ffmpeg -v error -i "$1" -map 0:v -vf "signalstats,metadata=print:key=lavfi.signalstats.YAVG:file=$T/y.txt" -f null -
  python3 -I - "$T/a.pcm" "$T/y.txt" "$2" "$HERE_TOOLS/sound-read.py" "$SYNC_T" <<'PY'
import importlib.util, re, sys
import numpy as np
spec = importlib.util.spec_from_file_location("sound_read", sys.argv[4]); SR = importlib.util.module_from_spec(spec); spec.loader.exec_module(SR)
a = np.fromfile(sys.argv[1], dtype="<i2").astype(np.int32)
on = [x / 44100.0 for x in SR.onsets(a, 44100)]
txt = open(sys.argv[2]).read(); fl = []; prev = 0.0
for t, y in zip(re.findall(r"pts_time:([0-9.]+)", txt), re.findall(r"YAVG=([0-9.]+)", txt)):
    if float(y) > 128 and prev <= 128: fl.append(float(t))
    prev = float(y)
want = len(sys.argv[5].split())
off = [(x - y) * 1000 for x, y in zip(on, fl)]
if len(on) != want or len(fl) != want or max(abs(o) for o in off) > 12: print("FAIL %s: %d beeps, %d flashes (%d wanted), offsets %s" % (sys.argv[3], len(on), len(fl), want, off)); sys.exit(1)
print("%s: %d beeps on %d white frames at irregular moments, its own offset %.1f to %.1f ms" % (sys.argv[3], want, want, min(off), max(off)))
PY
}
# The sync clip's variants (T-584, 2026-12-05: the pictures' gate was measured on gen-sync-h264.flv alone: 426x240, 24 a
# second, baseline, MP3; cavekit-flash.md R14's criterion asks reordered pictures with AAC sound, 30 pictures a second,
# and the review a larger picture). Each has the fourteen events at the same moments (on its own frames), and its own
# offset checked as above (within 12 ms: AAC's frames are longer than MP3's windows).
#   gen-sync-h264-main.flv   main profile, two B pictures between references (the decoder hands pictures back in
#                            another order than it takes them), AAC sound
#   gen-sync-h264-30.flv     30 pictures a second, baseline, MP3
#   gen-sync-h264-720.flv    1280x720 at 24, baseline, MP3 (an output buffer of 1.4 MB against 0.2)
sync_exprs() {   # FPS SIZE: prints two lines, the picture's and the sound's lavfi sources, the events on that rate's frames
  python3 -I - "$1" "$2" <<'PY'
import sys
fps = int(sys.argv[1]); size = sys.argv[2]
f24 = [24, 65, 98, 166, 199, 254, 293, 358, 394, 451, 492, 554, 590, 648]
fr = [int(x * fps / 24.0) for x in f24]
print("color=c=black:s=%s:r=%d:d=30,drawbox=x=0:y=0:w=iw:h=ih:color=white:t=fill:enable='%s'" % (size, fps, "+".join("between(t,%d/%d-0.02,%d/%d+0.07)" % (n, fps, n, fps) for n in fr)))
print("aevalsrc='0.8*sin(2*PI*1000*t)*(%s)':s=44100:d=30" % "+".join("between(t\\,%d/%d\\,%d/%d+0.08)" % (n, fps, n, fps) for n in fr))
PY
}
E=$(sync_exprs 24 426x240); V24=$(echo "$E" | sed -n 1p); A24=$(echo "$E" | sed -n 2p)
ff -f lavfi -i "$V24" -f lavfi -i "$A24" -c:v libx264 -profile:v main -level 3.0 -bf 2 -pix_fmt yuv420p -b:v 300k -g 24 -c:a aac -ar 44100 -b:a 96k -flvflags add_keyframe_index "$OUT/gen-sync-h264-main.flv"
E=$(sync_exprs 30 426x240); V30=$(echo "$E" | sed -n 1p); A30=$(echo "$E" | sed -n 2p)
ff -f lavfi -i "$V30" -f lavfi -i "$A30" -c:v libx264 -profile:v baseline -level 3.0 -pix_fmt yuv420p -b:v 300k -g 30 -c:a libmp3lame -ar 44100 -b:a 64k -flvflags add_keyframe_index "$OUT/gen-sync-h264-30.flv"
E=$(sync_exprs 24 1280x720); V72=$(echo "$E" | sed -n 1p); A72=$(echo "$E" | sed -n 2p)
ff -f lavfi -i "$V72" -f lavfi -i "$A72" -c:v libx264 -profile:v baseline -level 3.1 -pix_fmt yuv420p -b:v 1200k -g 24 -c:a libmp3lame -ar 44100 -b:a 64k -flvflags add_keyframe_index "$OUT/gen-sync-h264-720.flv"
# the reordered clip as an MP4 (the same packets): there the sound begins at 0 and the first picture's time is 23 ms by
# the file's edit list, 83 without it; which of the two this player goes by is what the clip is for (T-584, probe78)
ff -i "$OUT/gen-sync-h264-main.flv" -c copy -movflags +faststart "$OUT/gen-sync-h264-main.mp4"
# and encoded straight to an MP4 (not the FLV's packets): the sound's first packet at 0 by the file and the first
# picture's raw time two pictures in (83 ms), 0 by the edit list. What the gate's start rule makes of such a file
# (the stream time 83 - 25) was its review's question (2026-12-06, F-4; probe82)
ff -f lavfi -i "$V24" -f lavfi -i "$A24" -c:v libx264 -profile:v main -level 3.0 -bf 2 -pix_fmt yuv420p -b:v 300k -g 24 -c:a aac -ar 44100 -b:a 96k -movflags +faststart "$OUT/gen-sync-h264-direct.mp4"
for c in main 30 720; do sync_check "$OUT/gen-sync-h264-$c.flv" "gen-sync-h264-$c.flv" || exit 1; done
sync_check "$OUT/gen-sync-h264-main.mp4" "gen-sync-h264-main.mp4" || exit 1
sync_check "$OUT/gen-sync-h264-direct.mp4" "gen-sync-h264-direct.mp4" || exit 1
