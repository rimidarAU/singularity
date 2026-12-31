# draws the whole film and joins it to the sound. Run build.sh and "python3 sound.py voice" first.
set -e
bash render.sh 1920 veryfast full
ffmpeg -v error -y -i full/all.mp4 -i mix.wav -map 0:v -map 1:a -c:v libx264 -preset medium -crf 26 -maxrate 4M -bufsize 8M -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -g 48 -af "volume=1.6dB,alimiter=limit=0.89:level=0,aresample=48000" -c:a aac -b:a 160k -shortest -movflags +faststart black-hole.mp4
