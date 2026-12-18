---
name: scenes-skill
description: Render a locked video plan with Higgsfield, quote costs, check a single pilot and resume approved scenes using shared references. Use for scene generation and continuity checks.
metadata:
  version: "1.1.0"
---

# Scenes with Muse Video 2

Step 2 of the "video studio" workflow:

```
video-plan -> scenes -> voice-and-avatar -> auto-edit -> quality-gate
              (this skill)
```

For generation use a locked `plan.json` or its approved active version. For a quote alone use the draft. Return to video-plan-skill if a requested render has no locked plan.

Output: `clips/block01.mp4 ...`, optional `stills/style.png`, and `jobs.json`.

## 0. Check before spending

Read references/model-preflight.md. Run models_search then models_get to verify the exact target or expressly authorized alternative. Save the live schema. Check get_preferences if available and keep a consistent project folder. A request for pricing alone only needs a draft. For generation read the active locked plan. If any block length, ratio, reference or audio choice is unsupported, explain what would change, obtain agreement and save an updated plan before charging.

## 1. Write the prompts

For each block, write one prompt from `blocks[n].scene` and the `style_key`. Follow `references/prompt-rules.md`. Use the actual approved model name in the render log. The rules that matter most:

- **Describe the scene, not the picture.** No `cinematic`, `8k`, `50mm`, `bokeh`, `film grain`, `moody`, `photorealistic`.
- **Light as a fact.** Name real light sources: a window, a lamp, the sun behind a building.
- **Camera as a fixed position.** Where it stands, the distance, what always stays in frame. Add `stays at the same distance for the whole shot`.
- **Actions with ends.** One action per 4 to 5 s. Say how the clip ends.
- **Audio: line** naming each sound source.
- **Speech.** If `on_screen_speech` is true, put the exact line in quotes (1 or 2 short lines per 8 s max). For tts or silent blocks write `Nobody speaks.` For native narration specify an off-camera voice and the exact line once.
- **No burned-in text.** Captions come later, so end with `No subtitles, no on-screen text.`
- **Same words for the same things.** Copy the style key sentences word for word into every prompt. Describe a recurring person with the exact same sentence every time.
- Aspect ratio from `platforms[0]` (usually 9:16). Make 16:9 later by reframing or a separate render, only if the plan asks.

Save prompts into `prompts.json` keyed by block number.

## 2. Quote the entire requested scope

Show per-block estimate_video_cost quotes using the verified settings. Separate style-frame and identity image costs via estimate_image_cost, voice, optional music, avatar, analysis and retries. Quote tentative reference-dependent requests as provisional until the reference exists. If exact costs cannot be bounded, stop before spending beyond approval. Check that the creator approved each paid stage, including the first still. Never infer a whole batch from one sample.

## 3. Establish the style

Reuse approved reference media where available. For a recurring product or person, confirm rights and use consistent references. For a requested style frame, first verify the image model using models_search and models_get. Generate one approved still via generate_image, wait and inspect it. Request approval of the look before reusing it. If only a single text-to-video test is authorized, skip new still generation and mark continuity untested. For multi-shot consistency without usable references, explain the limitation before proceeding.

Recheck the exact quote including any approved reference IDs. For approval show the model, prompt, seconds, resolution, audio setting and credits. Use the same IDs and supported roles in every approved block.

## 4. Block 1 alone

1. Generate block 1 with `generate_video`. Write the job id to `jobs.json` the moment it returns:
   ```json
   { "1": { "job_id": "...", "status": "submitted", "prompt_hash": "...", "quoted_credits": null, "actual_credits": null } }
   ```
2. Wait with `jobs_wait`. On success, save a stable media ID or non-sensitive result path, download to `clips/block01.mp4` (locally, or in the Higgsfield sandbox with `sandbox_exec` + `curl` when there is no local shell).
3. Check it: make a contact sheet (see `quality-gate-skill`), look at it. Check: style matches the frame, the person or product matches the reference, no text or subtitles, the action finished, the camera held its distance.
4. Show it to the user. Stop for approval. Before a paid retry, identify the defect and obtain authorization for its quote. Respect the agreed cap and the limit of two fix rounds.

## 5. Batch the rest

1. After explicit approval of the inspected scene, remaining scope and cost, submit only the remaining authorized blocks with `generate_video_batch` (or one by one). Same model, same aspect ratio, same reference media ids and roles, same style key sentences.
2. Write each job id to `jobs.json` as soon as it returns.
3. Wait with `jobs_wait`. Download each clip with its block number in the name.
4. Check each clip like block 1. Re-render only the failing blocks. Ask before each paid retry. At most 2 retries per block, then report the problem and let the user decide.

## Resume and safety rules

- **Before any submit, read `jobs.json`.** If a block has a job id with status `queued`, `pending`, `submitted`, `in_progress` or `running`, poll it. Never submit it again.
- On a timeout or an unknown result, check the saved job id. Do not resubmit until you know the outcome.
- If the chat restarts, rebuild state from `jobs.json` and the files in `clips/`. Continue from the first block without a finished clip.
- Never overwrite a finished clip. A redo is saved as `block03_v2.mp4`, and `jobs.json` records which version is current.

## Hand off

When every block has an approved clip, report: block count, total seconds, measured credits or labeled estimates, any block with a known weakness. Then: "Next: voice and avatar?" (`voice-and-avatar-skill`), or straight to `auto-edit-skill` if the clips carry their own speech.

## Never

- Never invent model parameters. Read the live schema.
- Never batch before block 1 is approved.
- Never change references between blocks.
- Never use real brands, people, films or songs in prompts.
