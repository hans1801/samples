---
name: video-plan-skill
description: Plan a faceless, presenter or mixed short video from a topic, reference links or a brief. Use for evidence, scene timing, voice budgets and plan approval before generation.
metadata:
  version: "1.1.0"
---

# Video plan for Muse Video 2

Step 1 of the "video studio" workflow:

```
video-plan -> scenes -> voice-and-avatar -> auto-edit -> quality-gate
(this skill)
```

Later skills read the active locked plan. Planning and public research can be free. Video analysis costs extra and needs separate authorization.

## 1. Read the inputs

Accept any of these:
- an idea in one line;
- `brief.md` from `content-brief-skill` (use its angles, hooks, proof points and CTA as given);
- 1 to 5 reference videos the user likes;
- the user's own footage to edit (then the plan describes cuts, not new scenes).

**References.** Follow references/social-evidence.md. If requested and no links are supplied, find up to three comparable public references. Apply the stated per-account baseline. Label metadata-only cases and inaccessible metrics. Capture verified hook type, shot lengths, caption placement, first product appearance, speech pace and ending. Reuse patterns only. No paid analysis by default.

## 2. Ask one bundled question

Find what is missing and ask it all in **one** message, with a default for each item. Example:

> Before I lock the plan, please confirm or change:
> 1. Length: 30 s
> 2. Format: faceless (b-roll + voiceover) / avatar (a talking presenter) / mixed
> 3. Platform: 9:16 for Shorts, Reels, TikTok. Also 16:9? no
> 4. Voice: calm female, English, US
> 5. Captions: yes, 2 to 4 words, bold, centred
> 6. Music: soft, low, no vocals
> 7. CTA: "Link in bio"
> 8. Visual style: real footage, daylight, small workshop

If the user says "just go", use the defaults and say which ones you used. Never ask a second round of questions unless an answer contradicts another.

## 3. Build the plan

### Timing rules
- **Hook in the first 1.5 s.** The first frame must already show something moving or a person mid-action. The first words state the problem, the surprise or the result. No logo intro, no "Hey guys".
- **Blocks of 5 to 10 s.** One idea per block. One scene per block (one Muse Video 2 clip).
- **Word budget: 2.2 to 2.6 spoken words per second.** A 10 s block takes 22 to 26 words. A 5 s block takes 11 to 13. Write the line, count the words, cut until it fits. Leave about 0.3 s of air at the end of each block.
- **CTA in the last block**, said and shown, 3 s minimum.
- For explainers use an arc: hook, build, turn, payoff. For ads: problem, product, proof, CTA.

### Shots
- For each block write a scene in the Muse Video 2 style: who, where, what happens with an end, light source, camera position. See `scenes-skill` for the full rules.
- Alternate shot sizes between blocks (wide, medium, close detail) so the cut feels alive.
- Set audio_mode for each block to tts, native, on_camera or silent. For tts keep speech out of the video prompt. A native off-camera narrator requires a model with verified native audio and a user-approved narration choice. Keep on_screen_speech true only for visible speech.
- Faces or presenters only when the user asked for them.

### Style key
One paragraph every generated scene will share: place type, time of day, light sources, wardrobe, colours of real objects, camera behaviour. Example: "A small ceramics workshop, morning daylight from a big window on the left, clay dust on the wooden table, the potter wears a dark green apron, hand-held camera at chest height." Flag whether a separate style frame is needed and quote it before generation.

### Captions, music, CTA
- Caption style: words per chunk (2 to 4), case, font weight, position (centre, lower third above the app buttons), highlight colour for emphasis words.
- Emphasis words: 1 per block at most. These get a punch-in zoom in the edit.
- Music mood: tempo, instruments, "no vocals". Volume always under the voice.

## 4. Write plan.json

Use the schema in `references/plan-schema.md`. Then show the user a short table:

| Block | Time | Voice line (words) | Scene | Emphasis |
|---|---|---|---|---|

If the user requests pricing, follow the scenes-skill quote procedure without starting a job. Identify separate charges and assumptions. Ask for approval of the plan. When the user says yes, set `"locked": true` and save. Record the active filename in the project notes. Send this exact filename to all subsequent skills. Locking alone never approves charges. After the lock:
- later skills must not change the voice lines, block count or style key without asking;
- any change creates `plan.v2.json` and keeps the old file.

## 5. Checks before locking

- Sum of block durations = target length (within 1 s).
- Every voice line is inside its word budget.
- Block 1 voice line and scene deliver the hook within 1.5 s.
- CTA block exists.
- Every factual claim has a source in `sources` or is removed.
- Keep third-party brands, people, films and songs out of generation prompts. Retain actual evidence links in source notes. Use only approved user assets.

## Never

- Never start generation from this skill.
- Bundle creative questions together. Keep consent and paid approvals separate.
- Never speed up the voice to fit the words. Cut words instead.
