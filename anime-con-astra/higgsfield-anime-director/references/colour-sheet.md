# Tool 2. The scene colour sheet

Give the video model one sheet instead of many loose pictures. Kling 4.5 keeps the colours of the sheet and only lightly reinterprets them.

## Build the sheet

One image, about 16:12, on a dark neutral background:

1. **Top, large:** the empty place, no people. Ideally after tool 5 (clean backgrounds).
2. **Middle row:** 2 to 4 keyframes of the scene, the story beats in order. Make them with Nano Banana 3 from the cast sheets and the empty place.
3. **Bottom strip:** 5 colour swatches from deep shadow to brightest light, plus 1 accent. Write the HEX under each swatch and one or two words of its job.
4. **One line of light notes:** what shines, what shape the light has, what is shadow.

Ask the AI to build it in the Higgsfield sandbox with Python (Pillow), upload it to Higgsfield, and use it as reference image 1.

## In the prompt

In REFERENCES:

```
<<<image_1>>> The scene sheet. The large top picture is the place: layout, light and colours. The small pictures are story beats, not exact frames: every shot looks from its own place. The colour strip gives the paint colours named in LIGHT. Panels, borders, colour strips and labels never appear.
```

In LIGHT, give every HEX a job:

```
LIGHT: The only source is [the source]. [Its shape and where it falls.] Inside it, [HEX] on the side turned to the source, the brightest edge [HEX] on hair and cheek. Everything else sinks into [shadow world]: walls and floor [HEX], deep shadow and cloth in shadow [HEX], far background [HEX]. [Accent HEX] is the only accent and never lights a face. Skin stays skin: [light HEX] in the light, [shadow HEX] in shadow. No fill light.
```

## Keyframes: a beat or an exact frame?

The model reads keyframes as story beats. It takes the event and stages it its own way. That is usually good: the shots get more variety. If you need an exact frame, say so in words in that shot ("this shot is exactly keyframe 2: same camera, same positions"), or use tool 6.

## Tips

- One family of colours with one accent reads better than many bright colours.
- Shadow is a colour of this world (deep violet, deep teal), never plain black or grey.
- Skin needs its own light and shadow HEX, or it turns blue or orange in coloured light.
