#!/usr/bin/env python3
"""T-578: each clip's bar from the stock browser's five runs of video-round.py (three of 2026-11-18 in
docs/rounds/t578-2026-11-17/, two of this round): 90 % of the lower of the clip's authored rate and the median of the
five (cavekit-flash.md R3). Prints a row a clip: the five readings, their median, the bar, the bar the suite's script
holds now. Run with python3 -I -B from the repository's root."""
import glob, json, os, re, statistics

OLD, NEW, SUITE = "docs/rounds/t578-2026-11-17", "docs/rounds/t578-2026-11-23", "tools/device/finger/suite"
RUNS = [OLD + "/stock-video.json", OLD + "/stock-run2/stock-video.json", OLD + "/stock-run3/stock-video.json",
        NEW + "/stock-run4/stock-video.json", NEW + "/stock-run5/stock-video.json"]
# the clip and the suite's script that holds its bar
SCRIPT = {"gen-spark-240": "spark-240", "gen-spark-360": "spark-360", "gen-spark-480": "spark-480", "gen-h264-240": "h264-240",
          "gen-h264-360": "h264-360", "gen-h264-480": "h264-480", "mrandmrs-vp6": "vp6-176", "harrypotter-vp6": "vp6-272",
          "i004-vp6a": "vp6a", "zelda-spark": "spark-small", "sheep-spark": "spark-sheep", "bbb-h264-360": "h264-mp4"}
runs = [json.load(open(p)) for p in RUNS if os.path.exists(p)]
print("| clip | authored | the stock browser's runs | median | bar | the script's bar |"); print("|---|---|---|---|---|---|")
for clip, name in SCRIPT.items():
    got = [r[clip]["content"] for r in runs if clip in r and r[clip].get("content", 0) > 0]
    med = statistics.median(got); bar = round(0.9 * min(med, runs[0][clip]["fps"]), 1)
    m = re.search(r"^expect flash-rate m \d+ ([\d.]+) 40", open("%s/flash-video-%s.test" % (SUITE, name)).read(), re.M)
    print("| %s | %d | %s | %.1f | %.1f | %s |" % (clip, runs[0][clip]["fps"], ", ".join("%.1f" % x for x in got), med, bar, m.group(1) if m else "?"))
