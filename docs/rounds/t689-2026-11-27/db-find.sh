# on the device: is /media/internal/jihad-im-bee.svg in the media index, and in which album; read every 5 s for 90 s
P=/media/internal/jihad-im-bee.svg
ls -la $P 2>&1 | head -1
i=0; while [ $i -lt 18 ]; do
  r=$(luna-send -n 1 palm://com.palm.db/find '{"query":{"from":"com.palm.media.image.file:1","where":[{"prop":"path","op":"=","val":"'$P'"}]}}' 2>&1)
  case "$r" in *'"_id"'*) echo "indexed after $((i * 5)) s: $(echo "$r" | tr ',' '\n' | grep -E '"(albumId|path|mimeType|createdTime|albumPath|appGridThumbnail)"' | tr '\n' ' ' | cut -c1-400)"; break;; esac
  sleep 5; i=$((i + 1))
done
[ $i -ge 18 ] && echo "not indexed in 90 s: $(echo "$r" | cut -c1-200)"
luna-send -n 1 palm://com.palm.db/find '{"query":{"from":"com.palm.media.image.album:1","limit":50}}' 2>&1 | tr '{' '\n' | grep -E '"path"|"name"' | head -12 | cut -c1-200
rm -f $P; echo "removed"
