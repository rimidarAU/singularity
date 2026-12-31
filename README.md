# Film programs

These programs made the film and pictures on https://singularity.egodeathsquad.au/formation/ and the front page's opening picture. This branch is not part of the website: only `main` is published. Do not merge it into `main`.

Needs gcc, ffmpeg, and Python with numpy and pillow.

## Make it

    bash build.sh                 # compile
    python3 sound.py voice        # music and narration, to mix.wav
    bash finish.sh                # draw the film, to black-hole.mp4 (the slow part)
    python3 pictures.py out       # star, sun, cut, nova, above, hero and poster
    python3 captions.py           # captions.vtt, and the times for the page's links

To look at single moments: `python3 compose.py 960 at 2 40 90` writes seconds 40 and 90 to look.png, two across.

`hero.jpg` belongs to the front page. The rest belong to formation/.

## Files

- `film.c` draws every frame. `shots.h` is the order of scenes; `pictures.h` is the stills.
- `compose.py` lays the words over the picture. `render.sh` does it in pieces, four at a time.
- `sound.py` makes the music from sums and mixes in the voice.
- `lines.txt` is the narration, with the pause after each line. `cues.txt` and `end.txt` are when each line is spoken.
- `voice/` holds the recorded narration, one clip a line.
- `font/` is Sofia Sans, under the SIL Open Font License (font/OFL.txt).

## Change the narration

The voice is bm_george from Kokoro 82M, which is made by computer. The model is about 310 MB, so it is not kept here.

    pip install kokoro-onnx
    mkdir -p tts; B=https://huggingface.co/onnx-community/Kokoro-82M-v1.0-ONNX/resolve/main
    curl -L -o tts/model.onnx $B/onnx/model.onnx; curl -L -o tts/bm_george.bin $B/voices/bm_george.bin
    python3 narrate.py; python3 timing.py

Then make the sound, film and captions again, and update the "Watch this part" times on the page.

Claude, an AI made by Anthropic, was involved in producing this.
