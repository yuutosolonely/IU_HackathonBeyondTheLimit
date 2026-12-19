#!/usr/bin/env bash
# Chạy solver trên 12 file mẫu, 4 tiến trình song song (mỗi tiến trình 3 luồng), rồi kiểm tra bằng checker.py.
#   tools/runset.sh solve.exe giây "cấu hình k:p2,..." thư_mục_ra   (cấu hình truyền qua biến NESTX_CFG; mỗi cấu hình một luồng)
B=$1; T=$2; C=$3; O=$4; mkdir -p "$O"
FILES=(${FILESET:-000 083 166 249 332 415 498 581 664 747 830 913})   # FILESET="..." để đổi bộ 12 file (kiểm tra ngoài mẫu đã dùng để chỉnh tham số)
for g in 0 1 2 3; do
  ( for k in 0 1 2; do i=${FILES[$((g*3+k))]}; f=dataset/ITHackathon/train/set_000$i.json
      NESTX_CFG="$C" "$B" $f "$O/$i.json" $T > "$O/$i.log"; python tools/checker.py $f "$O/$i.json" > "$O/$i.chk" 2>&1; done ) &
done; wait
cat "$O"/*.log | awk '{split($2,a,"="); split($3,b,"="); split($4,u,"="); n+=a[2]; ub+=b[2]; ut+=u[2]; c++} END {printf "files=%d mean n=%.2f mean ub=%.2f  n/ub=%.3f  mean util=%.4f\n", c, n/c, ub/c, n/ub, ut/c}'
grep -L "valid=True" "$O"/*.chk | head; echo "invalid files: $(grep -L 'valid=True' "$O"/*.chk | wc -l)"
