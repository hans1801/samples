# Tool 1. The shot blueprint (and tool 7, one continuous take)

Kling 4.5 can draw many shots in one generation. It follows a fixed order of blocks much better than a loose paragraph. Use the same blocks, in the same order, every time.

## The blocks

```
MULTI-SHOT SEQUENCE: [N] shots, [S] seconds. [N-1] hard cuts, at the numbered boundaries only. [What carries across the cuts: speed, a movement, silence.]
REFERENCES:
<<<image_1>>> [What to take from this picture, and what to ignore in it.]
<<<image_2>>> [...]
CONTEXT: [What happens, in 3 to 6 very short sentences.]
STYLE: [Drawing technique in craft words: era, line, paint, shadow shapes, frame rate, what lags, grain. "No CGI, no 3D shading."]
CONTINUITY: [Who stands on which side and faces where. What each person holds, in which hand. What is broken and stays broken. Who each character is inside, in one line of behaviour. What never appears.]
LIGHT: [The one source and its shape. Each main colour with its job, as HEX. Where the deep shadow sits. "No fill light."]
CAMERA: [One law for the whole scene, for example "it moves only with a body and stops when the body stops".]
SHOT 1 (0-3 s): Composition: [where things sit, in thirds or halves of the frame]. Camera: [lens in mm, height, tilt in degrees, move]. Action: [one action, the hand or foot named]. Light: [where the light and the shadow fall in this shot].
SHOT 2 (3-6 s): ...
SOUND: [Real sounds in order, with seconds if they matter. "No speech, no music" when a voice or score comes later.]
```

## What makes it work

- **REFERENCES say what to take and what to ignore.** "Only the shape counts, its sky and lamps stay out of the film." Without this the model copies everything in the picture.
- **"Panels, borders, colour strips and labels never appear."** Add it whenever a reference is a sheet or board.
- **Short shots.** 2 to 4 seconds per shot works well. Give the last shot or the key shot 1 or 2 seconds more.
- **Tilt the camera.** A small roll or tilt of 15 to 35 degrees in close shots makes the frame feel drawn by a layout artist.
- **Fixed light.** Say that the light stays still and the people move through it. Light that drifts with the camera looks like a 3D render.
- **Every side named.** "Her left hand on his right shoulder." "He stays at the left edge."
- **CONTEXT is short.** The shots carry the detail. CONTEXT only tells the model what the scene is about.
- **One personality line per character in CONTINUITY.** "She reads, decides, acts, and never panics." The model plays the whole scene in that key.

## Tool 7. Turn a multi-shot scene into one continuous take

When a multi-shot draft works, you can ask for the same scene as one flying camera move. Keep the same references, the same LIGHT and the same CONTINUITY. Change only three things:

1. The first line: `ONE CONTINUOUS TAKE, [S] seconds, no cut. The times below are stations on one single camera path, not shots.`
2. Add: `The way from station to station is always seen, whole, through the air.`
3. Rename SHOT blocks into stations with a short name: `0-3 s, THE LANDING: ...`. Say in each station where the camera flies next.

Add a CAMERA law for the flight: what it flies like (a small racing drone, a falling leaf), the lens, "it brakes a hand's width in front of the thing that counts, hangs there for a heartbeat, and shoots on", "nothing of the camera is ever seen".

Good for: trailers, chases, a "camera flies through the whole world" opening shot, a hook for Shorts.
Not good for: dialogue scenes and fast fights with many hits. Those need cuts.
