# Prompts for the full workflow

Use them in order. Change what is in [brackets]. [Your video model] is any model that accepts a reference video. Your agent will answer in your language.

## 1. Plan the shots (free)

```
Use the greybox-film skill. I want a [25]-second film scene: [a red car escapes a black SUV through the city and jumps a drawbridge that is opening].
Give me the shot list as a table at 24 fps: number, start and end frame, camera position, lens, movement and action. Between [8 and 11] shots. Wait for my OK before writing code.
```

## 2. Build the previz in C++

```
Write the scene in films/[name]/film.cpp with the kit's engine. Give every main object its own flat colour and list what each colour means at the top.
Every person is a capsule (s.capsule), never an articulated figure. Model only what is touched or moves; the set dressing goes in the prompt. Everyone is in frame or entering it from frame 0.
Set every camera, lens and move from the table. Keep scale and screen direction across cuts. Check with --table that the shots add up to [25] seconds.
Make the contact sheet with --sheet first and check every row: the subject inside the frame, the camera outside objects, and both sides of every cut. Fix what fails.
Then render the full film in 1080p and show it to me.
```

## 3. Reference images (optional)

```
With [your image model], make the reference images for this scene: [the red car], [the black SUV] and [the city and the bridge before it opens]. Original designs, no text or logos. Quote before generating.
```

## 4. Film it with your video model

```
Use [your video model] to make the scene in 16:9, [25] seconds. The previz (@video1) sets the camera path, the route and the timing; the bodies and the look come from the text.
Write the prompt in English in these 8 blocks, in this order: what it is and the format · what @video1 is for ("a rough layout, not the look", what each shape marks, "the bodies and every move come from this text, performed by real actors with natural, fluid motion and real weight") · THE PEOPLE · THE PLACE · TIMING with the cause of each action · LOOK in a cinematographer's words · AVOID with the failures by name · continuity.
Never write "exactly", "copy" or "follow the previz". Original designs, no text, logos or badges. Use examples/rooftop-chase-prompt.md as the model.
Make a draft first with the cheapest version of the model: quote it, wait for my OK and show me the previz and the draft side by side.
```

## 5. Fix one shot by changing a number

```
In shot [8] the jump looks too far away. Move the camera closer in film.cpp, render only that shot with --shot [8] and show it to me.
Then generate only that shot with [your video model], with its new previz, the same images and the last frame of shot [7] as a reference. Quote first.
Cut each piece by frame number and join them with FFmpeg, keeping the sound continuous across cuts.
```
