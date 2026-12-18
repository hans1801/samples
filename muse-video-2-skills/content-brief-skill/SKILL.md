---
name: content-brief-skill
description: Turn research into an evidence-based creator brief, organic scripts and paid ad prompts. Use for ideas, drafting, a quoted pilot, approved production or a campaign review.
metadata:
  version: "1.1.0"
---

# Research to creative

Read market-report.md or the supplied research and any learnings.md in the project. If evidence is missing, label assumptions and offer market-research-skill. Preserve any explicit user choices.

## 1. Write brief.md

Use the template in `references/brief-template.md`. Keep it to one page. Sections:

1. **Audience.** One sentence: who, what situation, what they want.
2. **Core promise.** One sentence the product can keep.
3. **Three angles.** Each angle has:
   - a one-line idea;
   - **evidence** from at least one report layer, with the link (a search query, a viral post, a long-running ad, a review quote);
   - who it is for.
   Use a supported gap where one exists. Label hypotheses. Do not pick three angles that a competitor already owns.
4. **Ten hooks in the customers' words.** Build them from the verbatim review quotes, the top search questions and the outlier post hooks. Keep each under 12 words. Adapt the language into original hooks and distinguish exact quotes from paraphrases. Mark the source of each hook.
5. **Proof points.** Only facts the user can back up: numbers, guarantees, ingredients, process. Ask the user to confirm any claim you are not sure about. Never invent a statistic, a review or a testimonial.
6. **Offer and CTA.** One offer, one CTA per ad.
7. **Clichés to avoid.** The hooks, visuals and phrases every competitor uses (from the paid and organic tables). New ads must look different.
8. **Platform specs.** Default: 9:16, 15 s, hook in the first 1.5 s, product visible by second 3, CTA in the last 3 s, safe zones clear (no key content in the top 10% and bottom 20% of the frame, where the app's buttons sit).

Show the brief. When drafts were requested, include them for review in the same response. Get creative approval before a render.

## 2. Plan the ad set

Default to **nine 15-second scripts • six organic posts and three paid ads**. Each of three angles gets two organic hooks and one paid hook. Use O1–O6 and A1–A3 in references/brief-template.md. Reserve the tenth hook as an alternate. Respect a user-specified mix or length and update the IDs and quotes. A script request authorizes drafting only. Include one row per script with ID, audience, angle, hook, format, timing, scene idea, proof and CTA.

Candidate formats to test
- **Real-moment demo:** a person uses the product in a real place, says one short line.
- **Problem then fix:** 0 to 4 s the problem, 4 to 12 s the product solves it, last 3 s the CTA.
- **Street-style reaction:** someone tries the product and reacts with one line.
- **Process close-up:** hands making or preparing the product, a voiceover is added later.

## 3. Write one prompt per script

Follow `references/prompt-rules.md` exactly. Short version:

- Describe the scene, not the picture. No `cinematic`, `8k`, `50mm`, `film grain`, `moody`.
- Name the light sources that exist in the scene.
- The camera has a fixed position and stays at the same distance. Name what stays in frame.
- Every action has an end. About one action per 4 to 5 seconds.
- Timecoded beats for clips over 8 s.
- At most 1 or 2 short spoken lines per 8 seconds. The hook starts in the first 1.5 s. Track spoken and visual hooks separately.
- End with an `Audio:` line that names each sound source.
- If captions or a voiceover will be added later, end with `No subtitles, no on-screen text.` because speech may produce unwanted subtitles.
- Describe the user's product from their reference image. No real brands, people or films. Add `No logos, no brand names` where the scene has packaging, clothes or screens other than the user's product.

Put all prompts in `prompts.md`, one code block per script, ready to copy.

## 4. Quote one pilot and stop at the approval gate

Read references/model-preflight.md before quoting or submitting anything. Use models_search and models_get. Respect explicit model and budget restrictions. Prepare a row for each requested item with ID, seconds, model, audio, media, resolution and quote. Separate analysis, stills, speech, music, optional scoring and retry charges. Show pilot-only cost, remaining cost and total. Keep unknown charges visible.

1. Select one representative ID with the user. An approved short test, for example A1-short, is a separate expense and leaves all nine full scripts unrendered. A full approved A1 leaves eight. Do not count the same clip twice.
2. With approval for the creative and the exact pilot cost, submit **one clip only** via generate_video. Save jobs.json, poll jobs_wait, inspect and show the completed pilot. Check the hook by 1.5 s, product by 3 s, requested sound count, dialogue, CTA, wording and shot direction. Flag any divergence, including an audio hit that repeats. Stop if it failed, is pending or cannot be checked.
3. Wait for explicit approval of the viewed clip and the remaining IDs and cost. Approval of a plan or pilot expense alone does not authorize any batch. If the user requested only one test, stop after the report. For approved production recheck jobs.json and quotes, then use generate_video_batch if available or submit the remaining authorized IDs individually. Save each returned ID immediately. Never publish or modify campaigns.

## 5. Review completed work
Write results.md with ID, model, evidence, strengths, defects, prediction status and keep or revise decision. Check the live tool list for virality_predictor. Only use it when available and authorized, following its current schema and checking its cost first. Only score verified final media. If unavailable, declined or failed, record “Prediction unavailable” with the reason. Proceed with labeled manual QA and omit a predictor ranking. Never fabricate a score or convert a manual opinion into one. Compare only two or more completed items with comparable settings and a common scoring method. Keep predictions separate from observed performance. A missing optional score alone does not fail technical QA. If the user explicitly requires a score, mark that deliverable incomplete.

For requested edits use voice-and-avatar-skill as needed, then auto-edit-skill and quality-gate-skill.

## 6. Weekly learning
On an authorized refresh, ask market-research-skill to update B, C and D, including new customer complaints. Append dated observations to learnings.md. Read only authorized first-party results or user exports. Record spend, impressions, 3-second views, clicks, results and attribution window. Compute hook rate and click rate over impressions, and cost per result only with positive denominators. Without comparable measurements, state that performance is unknown. Suggest new hooks and an angle tied to evidence. Treat causes as hypotheses. A refresh never authorizes spend, scheduling, ad retirement or publication.
