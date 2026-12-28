# Tool 5. Clean backgrounds: first remove the texture, then paint the light

A detailed background looks great as a still. In video, grass blades, bark, cracks, bricks and tiles "boil" from frame to frame and fight the hero. Remove the small stuff first, build the place from 7 to 10 big shapes, and only then paint the light. The order matters: light on a busy texture makes even more noise.

## The stages

| Stage | What you do | Model on Higgsfield |
|---|---|---|
| 1. Source | A detailed place: the idea and the composition you like | Nano Banana 3, Seedream, Anime Studio location |
| 2. Clean cel (optional) | Redraw it bigger and smoother, with one thin even line | Anime Studio location |
| 3. Own palette (optional) | Change only the colour, max two changes at a time | Anime Studio location |
| 4. Gouache masses | Each object becomes one mass, one light and one shadow tone | Seedream 5.5 with the source as reference |
| 5. Light | One source with a clear shape, 5 tones, 1 accent | Seedream 5.5 with stage 4 as reference |

If you already like the colours, skip 2 and 3: go 1, 4, 5. Make 2 variants per stage and build the next stage from the better one.

## The main trick: describe each object as a number of strokes

"Remove textures" or "no cracks" does not tell the model what to paint instead. Name each object as strokes:

| Object | Write |
|---|---|
| Door | one plain smooth slab in a plain frame, one shadow stroke down its side, one dab for the knob |
| Tree | one pale vertical stroke with one shadow side |
| Far forest, foliage | one flat dark mass with a soft uneven top |
| Field of flowers | one long dark mass with one band of dabs along its top, five big flowers near the lens |
| Water, puddle | one flat sweep with one reflection stroke |
| House, shop | one plain block, each window one darker flat patch |
| Tiled floor | large plain squares, each a single flat sweep |
| Clouds | long thin sweeps, or five dabs |
| Lamp, sign | one warm dab with a soft glow, or one clean glowing stroke |
| Machine, box | one plain box, one shadow side |

## Stage 4 prompt

```
Repaint this place from scratch as a hand-painted anime film background in opaque poster gouache, keeping the same view, the same landmarks and the same colours: [LANDMARKS WITH COLOURS, LEFT / MIDDLE / RIGHT]. PAINTING. Everything is laid down by hand with a wide flat brush in a few broad generous strokes. Each object is one simple mass: one light colour, one shadow colour, one or two single strokes for its edge. [EACH OBJECT AS A NUMBER OF STROKES]. Shapes meet edge to edge as colour against colour, edges slightly soft and uneven from the hand, large calm areas are left open and simple. The picture reads from across a room as [7-10] big shapes. Empty place, no people, no writing.
```

## Five answers before the light

1. **Source.** One, and it exists in this place: sun, moon, a window, a sign, the water surface.
2. **Shape.** A band, an arch, a wedge, a pillar, a path. With a hard edge.
3. **Where it lands.** On what matters for the story. Then it stops.
4. **Five tones of one family,** from shadow to light, as HEX. Shadow is the deep colour of this world, never black or grey.
5. **One accent.** Small or far away.

Shadow takes a bit more than half of the picture (about two thirds at night), light about a quarter.

## Stage 5 prompt

```
Repaint image 1 as the same place, same composition, same camera, same objects in the same positions. [WHAT MUST NOT CHANGE]. It stays a hand-painted opaque gouache background of an animated film, without any ink outline. Only a little more richness inside what is already there: a second layer of clearly shaped brush strokes inside the large colour masses, three tones on the nearest objects, a clearer middle distance. The foreground stays exactly as empty as in image 1: nothing is added to it. THE LIGHT IS NEW, and it is the main change. [TIME OF DAY, e.g. "a glowing early evening, not night: the sky keeps the colours of image 1, one step deeper."] The only source is [SOURCE]. Its light [SHAPE] and lands on [WHERE], and stops. Everything else lies in shadow: [SHADOW COLOURS]. Single hot accent: [ACCENT]. The whole picture is built from one family of five tones, from deep to pale: [HEX1], [HEX2], [HEX3], [HEX4], [HEX5]; plus the one accent [HEX]. These are paint colours only: no swatches and no codes are drawn. A little more than half of the picture is the quiet shadow mass, flat, calm and full of colour, with every object still easy to read in it; the light covers about a quarter. Light and shadow meet in hard, clean, drawn edges. In shadow every object takes the shadow colour of this world, saturated and rich, never black, grey or murky. Surfaces stay smooth: no grain, no cracks, no seams, no speckles. Empty of people. No words, no frame.
```

## What breaks and how to fix it

| You see | Write |
|---|---|
| Everything went to night, the colours died | "It is a glowing early evening, not night: the sky keeps the colours of image 1, one step deeper." |
| Bushes and stones grew in the foreground | "The foreground stays exactly as empty as in image 1." |
| Grey, muddy shadow | "takes the shadow colour of this world, clearly a colour, never black, grey or murky" |
| A door opened, an extra house appeared | Name the state: "The door is SHUT. Exactly four houses, in the same places." |
| Colour codes drawn into the picture | "These are paint colours only: no swatches and no codes are drawn." |
| Texture is still there | Go back to stage 4 and give that object a number of strokes. |
| The place changed | One or two changes at a time; call everything else "the same". |

## In the video prompt

Add this to every clip that uses such a place:

```
BACKGROUND. The place is a hand-painted gouache plate as in its reference: a few broad flat brush strokes, big soft colour masses, one light and one shadow tone per object, no ink lines on it. Walls, floor, furniture and machines are plain smooth shapes, painted loosely by hand, also in close-ups and while the camera moves. Only the characters carry a thin ink line and cel shading.
```

And so the hero never melts into the place:

```
FIGURES IN THIS LIGHT. Each figure is painted in two flat tones, the shadow tone and the light tone of this scene, with a hard clean edge between them. The light comes from the same side as on the background. A thin pale rim of light runs along the hair and shoulders. The costume keeps its own colour and always stands against a part of the background of another tone. Hand-drawn cel, not 3D.
```

## Checklist

- 7 to 10 big shapes read from across the room.
- No cracks, bark, seams, speckles or single grass blades.
- One light source with a clear shape and a hard edge.
- Coloured shadow, objects still readable in it.
- Five tones of one family and one accent.
- Objects in the same places, nothing extra.
- A calm spot for the hero, in a different tone from the costume.
