# on the device (dev-sh.sh): launch app $1, wait $2 s, print what the system log said of the launch that names the
# framework's config or a parse error, then close the app's cards
A=$1; L=/var/log/messages; B=$(wc -c < $L)
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$A"'"}' > /dev/null 2>&1
sleep ${2:-20}
echo "== $A: $(tail -c +$((B + 1)) $L | grep -a -c .) new lines"
tail -c +$((B + 1)) $L | grep -a -i "unexpected end of input\|framework_config\|setuplogging\|SyntaxError\|index.html:0" | cut -c1-260 | head -12
for p in $(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 '"'"$A"'"' | grep processid | sed 's/.*"processid": *"\([^"]*\)".*/\1/'); do
  luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$p"'"}' > /dev/null 2>&1
done
