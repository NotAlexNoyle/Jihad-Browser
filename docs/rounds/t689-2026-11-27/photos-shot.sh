# on the device: the Photos app opened, given 15 s to read the media index, its screen kept as
# /media/internal/fl-photos-$1.png, and the app closed. db8's media kinds answer an anonymous luna-send with
# "db: permission denied" (the probe of 2026-11-28; their reader is the Photos app's own name), so what the Photos
# app shows is the reading: its albums and their counts before and after the daemon's save.
luna-send -n 1 palm://com.palm.applicationManager/open '{"id":"com.palm.app.photos"}' > /dev/null 2>&1
sleep 15
luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{"file":"/media/internal/fl-photos-'"$1"'.png"}' > /dev/null 2>&1
sleep 1
P=$(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 '"com.palm.app.photos"' | grep processid | sed 's/.*"processid": *"\([^"]*\)".*/\1/' | head -1)
[ -n "$P" ] && luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$P"'"}' > /dev/null 2>&1
ls -la /media/internal/fl-photos-$1.png 2>&1 | head -1
echo "photos closed: ${P:-(not found running)}"
