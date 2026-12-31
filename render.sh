# render.sh width preset outdir : draws the film in pieces, four at a time
mkdir -p $3; n=$(python3 -c "print(int(float(open('end.txt').read())*24))"); s=96
seq 0 $s $((n-1)) | OMP_NUM_THREADS=1 xargs -P4 -I{} sh -c "f=\$(printf $3/%05d.mp4 {}); c=\$(( $n-{} < $s ? $n-{} : $s )); [ -s \$f.ok ] || { python3 compose.py $1 {} \$c \$f $2 && echo ok > \$f.ok; }"
ls $3/*.mp4 | sed "s|.*/|file |" > $3/list.txt; ffmpeg -v error -y -f concat -i $3/list.txt -c copy $3/all.mp4
