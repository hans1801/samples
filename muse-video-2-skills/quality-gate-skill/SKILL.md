---
name: quality-gate-skill
description: Check edited video or one pilot for technical quality, speech, captions, continuity and delivery. Handle optional scoring separately and report missing evidence before release.
metadata:
  version: "1.1.0"
---

# Quality gate for Muse Video 2 videos

Step 5 of the "video studio" workflow:

```
video-plan -> scenes -> voice-and-avatar -> auto-edit -> quality-gate
                                                         (this skill)
```

Inputs: `edit/final_9x16.mp4` (and `final_16x9.mp4` if made), `plan.json`, the caption file, the reference images.
Output: `qa/qa-report.md` with pass or fail per check, the fixes made, and the final verdict.

Run the commands from `references/checks.md` locally, or in the Higgsfield sandbox with `sandbox_exec` when there is no local shell. Look at images through the sandbox `image_paths` field (small JPEGs, up to 4 per call).

## 1. The checks

Run applicable checks on each requested export and disclose any that are blocked. For pilots, distinguish the pilot target from the full plan. Mark irrelevant checks N/A. Do not stop at the first failure; collect everything, then fix.

| # | Check | Pass when |
|---|---|---|
| 1 | Duration | Within 0.5 s of `target_seconds` |
| 2 | Aspect and size | 1080x1920 for 9:16 (1920x1080 for 16:9) |
| 3 | Frame rate | The plan's fps (default 30), constant |
| 4 | Loudness | -14 LUFS +/- 1, true peak at or below -1.0 dBTP |
| 5 | Black frames | No black run of 0.3 s or more (except a planned end fade) |
| 6 | Frozen frames | No freeze of 1 s or more |
| 7 | Dead air | No silence of 1.2 s or more inside a voiced block |
| 8 | Hook | Speech starts before 0.5 s, the hook lands by 1.5 s, frame 1 has motion or a person mid-action |
| 9 | Captions: words | Every caption word matches the final script. No typos, no missing words |
| 10 | Captions: timing | Each chunk starts within 0.15 s of its first spoken word |
| 11 | Captions: place | Readable, inside the safe area, not covered by the avatar PiP |
| 12 | No burned-in text from the model | No subtitles or garbled text baked into the generated clips |
| 13 | Face drift | The same person looks the same in every block (compare with the reference) |
| 14 | Product drift | The product keeps its shape, colour and label area |
| 15 | Avatar | Lips match words, no frozen start, PiP in the planned corner |
| 16 | CTA | CTA is spoken and shown in the last block, on screen for 3 s or more |
| 17 | Cuts | Scene cuts fall at block starts. No surprise cuts inside a block |
| 18 | Optional prediction | Record a returned score or the reason it was unavailable. |

## 2. Look at the video yourself

Numbers are not enough. Always:

1. Make the contact sheet (one frame per second) and **look at it**. Write 3 to 5 lines on what you see: does the story read in order, does anything look wrong (hands, extra people, text, logos)?
2. Look at the hook strip (first 1.5 s at 4 frames per second).
3. Look at full-size frames at each block boundary and at the CTA.
4. If the agent can watch video natively, watch the full file once and note anything the stills miss (motion glitches, lip-sync).
5. Audio: you cannot hear audio from stills. Use the loudness, silence and transcript checks, and say that audio was checked by measurement, not by ear, unless the agent can play audio.

Report the actual model, source and output dimensions, any upscaling, camera direction, completed action, spoken wording and repeated effects. Verify native narration by ear if possible. A spoken hook that starts late must be flagged separately from a visual hook. Manual captions require a disclosed timing method. If the required sync tolerance could not be verified, mark it unchecked and keep the file a draft.

## 3. Optional prediction

Check the live tool list for virality_predictor. Only use it when available and authorized, following its current schema and checking its cost first. Only score verified final media. If unavailable, declined or failed, record “Prediction unavailable” with the reason. Proceed with labeled manual QA and omit a predictor ranking. Never fabricate a score or convert a manual opinion into one. Compare only two or more completed items with comparable settings and a common scoring method. Keep predictions separate from observed performance. A missing optional score alone does not fail technical QA. If the user explicitly requires a score, mark that deliverable incomplete. Record the tool, media ID, score, date and specific hook or retention notes when available. If the uploaded final is needed, use the verified media_upload → HTTP 200 → media_confirm flow. Report manual findings independently.

## 4. Fix rounds (at most two)

For each failed check, pick a permitted fix. Respect tighter user caps, get approval before any paid retry and never change a locked script without agreement.

| Failure | Fix | Skill |
|---|---|---|
| Duration, fps, size, loudness | Re-export with the right settings | auto-edit |
| Caption typo or timing | Fix the caption file, re-burn | auto-edit |
| Black or frozen frames, dead air | Trim or re-cut | auto-edit |
| Model burned in subtitles, garbled text, drift, broken hands | Re-render that block only (costs credits: ask first) | scenes |
| Voice too long or short | Rewrite the line, new take | voice-and-avatar |
| Weak hook | New first line or first shot (ask first) | video-plan, then scenes |

Then run every check again, not just the one you fixed. Fixes can break other things.

**Stop after two fix rounds.** If a check still fails, report it. Let the user decide: accept, change the plan, or spend more credits.

## 5. Write qa/qa-report.md

```markdown
# QA report: <title>, <date>
File: edit/final_9x16.mp4 (v2)
Verdict: PASS | FAIL (2 checks failed) | PASS WITH NOTES

| # | Check | Result | Measured | Note |
|---|---|---|---|---|
| 1 | Duration | pass | 30.1 s | |
| 4 | Loudness | pass | -14.2 LUFS, -1.6 dBTP | |
| 13 | Face drift | pass after fix | block 3 | hair colour changed; re-rendered in round 1, now pass |

What I looked at: contact sheet, hook strip, 6 boundary frames.
Not checked: audio by ear.
Optional prediction: <score or unavailable and why>. Hook notes: ...
Fix rounds used: 1 of 2.
```

## 6. Report to the user

- **All required checks pass:** give the file link or path, the 16:9 version if made, the virality notes, and the QA report path.
- **Any required check failed or remains unverified:** say "Not done." first. List what failed, what you tried, and the options. Give the current file only as a draft.

## Never

- Keep drafts labeled while any required check fails or is unchecked.
- Never skip the contact sheet.
- Never run more than two fix rounds without the user's ok.
- Never spend credits on a fix without asking.
