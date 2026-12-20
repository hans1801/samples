---
name: greybox-film
description: Plan a film scene as a C++ previz (simple shapes, exact cameras and frame-accurate cuts) and use it as the reference video for an AI video model. Use it when the user asks to plan shots with code, make a previz, a grey box or a 3D storyboard, or to "direct" a scene before generating it with AI.
---

# C++ previz → your video model

You (the agent) write the scene in C++ with the engine `engine/greybox.h` in this folder, render it as a grey video (the previz) and give it to a video model as a guide. The previz decides **where the camera is, which lens it uses, where everything is and on which frame each cut falls**. The model adds the real look. It works with any model that accepts a reference video.

Kit folder: the one that contains `engine/greybox.h` (usually `samples/previz-cpp`). If it is missing, follow `INSTALL-PROMPT.md`.

Talk to the user in their own language.

## Rules
- Never spend credits on any service without a quote first and the user's OK.
- Ask before installing any tool.
- Original designs only: no copyrighted characters, brands or landmarks.
- Whole frames at 24 fps. Shots touch: `shot[i].end == shot[i+1].start`.

## Step 1 — Shot list (free)
From the user's idea, write a table: number, start and end frame, camera position, lens (mm), movement and action. 6 to 11 shots. Add up the seconds. **Wait for the user's OK before writing code.**

## Step 2 — The film in C++
1. Copy `films/chase/` to `films/<name>/` and rewrite `film.cpp`, with `film.name = "<name>";` (otherwise everything is written as `out/film.mp4`). Use `films/chase/film.cpp` as the full example.
2. Engine API (metres, Y is up):
   - `s.box(Pose, V3 size, Col)` or `s.box(V3 base, V3 size, Col, yaw)` — box with its origin at the centre of its base.
   - `s.cylinder(Pose, radius, height, Col)`, `s.sphere(centre, radius, Col)`, `s.ellipsoid(centre, V3 radii, Col)` (dunes, rocks, domes), `s.ground(x0,z0,x1,z1,y,Col)`.
   - `s.person(Pose, Col body, height=1.75, stride=0, crouch=0..1, Col head)`: faces +Z at yaw 0; the black band on the face shows where it looks. `stride = 0.4*sin(t*7)` to walk.
   - Lights and screens: `s.glow = true;` before adding the shape and `s.glow = false;` after it (no shading).
   - Sky and fog: `s.sky = C::orange;` and `s.fog = 300;` (metres; 0 turns it off).
   - Positive `pitch` lifts the front (+Z) of a piece; positive `yaw` turns it towards +X.
   - `Pose{pos, yaw, pitch, roll}` and `pose.apply(point)` to attach parts to an object.
   - `ease(t, t0, t1)` smooth 0→1 ramp; `lerp(a, b, u)`; `deg(degrees)`.
   - Flat colours in `C::` (red, black, yellow, blue, green, orange, purple, steel, water, building, road…). **Give every main object its own colour** and list them in a comment at the top of the file.
   - `Film film; film.build = scene; film.shots = {{start, end, "note", [&](double t, double u){ return cam(pos, target, lens); }}, ...}; return run(film, argc, argv);`
   - Put the action in functions of time (`hero(t)`, `suvZ(t)`) so every camera sees the same thing.
3. Keep scale and screen direction across cuts. Keep the subject inside the frame.

## Self-review before showing anything (mandatory)
The user should get a good previz on the first try, not a draft they have to fix. Before you show a shot table or a previz, check it against these questions, fix what fails, and only then show it:
1. **Motive, obstacle, goal.** Every character wants something, something is in the way, and every move is forced by the place or the story (a chase, a blocked path, the only way out). No decorative stunts: nobody runs in a straight line or jumps onto a railing for no reason.
2. **Would a prompt alone get this?** If yes (a simple orbit, someone walking), it is not worth a previz. Add what a prompt cannot ask for precisely: choreography between several bodies, cause and effect on an exact second, a fixed order of actions.
3. **Cause before effect.** The camera shows the cause before the result: the chasers before the escape, the obstacle before the jump.
4. **Why is this object here in the real world?** Every object belongs to something that would exist in that place, never a loose piece placed only for the action. A wall to run on is the side of a rooftop machine room with a door, a roof and a water tank, not a panel standing in the middle of the roof.
5. Review your own contact sheet (Step 3) with these questions before the user sees it.

## Step 3 — Build and review (loop until it looks right)
Run everything **from the kit folder** (`out/` and `build/` are relative to it).
```
mkdir -p build                    # first time only (Windows: mkdir build)
c++ -std=c++17 -O2 -I engine films/<name>/film.cpp -o build/<name>      # Mac / Linux
cl /std:c++17 /O2 /EHsc /I engine films\<name>\film.cpp /Fe:build\<name>.exe   # Windows (MSVC)
./build/<name> --table            # shot table and total seconds
./build/<name> --sheet            # out/<name>_sheet.png: start, middle and end of every shot
./build/<name> --shot 7 --preview # one shot, fast
./build/<name>                    # full film, 1080p, 24 fps, no sound, hard cuts
```
Open the contact sheet and check **every row**: is the subject visible? Did the camera end up inside an object? Do both sides of each cut (end of one row, start of the next) make sense? Fix the number that is wrong in `film.cpp` and render again. Show the video to the user.

## Step 4 — Reference images (optional, costs credits)
With the user's image model: one character sheet per main character, one image of the location before anything happens, and close-ups of the key objects. Original designs, no text.

## Step 5 — Generate with the video model
1. Ask which model the user has (it must accept a reference video) and upload `out/<name>.mp4` the way that model needs.
2. Cheap draft first: the cheapest or fastest version of the model, low resolution, the previz as the reference video, duration = previz duration, 16:9, with sound if the model has it. Quote and ask for the OK.
3. Prompt in English, in sections:
   - **GOAL** — what the scene is, in one sentence.
   - **REFERENCES** — what each colour in the previz means ("the red box is the hero car…") and which image is which. **Describe what each object looks like** ("a sleek original red sports coupe, low curved body, thin headlights"): if you only say "the red car", the model may copy the box.
   - **LIFE / EXTRAS** — the previz only holds what matters for the action; the model leaves empty what is empty. Describe the people, traffic, animals or background life here, and say that empty areas of the previz are not empty in the film. Do not model them in C++: the prompt is enough.
   - **CONTINUITY** — what does not appear until a given shot.
   - **TIMED SHOTS** — one line per shot with its seconds and its action.
   - **VISUAL STYLE** — light from real sources (the sun behind the buildings, a lamp), lens, colour; a clean frame, no dust or smoke covering the lens.
   - **AUDIO** — the sound described in words; no music unless the user wants it.
   - **EXCLUSIONS** — no subtitles, no text, no logos, no grey boxes. For cars, products or clothes: "original unbranded designs, no badges" (otherwise real brands appear).
   - **MAINTAIN CONSISTENCY** — same characters and objects in every shot.
   Say to use the previz **as a guide for camera, framing and cuts**, without copying its stiff motion frame by frame.
4. Show the previz and the draft side by side (`ffmpeg ... hstack`) and check that every cut falls where it is in the previz. With the user's OK, make the final version with the full model, quoting first.

### Example with Seedance 2.6 (Higgsfield MCP)
This is how the example in the video was made: upload the MP4 with `media_upload` (PUT with curl) and `media_confirm`; draft with `seedance_2_6_flash`, 720p, `mode: omni_reference`, the previz with role `video_references` and images with role `image_references` (max 30 s); quote with `estimate_video_cost`; final version with `seedance_2_6`.

## Step 6 — Fix only what fails
- Weak shot: change it in `film.cpp`, render only that shot with `--shot N` and generate **only that shot** with the model, using that previz, the same images and the last frame of the previous shot as a reference image.
- Cut each piece by frame number and join them with FFmpeg. Keep the sound continuous across cuts.
