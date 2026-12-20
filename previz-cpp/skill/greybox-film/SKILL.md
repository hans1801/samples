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
   - `s.capsule(V3 feet, V3 top, Col, radius=0.24)`: **a person in the previz you send to the model.** One tilted cylinder from the feet to the top of the head, no arms or legs. Lean it to run, shorten it to crouch or roll, lay it down to slide, lift both points to jump.
   - `s.person(Pose, Col body, height=1.75, stride=0, crouch=0..1, Col head)`: an articulated figure, only for planning on your own (see "Previz for generation"). Faces +Z at yaw 0; the black band on the face shows where it looks. `stride = 0.4*sin(t*7)` to walk.
   - Lights and screens: `s.glow = true;` before adding the shape and `s.glow = false;` after it (no shading).
   - Sky and fog: `s.sky = C::orange;` and `s.fog = 300;` (metres; 0 turns it off).
   - Positive `pitch` lifts the front (+Z) of a piece; positive `yaw` turns it towards +X.
   - `Pose{pos, yaw, pitch, roll}` and `pose.apply(point)` to attach parts to an object.
   - `ease(t, t0, t1)` smooth 0→1 ramp; `lerp(a, b, u)`; `deg(degrees)`.
   - Flat colours in `C::` (red, black, yellow, blue, green, orange, purple, steel, water, building, road…). **Give every main object its own colour** and list them in a comment at the top of the file.
   - `Film film; film.build = scene; film.shots = {{start, end, "note", [&](double t, double u){ return cam(pos, target, lens); }}, ...}; return run(film, argc, argv);`
   - Put the action in functions of time (`hero(t)`, `suvZ(t)`) so every camera sees the same thing.
3. Keep scale and screen direction across cuts. Keep the subject inside the frame.

## Previz for generation (mandatory when it goes to a video model)
Tested with Seedance 2.6 Flash on the same scene, old and new prompt, each with articulated figures and with capsules: **articulated figures ruin the motion.** The model copies their stiff poses even when the prompt says the bodies come from the text. No wording replaces this; only the shapes do.
- **Every person is a capsule** (`s.capsule`), never `s.person`: it keeps the intention (leaning, crouching, jumping, rolling, sliding) and leaves the body to the model.
- **Only what is touched or moves**, with its real silhouette: the obstacle to vault, the wall to run on, the gap to jump. The set dressing (city, windows, scaffolding, signs) goes in the prompt, not in C++. The set is plain volumes.
- **Nothing appears out of nowhere.** Every character is already in frame, or entering it, on frame 0.
- **Avoid shapes the model can misread.** A bright empty doorway became stairs going up; make it a dark opening and say in the prompt where the stairs go.
- **The model copies the previz camera.** A fast whip pan gives blurred frames where the action is lost; an over-dramatic reveal gives a confusing ending. Keep camera moves readable around the key action.
- **Propose wide, action-driven camera moves from the first version**, not a still or timid camera the user has to push. Pick from: a dive or a take-off; a chase glued to the subject; a 180–225° arc around the key moment; passing under or over an element; an ending that pushes in on the result. Wide does not mean shaky: no sway, no camera on a rocking boat, no wobbling subject; moves are smooth but big. The camera never holds still for more than about 1 second. To show two things, move the camera's position; do not whip-pan by only changing the target.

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
3. Prompt in English, in these blocks and in this order (plan it in the user's language, send it in English). The previz decides how the bodies move; the prompt decides how it looks.
   1. **What it is and the format:** "Live-action night chase on city rooftops, filmed for a feature film. One continuous 8-second handheld take, no cuts." (or the shots and cuts, if there are several).
   2. **What @video1 is for**, in three sentences: "@video1 is a rough layout, not the look." · what each shape marks, only what moves ("the red capsule is the courier, the two light-gray capsules are the guards") · "Use @video1 for the camera path, the route and the timing. The bodies and every move come from this text, performed by real stunt actors with natural, fluid motion and real weight."
   3. **THE PEOPLE** — age, build, hair, clothes and their fabric; real skin, sweat, breath.
   4. **THE PLACE** — the set dressing in words: materials and their state (rusty, wet, concrete), the light sources, the life around it (people, traffic) and continuity facts ("the stairs behind the door go down").
   5. **TIMING** — second by second, every action with its cause: "the skylight fills the path, **so** he runs along the wall".
   6. **LOOK** — in a cinematographer's words: cinema camera, lens in mm, practical lighting only (name the sources), film grain, real motion blur. This works better than "photorealistic".
   7. **AVOID** — the failures you have seen, by name: "video game look, 3D render look, CGI characters, plastic skin, stiff or robotic movement, mannequins, capsules, people appearing out of nowhere", plus "text, logos, brand names" and, for cars, products or clothes, "original unbranded designs, no badges".
   8. **Continuity** — "Keep the same people and outfits for the whole take."
   Add a line for **AUDIO** (the sound in words, no music unless the user wants it) if the model makes sound.
   **Never write** "exactly", "copy" or "follow the previz" (the model then copies the shapes too), a colour legend for the set dressing, or "the reference video" (write `@video1`). A full example is in `examples/rooftop-chase-prompt.md`.
4. Show the previz and the draft side by side (`ffmpeg ... hstack`) and check that every cut falls where it is in the previz. With the user's OK, make the final version with the full model, quoting first.

### Example with Seedance 2.6 (Higgsfield MCP)
This is how the example in the video was made: upload the MP4 with `media_upload` (PUT with curl) and `media_confirm`; draft with `seedance_2_6_flash`, 720p, `mode: omni_reference`, the previz with role `video_references` and images with role `image_references` (max 30 s); quote with `estimate_video_cost`; final version with `seedance_2_6`.

## Step 6 — Fix only what fails
- Weak shot: change it in `film.cpp`, render only that shot with `--shot N` and generate **only that shot** with the model, using that previz, the same images and the last frame of the previous shot as a reference image.
- Cut each piece by frame number and join them with FFmpeg. Keep the sound continuous across cuts.
