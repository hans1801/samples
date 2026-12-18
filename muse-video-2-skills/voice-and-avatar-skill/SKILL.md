---
name: voice-and-avatar-skill
description: Check native speech or add measured TTS, optional music and an approved presenter to planned video scenes. Use for voiceovers, take fit, consent and avatar layout.
metadata:
  version: "1.1.0"
---

# Voice and avatar for Muse Video 2 videos

Step 3 of the "video studio" workflow:

```
video-plan -> scenes -> voice-and-avatar -> auto-edit -> quality-gate
                        (this skill)
```

Input: a locked `plan.json` (voice lines, block lengths, voice and avatar choices) and the clips from `scenes-skill`.
Output: `voice/voice01.wav ...`, optional `avatar/avatar01.mp4 ...`, and `voice-takes.json` with measured lengths.

Use the active plan version. For native or on_camera audio retain the video’s existing track. For a legacy plan infer on_camera from on_screen_speech=true. Inspect the clip by ear when possible and estimate the actual speech interval separately from container length. Check wording, speaker, timing, repeated sounds and clipping. Record the method. Skip separate TTS for these and silent blocks. Never layer a duplicate voice.

## 1. Pick the voice

**Preset voice.** Call `list_voices`. Use only returned metadata. If language and tone filters are unavailable, offer up to three named presets with available previews and explain what needs listening. Save the exact `voice_id` and voice type the tool returns. Never invent a voice id.

**Cloned voice.** Only with consent:
- The user must say the voice is theirs, or that they have written permission from its owner.
- Never clone a public figure, a celebrity or any voice the user cannot show rights to.
- Use a verified, available cloning tool with a clean sample (one speaker, no music, quiet room). Read its schema for sample length and format.
- Save `"consent": true` and the date in `plan.json` under `voice`.

## 2. Generate and measure each take

1. Read the live audio model schema first: `models_search` with type `audio` and query `text to speech`, then `models_get` with the chosen exact model_id. Check required variant and voice fields. Use only parameters in the schema.
2. Price the full set with `estimate_audio_cost`. Show the total. Confirm the exact spend is authorized.
3. Start with a single approved take. Check the take and ask the creator to approve it before any remaining batch. For each authorized TTS block, generate the line with `generate_audio`. Save the job id right away.
4. Check jobs_wait and recover pending IDs before any resubmission. On completion download the take and measure it with `ffprobe` (locally or with `sandbox_exec`). See `auto-edit-skill` references for the command.

### The take-length gate

For a block of `S` seconds, the take must last between **S - 2.0 s and S - 0.2 s**.

- Too long: propose a shorter line, keeping the meaning and emphasis word. Get approval for changes and the new quote before regenerating.
- Too short by a lot: add a few words, or accept and note the extra silence.
- **Never speed up or slow down the audio** to make it fit. Sped-up voices sound fake and break lip-sync.
- At most **3 attempts per line**. If it still fails, stop, report the block and the measured lengths, and let the user choose: a longer block, a shorter line, or accept.
- Before changing a locked line, confirm the edit and any retry cost. Save the next version as plan.v2.json or later and update the active filename. Captions must use the final words.

Record each take in `voice-takes.json`: block, attempt, text, seconds, pass or fail.

## 3. Avatar (only when asked)

Use an avatar only when the plan says `format: avatar` or `mixed`. Never turn an incidental photo into a presenter.

### Consent and identity
- A real person's face needs `avatar.consent: true` in the plan: the user says it is them or they have permission.
- No celebrities, public figures or look-alikes.
- An invented presenter is fine: quote and obtain approval before making one still with `generate_image` (Muse Image if available) from a written description, and keep it as the identity reference.

### Make the talking clips
1. Find the right tool in the live catalog. Call `models_search` with type `video` and a query like "talking head from photo and audio" or "lip-sync face to voice recording". Verify the intended exact ID and supported inputs with `models_get`.
2. Price one block with `estimate_video_cost`, show the total for all avatar blocks, wait for the ok.
3. Generate **one avatar clip per block** from the identity image and that block's **approved** voice take. Render block 1 first, check lips, face and timing, get the user's ok, then do the rest.
4. Check each clip: the mouth matches the words, the face matches the reference, no frozen first frames, no extra people, no text. Trim a frozen start before compositing.

### Avatar as a separate layer
Keep the avatar and the b-roll as separate files. The edit composites them:

| Part | Layout |
|---|---|
| Hook block (first 1.5 to 6 s) | Avatar **full frame**, looking at the camera. Builds trust fast. |
| Middle blocks | Muse Video 2 b-roll full frame, avatar **picture-in-picture** in a corner (default bottom right, about 30 to 35% of the width, above the app's button zone). |
| CTA block | Avatar full frame again, or large PiP. |

Write the layout per block into the next approved plan version under `avatar.layout_by_block`. `auto-edit-skill` reads it.

A second option for real-person footage the user recorded: lip-sync their existing video to a new take with a lip-sync model found the same way. Never change what a real person appears to say without their consent.

## 4. Music (optional)

Use an approved user-owned track or verify a music model with models_search and models_get, quote it and obtain approval before generating one instrumental track with generate_audio. Note the mood from the plan. No real song names in prompts. The edit ducks it under the voice.

## Hand off

Report: takes per block with seconds, any block that needed a rewrite (old and new line), avatar clips ready, verified charges or quotes labeled as estimates. Then: "Next: auto-edit?"

## Never

- Never speed up audio to fit.
- Never clone a voice or animate a real face without consent.
- Never invent voice ids or model parameters.
- Never generate a whole batch before block 1 is approved.
