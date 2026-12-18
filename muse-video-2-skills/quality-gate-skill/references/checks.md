# Quality gate commands

Run locally or in the Higgsfield sandbox (`sandbox_exec`). `F` is the file under test. Run `mkdir -p qa` first.

## 1. Format

```bash
ffprobe -v error -show_entries format=duration:stream=codec_type,codec_name,width,height,r_frame_rate,avg_frame_rate,nb_frames,pix_fmt,sample_rate \
  -of json "$F"
```

Check each command exited successfully. An empty grep after a failed decode cannot establish a pass. Use packet timestamps if constant cadence is uncertain. Pass when: width x height matches the plan (1080x1920 for 9:16), fps is 30/1 (or the plan's fps), pix_fmt yuv420p, an audio stream exists, duration is within 0.5 s of `target_seconds`.

## 2. Loudness

```bash
ffmpeg -i "$F" -af ebur128=peak=true -f null - 2>&1 | grep -A 12 "Summary:"
```

Pass when integrated loudness is -14 LUFS +/- 1 and true peak is at or below -1.0 dBTP.

## 3. Black frames and frozen frames

```bash
ffmpeg -i "$F" -vf "blackdetect=d=0.3:pix_th=0.10" -an -f null - 2>&1 | grep black_start
ffmpeg -i "$F" -vf "freezedetect=n=0.003:d=1.0" -an -f null - 2>&1 | grep freeze_
```

Pass when there is no black run of 0.3 s or more (a planned fade to black at the very end is fine), and no freeze of 1 s or more. A freeze at the start of an avatar block usually means the talking clip opened on a still frame: trim it.

## 4. Silence inside the video

```bash
ffmpeg -i "$F" -af silencedetect=noise=-45dB:d=1.2 -f null - 2>&1 | grep silence_
```

Pass when no silence of 1.2 s or more falls inside a voiced block.

## 5. Hook in the first 1.5 s

```bash
ffmpeg -v error -n -ss 0 -t 1.5 -i "$F" -vf "fps=4,scale=270:-2,tile=6x1" -frames:v 1 -q:v 5 qa/hook.jpg
```

Look at `qa/hook.jpg` and the transcript: the first words start before 0.5 s, something moves or a person is mid-action in frame 1, and the hook line or its visual lands by 1.5 s.

## 6. Contact sheet (look at it)

One frame per second, tiled:

```bash
ffmpeg -v error -n -i "$F" -vf "fps=1,scale=180:-2,tile=6x5" -frames:v 1 -q:v 5 qa/sheet.jpg
```

For videos over 30 s, make more sheets with `-ss 30`, `-ss 60` and so on. JPEG keeps each sheet small (about 100 to 150 KB). The sandbox `image_paths` limit is 512 KB for all images in one call, so send 2 to 4 at a time. Lower `scale` if a sheet is too big.

Also grab full-size frames at each block boundary and at the CTA:

```bash
ffmpeg -v error -n -ss <t> -i "$F" -frames:v 1 -vf scale=540:-2 qa/frame_<t>.jpg
```

## 7. Scene cuts (are blocks where the plan says?)

```bash
ffmpeg -i "$F" -vf "select='gt(scene,0.3)',showinfo" -an -f null - 2>&1 | grep -o "pts_time:[0-9.]*"
```

Compare cut times with block starts in `plan.json`. A cut that is not in the plan means a clip cut itself into shots.

## 8. Captions vs script

1. Use independent final-mix word timings when available, or check by ear and mark the limits. Never validate timestamps against themselves.
2. Read the caption file (`.ass` or `.srt`).
3. Compare caption words with `plan.json` voice lines, word by word, ignoring case and punctuation. Every difference is a typo or a missing word. Fix them in the caption file, not the script.
4. Timing: each caption chunk should start within 0.15 s of its first spoken word.
5. Look at frames during 3 caption chunks: readable size, inside the safe area (not in the top 10% or bottom 20%), not covered by the PiP avatar.

## 9. Face and product drift

Put the reference image next to one frame from each block (a small grid). Check: same face shape, hair, clothes, skin tone; same product shape, colour and label area. Any block that looks like a different person or product fails.

```bash
ffmpeg -v error -n -i ref.png -i qa/frame_2.jpg -i qa/frame_10.jpg -i qa/frame_20.jpg \
  -filter_complex "[0:v]scale=-2:400[a];[1:v]scale=-2:400[b];[2:v]scale=-2:400[c];[3:v]scale=-2:400[d];[a][b][c][d]hstack=inputs=4" \
  -frames:v 1 qa/drift.jpg
```

## 10. Optional prediction

Check the live tool list for virality_predictor. Only use it when available and authorized, following its current schema and checking its cost first. Only score verified final media. If unavailable, declined or failed, record “Prediction unavailable” with the reason. Proceed with labeled manual QA and omit a predictor ranking. Never fabricate a score or convert a manual opinion into one. Compare only two or more completed items with comparable settings and a common scoring method. Keep predictions separate from observed performance. A missing optional score alone does not fail technical QA. If the user explicitly requires a score, mark that deliverable incomplete.
