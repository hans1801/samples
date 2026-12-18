# Muse Video 2 prompt rules (real footage)

Use these creative guidelines as a starting point. Verify behavior on the chosen model with a pilot.

## The one rule

**Describe the scene, not the picture.** Write what a person standing on the set would see and hear: who is there, what is on the table, where the light comes from, what happens in what order, where the camera operator stands.

## Words to leave out

- Lenses: `50mm`, `wide-angle`, `macro`, `shallow depth of field`, `bokeh`
- Grading and texture: `cinematic`, `film grain`, `moody`, `warm tones`, `muted palette`
- Light as a style: `studio lighting`, `dramatic lighting`, `sharp focus`
- Quality tags: `8k`, `4k`, `masterpiece`, `ultra detailed`, `photorealistic`, `hyper-realistic`
- Speed looks: `slow motion`, `1000 fps`

Exception: a stylised look (2D drawn animation, clay). Name the technique in the first sentence and forbid the opposite: `Do not render it as 3D or photoreal.`

## Prompt order (connected prose, not tags)

1. **Shot contract.** `One continuous shot, no cuts, 10 seconds.` or `Three shots with hard cuts, the same woman in all shots.`
2. **Who.** Age, hair, clothes, one detail. Anything not stated gets invented.
3. **Where and what is there.** The room, the objects, one or two background people doing specific things. Small real mess (a coffee ring on the counter) is content, not style.
4. **Light as a fact.** Name sources that exist: `Daylight comes from the window on the left. A small lamp is on behind the counter.`
5. **Camera as a position.** Where it stands, how much it shows, what stays in frame: `The camera is held by someone standing across the counter. It stays at the same distance for the whole shot, showing her from the waist up with the grinder and both hands always in frame.`
6. **Actions in order, with ends.** One action per 4 to 5 seconds. Each action has a physical end: `she lifts the cup, drinks, and puts it down on the saucer.` Say how the clip ends.
7. **Dialogue.** In quotes, who says it, in what tone. **One or two short lines per 8 seconds at most.**
8. **`Audio:` line.** Name what makes each sound, then the negatives: `Audio: grinder whirring, cup set on saucer, quiet cafe chatter. No music.`

## When captions or voiceover are added later

Speech can lead to unrequested subtitles. If the edit adds captions or a voiceover later, end the prompt with:

`No subtitles, no on-screen text.`

For native narration request the exact off-camera line once and review the audio for repeated effects. If a separate voiceover will be laid on top, do not put spoken lines in the scene prompt. Write `Nobody speaks.` and keep ambient sound only in the `Audio:` line.

## Common failures and fixes

| Problem | Fix |
|---|---|
| Camera drifts into a close-up | Add `stays at the same distance for the whole shot` and name what must stay in frame. |
| Action left unfinished | Give each action its end state. Cut beats, not the description of each beat. |
| A sound pulls a person into frame | Say `off-screen; nobody appears in frame`. (Untested phrasing.) |
| Uninvited details appear (watch, logo) | State the absence: `no watch`, `No logos, no brand names on clothes or packaging.` |
| Dialogue scene breaks (colour shifts, hands) | Max two short lines. Do not describe light moving over faces. |
| Timing is off | Measure actual beat timing and dialogue onset. Do not depend on exact sync. |

## Timecoded beats

For clips over about 8 seconds, write beats: `0-3s: ... 3-7s: ... 7-10s: ...`. Verify order in the output.

## Original content only

No real brands, films, people, songs or characters in a prompt, file name or caption. Turn each into a plain description: `a matte white jar with a pump, no logo, no text`. Add `No logos, no brand names` to scenes with streets, shops, clothes or screens. The user's own product is fine; describe it from their reference image.

## Example (9:16, 12 s, small coffee roaster)

```text
One continuous shot, no cuts, 12 seconds, vertical. A woman in her thirties with short dark hair and a grey apron stands behind a small wooden counter in a narrow coffee roastery. Behind her, burlap sacks of beans are stacked against a brick wall and a man in the back is sweeping the floor. Daylight comes from a window on the left; one bare bulb hangs over the counter. The camera is held by someone standing across the counter; it stays at the same distance for the whole shot, showing her from the waist up with the brown paper bag and both her hands always in frame.
0-4s: she tears open the top of a brown paper bag of beans and holds it toward the camera.
4-8s: she pours a handful of beans onto the counter and spreads them flat with her fingers.
8-12s: she looks up at the camera and says, calmly, "Roasted on Monday. At your door by Thursday." The clip ends with her smiling, hand resting on the bag.
Audio: paper tearing, beans rattling on wood, broom on the floor in the back, her voice. No music. No logos, no text on the bag. No subtitles, no on-screen text.
```

Read the live model schema for allowed durations, aspect ratios and reference inputs before you use these numbers.
