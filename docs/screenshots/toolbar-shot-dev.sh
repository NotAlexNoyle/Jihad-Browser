# on the device: an interface's card on a page and the screen's picture; with a fourth argument, the page then scrolled to its end and a second picture (Mojo's buttons over the page's foot)
APP=$1; URL=$2; N=$3
close_all() { for pid in $(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 "\"$APP\"" | grep processid | sed 's/.*"processid": *"\([^"]*\)".*/\1/'); do luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$pid"'"}' >/dev/null 2>&1; done; }
close_all; sleep 2
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$APP"'","params":{"target":"'"$URL"'"}}' >/dev/null
sleep 40
rm -f /tmp/readme-$N.png /tmp/readme-$N-foot.png
luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{"file":"/tmp/readme-'$N'.png"}' >/dev/null 2>&1; sleep 2
if [ -n "$4" ]; then
  i=0; while [ $i -lt 6 ]; do /tmp/finger drag 384 720 384 660 500; sleep 2; i=$((i + 1)); done
  luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{"file":"/tmp/readme-'$N'-foot.png"}' >/dev/null 2>&1; sleep 2
fi
ls /tmp/readme-$N*.png
close_all
