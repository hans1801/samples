# ffmpeg and faster-whisper recipes

These patterns work in a local shell and in the Higgsfield sandbox (`sandbox_exec`). Replace values in `<angle brackets>`. Test each chain on 3 seconds first (`-t 3`). Never write over an input file.

Common output settings used below:

```bash
ENC="-c:v libx264 -preset medium -crf 18 -pix_fmt yuv420p -r 30 -c:a aac -b:a 192k -ar 48000 -movflags +faststart"
```

## 1. Probe

```bash
ffprobe -v error -show_entries format=duration:stream=index,codec_type,width,height,r_frame_rate \
  -of json <in.mp4>
```

Measure a voice take (seconds only):

```bash
ffprobe -v error -show_entries format=duration -of default=nw=1:nk=1 voice/voice01.wav
```

Take-length gate for a block of S seconds: pass when `S-2.0 <= take <= S-0.2`.

## 2. Word timestamps with faster-whisper

Check the local cache before using speech recognition. Run this in the chosen editing environment. Substitute the requested model name if needed.

```bash
python3 -c 'from faster_whisper import WhisperModel; WhisperModel("small", device="cpu", compute_type="int8", local_files_only=True)'
```

If missing, explain disk and network use before requesting any download. With approval only, populate the selected model cache through the authorized runtime. Otherwise use provided word timestamps or supervised playback and waveform timing. For manual timing, use the waveform for orientation and listen to confirm boundaries. Save the method and uncertainty. A waveform alone cannot identify words.

```bash
ffmpeg -n -i edit/mix.wav -filter_complex "showwavespic=s=1200x200:scale=sqrt" -frames:v 1 edit/wave.png
```

For a cached model, use this local-only words.py recipe. Keep the original mix and output JSON for review.

```python
import json, sys
from faster_whisper import WhisperModel
model = WhisperModel("small", device="cpu", compute_type="int8", local_files_only=True)
segments, _ = model.transcribe(sys.argv[1], language=sys.argv[3], word_timestamps=True, vad_filter=True)
words = [{"w": w.word.strip(), "s": round(w.start, 3), "e": round(w.end, 3)}
         for seg in segments for w in seg.words if w.word.strip()]
if not words:
    raise SystemExit("No speech found. Review the input.")
with open(sys.argv[2], "x") as f:
    json.dump(words, f, indent=1)
```

```bash
python3 words.py edit/mix.wav edit/words.json en
```

## 3. Build one block (generated clip + voiceover)

Block of S seconds. Picture from the clip, voice on top, clip ambience at 15%.

```bash
S=8
ffmpeg -n -i clips/block02.mp4 -i voice/voice02.wav -filter_complex "\
[0:v]trim=0:$S,setpts=PTS-STARTPTS,scale=1080:1920:force_original_aspect_ratio=increase,crop=1080:1920,setsar=1,fps=30[v];\
[1:a]aresample=48000,apad,atrim=0:$S,afade=t=in:d=0.03,afade=t=out:st=$(awk "BEGIN{print $S-0.03}"):d=0.03[vo];\
[0:a]aresample=48000,atrim=0:$S,asetpts=PTS-STARTPTS,volume=0.15[amb];\
[vo][amb]amix=inputs=2:duration=first:normalize=0[a]" \
-map "[v]" -map "[a]" $ENC edit/b02.mp4
```

If the clip has no audio stream, remove the `[0:a]` and `[vo][amb]amix` lines, remove the trailing semicolon from the voice chain and map `[vo]` as audio. Native narration or blocks where a person speaks on camera: use `[0:a]` at full volume and no voice file.

## 4. Cut the user's footage on word boundaries

From `words.json`, build a list of kept ranges. Each range starts 0.06 s before its first word and ends 0.10 s after its last word (keep padding within 0.03 to 0.2 s). Extract each range with fades:

```bash
# one kept range: start A, end B, duration D=B-A
ffmpeg -n -ss <A> -to <B> -i raw/take.mp4 -af "afade=t=in:d=0.03,afade=t=out:st=<D-0.03>:d=0.03" \
  -vf "scale=1080:1920:force_original_aspect_ratio=increase,crop=1080:1920,setsar=1,fps=30" $ENC edit/seg_001.mp4
```

Find long silences to remove:

```bash
ffmpeg -i raw/take.mp4 -af silencedetect=noise=-35dB:d=0.6 -f null - 2>&1 | grep silence_
```

## 5. Join blocks or segments

All parts made with the same `$ENC` settings, so a stream copy join is safe:

```bash
printf "file 'b01.mp4'\nfile 'b02.mp4'\n" > edit/list.txt  # use exactly the approved blocks, in order
ffmpeg -n -f concat -safe 0 -i edit/list.txt -c copy edit/joined.mp4
```

## 6. Avatar picture-in-picture

Avatar at 33% width, bottom right, above the bottom 20% zone, only between T1 and T2:

```bash
ffmpeg -n -i edit/joined.mp4 -i avatar/avatar_all.mp4 -filter_complex "\
[1:v]scale=360:-2,setpts=PTS-STARTPTS[pip];\
[0:v][pip]overlay=W-w-40:H-h-420:enable='between(t,<T1>,<T2>)'[v]" \
-map "[v]" -map 0:a $ENC edit/pip.mp4
```

For full-frame avatar blocks, build that block from the avatar clip in step 3 instead of the b-roll clip.

## 7. Punch-in zoom on an emphasis word

Zoom to 1.12 between T1 and T2 (the word plus about 0.3 s), centred:

```bash
ffmpeg -n -i edit/pip.mp4 -filter_complex "\
[0:v]zoompan=z='if(between(in_time,<T1>,<T2>),1.12,1)':x='iw/2-(iw/zoom/2)':y='ih/2-(ih/zoom/2)':d=1:s=1080x1920:fps=30[v]" \
-map "[v]" -map 0:a $ENC edit/zoom.mp4
```

For several words, chain conditions: `z='if(between(in_time,4.2,4.8)+between(in_time,12.1,12.7),1.12,1)'`. If your ffmpeg build lacks `in_time` in zoompan, split the video at T1 and T2, scale and crop the middle part (`scale=iw*1.12:-2,crop=1080:1920`), and join again.

## 8. Music under the voice (ducking)

```bash
ffmpeg -n -i edit/zoom.mp4 -i music/bed.mp3 -filter_complex "\
[0:a]asplit=2[voice][key];\
[1:a]aresample=48000,volume=0.35,afade=t=in:d=0.5[m];\
[m][key]sidechaincompress=threshold=0.03:ratio=8:attack=20:release=350[duck];\
[voice][duck]amix=inputs=2:duration=first:normalize=0[a]" \
-map 0:v -map "[a]" -c:v copy -c:a aac -b:a 192k -ar 48000 edit/music.mp4
```

Add a music fade out at the end with `afade=t=out:st=<END-1.5>:d=1.5` on `[m]`.

## 9. Loudness to about -14 LUFS (two passes)

Pass 1, measure:

```bash
ffmpeg -i edit/music.mp4 -af loudnorm=I=-14:TP=-1.5:LRA=11:print_format=json -f null - 2>&1 | tail -n 12
```

Pass 2, apply with the measured values:

```bash
ffmpeg -n -i edit/music.mp4 -af "loudnorm=I=-14:TP=-1.5:LRA=11:measured_I=<input_i>:measured_TP=<input_tp>:measured_LRA=<input_lra>:measured_thresh=<input_thresh>:offset=<target_offset>:linear=true" \
  -c:v copy -c:a aac -b:a 192k -ar 48000 edit/loud.mp4
```

## 10. Captions: script words, transcript timing, 2 to 4 words

Use a checked word list with fields w, s and e in seconds, and script.txt with the approved words. From the project directory run the included script with the path to this skill folder. The last argument is the preferred group size, 2–4.

```bash
python3 "$SKILL_DIR/scripts/captions.py" edit/words.json script.txt edit/captions.ass "coarser" 3
```

Only capitalization and punctuation differences are normalized. If the script stops on extra, missing or different words, listen and repair the alignment or the take. Never conceal a spoken mismatch with captions. Groups follow timing and punctuation when feasible. Check the printed sizes and disclose departures from the requested count. The default style targets 1080 × 1920. Review line wrapping and position in both exports. For languages without whitespace word boundaries use reviewed phrase timings instead.

Burn captions as the **last** video step:

```bash
ffmpeg -n -i edit/loud.mp4 -vf "subtitles=edit/captions.ass:fontsdir=<folder with Montserrat>" \
  -c:v libx264 -preset medium -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart edit/final_9x16.mp4
```

In the sandbox, find the font folder with `fc-list | grep -i montserrat`.

## 11. 16:9 version with a blurred background

```bash
ffmpeg -n -i edit/final_9x16.mp4 -filter_complex "\
[0:v]split=2[bg][fg];\
[bg]scale=1920:1080:force_original_aspect_ratio=increase,crop=1920:1080,boxblur=30:2[bgb];\
[fg]scale=-2:1080[fgs];\
[bgb][fgs]overlay=(W-w)/2:0[v]" \
-map "[v]" -map 0:a -c:v libx264 -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart edit/final_16x9.mp4
```

Only use a reframe tool when available and authorized.

## 12. Upload from the sandbox

1. Call `media_upload` for `edit/final_9x16.mp4` (content type `video/mp4`). It returns an `upload_url`.
2. Run the render and the upload in the same `sandbox_exec` command:
   ```bash
   <render command> && curl -f -X PUT -H 'Content-Type: video/mp4' --upload-file edit/final_9x16.mp4 '<upload_url>'
   ```
3. After HTTP 200, call `media_confirm`.

Long renders: run with `background: true`, poll the status file, and upload in the same background command.
