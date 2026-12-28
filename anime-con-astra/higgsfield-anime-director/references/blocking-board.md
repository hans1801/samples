# Tool 6. Blocking boards: start and end from a grey previz

When characters must start and end in exact places (a duel where fighters swap sides, a chase that ends at a door, a game trailer that ends on the title pose), give the model a board with the start and the end layout. Characters then start where you planned and end close to where you planned.

## Build the board

1. **Make two previz frames** of the same place and camera: the start layout and the end layout. Plain grey clay shapes, flat grey sky, one simple coloured mannequin per character (teal for the hero, white for the rival, and so on). Ask Nano Banana 3 for "the same place as image 1, same camera, rebuilt as an untextured grey clay 3D previz", or block it in Higgsfield 3D scene tools if you want an animated previz.
2. **Put one board together** in the Higgsfield sandbox (Python, Pillow): top left the real place, top middle START, top right END, below them the character sheets.
3. **Put the board in the reference images,** not in the start frame slot. In the start frame slot the board itself shows up at the start of the clip.

## In the prompt

```
<<<image_1>>> The scene board. Top left is the actual place: layout, light and colours. Upper middle and upper right are START and END blocking only: the teal figure is [hero], the white figure is [rival]. Never render grey clay, mannequins, panels or text. Bottom left is [hero], bottom right is [rival]: drawing and costume, line for line, every frame.
```

In CONTINUITY say who stands where at the start and at the end "as in the START blocking" and "as in the END blocking". In the first and last shot write "the wide view of the START blocking" and "then the END blocking".

## What to expect

- Positions follow the board. The camera stays freer: the model moves it more creatively than the previz.
- Also start the clip with: "Start on full-screen hand-drawn animation from the first frame."
- The place on the board is small, so the model may simplify it. Keep the place picture large, or add the clean place as a second reference image.
