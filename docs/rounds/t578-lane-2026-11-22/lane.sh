# on the device: lane.sh SHELL
# the plugin lane's reading of a shell's suite daemon log (daemon-gpu.log, begun afresh by each script of the suite):
# game-round.py's LANE line for any plugin page, then the lane's own lines and the player's draw rates as they came
V=$1; L=/var/palm/jihad/$V/daemon-gpu.log
echo "LANE opens $(grep -a -c 'plugin lane open:' $L) frames $(grep -a 'plugin lane closed after' $L | sed 's/.*closed after \([0-9]*\) frames.*/\1/' | awk '{f += $1} END {print f + 0}') taken $(grep -a 'RecvShow:' $L | sed 's/.*RecvShow: \([0-9]*\) in.*/\1/' | awk '{f += $1} END {print f + 0}') drawn $(grep -a 'palm draw:' $L | sed 's/.*palm draw: \([0-9]*\) in.*/\1/' | awk '{f += $1} END {print f + 0}'); shut: $(grep -a 'plugin lane closed after' $L | sed 's/.*frames: //; s/ (damage .*//' | sort | uniq -c | sed 's/^ *//' | tr '\n' ';') not open: $(grep -a 'plugin lane: not open' $L | sed 's/.*not open: //; s/ (.*//; s/[0-9-][0-9,x-]*/N/g' | sort | uniq -c | sed 's/^ *//' | tr '\n' ';')"
echo "-- the lane's opens, shuts and refusals"
grep -a 'plugin lane open:\|plugin lane closed\|plugin lane: not open' $L | cut -c1-220 | head -60
echo "-- the player's draws (palm draw) and the frames taken (RecvShow), every window"
grep -a 'palm draw:' $L | sed 's/.*palm draw: //' | tr '\n' ';' | cut -c1-1500; echo
grep -a 'RecvShow:' $L | sed 's/.*RecvShow: //' | tr '\n' ';' | cut -c1-1500; echo
