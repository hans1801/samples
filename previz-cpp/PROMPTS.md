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
Use [your video model] to make the scene in 16:9, [25] seconds, with sound. The previz sets the cuts, the framing and the timing; the images set the look.
Write the prompt in sections: GOAL, REFERENCES (what each previz colour is), LIFE / EXTRAS, CONTINUITY, TIMED SHOTS with seconds, VISUAL STYLE, AUDIO, EXCLUSIONS and MAINTAIN CONSISTENCY.
Describe what each object looks like ([a sleek red sports coupe with a low curved body and thin headlights]) so it does not come out as a box. Fill what is empty in the previz with life: [people on the sidewalks, traffic, parked cars]. Original designs, no badges or logos. No subtitles or on-screen text.
Make a draft first with the cheapest version of the model: quote it, wait for my OK and show me the previz and the draft side by side. Check that every cut falls where it is in the previz.
```

## 5. Fix one shot by changing a number

```
In shot [8] the jump looks too far away. Move the camera closer in film.cpp, render only that shot with --shot [8] and show it to me.
Then generate only that shot with [your video model], with its new previz, the same images and the last frame of shot [7] as a reference. Quote first.
Cut each piece by frame number and join them with FFmpeg, keeping the sound continuous across cuts.
```
