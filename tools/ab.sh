#!/usr/bin/env bash
# A/B độ kín mẫu tuần hoàn:  tools/ab.sh bench.exe giây "k p2 seed ortho" ["..."]  (in trung bình trên 12 file, chạy 12 tiến trình)
B=$1; T=$2; shift 2
for cfg in "$@"; do
  read -r k p2 seed ortho <<<"$cfg"; O=$(mktemp -d)
  for i in 000 083 166 249 332 415 498 581 664 747 830 913; do "$B" dataset/ITHackathon/train/set_000$i.json $k $p2 $T $seed $ortho > $O/$i & done; wait
  cat $O/* | awk -v c="$cfg" '{split($0,f,"density="); split(f[2],d," "); match($0,/gap=[0-9.]+/); g=substr($0,RSTART+4,RLENGTH-4)+0; s+=d[1]; if (g<1) bad++; n++; split($0,e,"evals="); split(e[2],m,"M"); ev+=m[1]} END {printf "[%s] files=%d density=%.4f evals=%.1fM invalid=%d\n", c, n, s/n, ev/n, bad}'
  rm -r $O
done
