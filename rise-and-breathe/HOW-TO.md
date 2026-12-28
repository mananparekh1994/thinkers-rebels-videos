# Rise & Breathe: how each video is made
Kit: 01-gehri-neend-nadi/kit (paths inside assume /home/claude/rb; change them if needed).
1. script.txt: one line per sentence group, then | and the pause in seconds. "# name" starts a part.
2. Voice first: run the thinkers-cartoon skill's build.py getvoice. fix.py lists words with corrected sounds (F). Print the sounds of every new word and correct bad ones.
3. say.py records the lines (hm_psi, speed 0.8). mix.py makes the voice softer and ONLY slightly deeper (under 1 semitone; the user found heavy deepening horrible, so never use pitch-shift filters), adds river and warm chords, and writes tl.json with the times.
4. r.c draws the picture (gcc -O3 -march=native -ffast-math -o r r.c -lm). END, TP and TG are times from tl.json. seg.sh renders 12 parts (seq 0 11 | xargs -P2 -I{} bash seg.sh {}), about 16 minutes. Frame counts inside must match the new length.
5. Join parts with -c copy, add mix.wav as AAC 144k. Keep the file under 95 MB. Sound level about -21 LUFS.
Each video needs its own picture, story and sounds. Do not only change the words.
