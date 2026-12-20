# Example prompt: rooftop chase (8 s, one take)

The prompt that worked with a capsule previz (Seedance 2.6 Flash, 720p, 8 s, 16:9, no audio; the result is the GIF at the top of the README). `@video1` is the previz: plain volumes for what is touched, one capsule per person (red = courier, light gray = guards), small white lights for the flashlights. Everything else (the city, the windows, the scaffolding) is only in the text.

Tested on the same scene: articulated figures in the previz made the model copy their stiff poses even with a prompt like this one; capsules gave natural motion and a filmed look. This third version also calmed the previz camera (no whip pan during the vault, a slow side move at the end), because the model copies the camera. The previz decides how the bodies move; the prompt decides how it looks.

```text
Live-action night chase on city rooftops, filmed for a feature film. One continuous 8-second handheld take, no cuts.

@video1 is a rough layout, not the look. Its colored capsules only mark where each person is and when they move: the red capsule is the courier, the two light-gray capsules are the guards, and the small white lights are their flashlights. Use @video1 for the camera path, the route across the roofs and the timing. The bodies, the running and every parkour move come from this text, performed by real stunt actors with natural, fluid motion and real weight.

THE PEOPLE: the courier is a lean man in his late twenties with short dark hair, a worn red bomber jacket, dark jeans and grey running shoes. The guards are two heavier men in black security uniforms with radios on their belts, each holding a flashlight. Real skin, real fabric, sweat, breath visible in the cold air.

THE PLACE: the flat roof of an old apartment building in a big city at night. A grey metal access door in a small concrete stair hut; the stairs behind it go down into the building. Rusty ventilation ducts and a large air-conditioning unit, a concrete machine room with a steel door, a glass skylight lit from below, a wide gap to a lower neighboring roof, an old billboard frame on steel legs, and a steel I-beam reaching to a construction site with yellow scaffolding. Lit windows in the surrounding buildings, wet roof surfaces reflecting city light.

TIMING:
0-1 s: the courier bursts out of the metal door and sprints toward the camera; the two guards are already coming out right behind him with flashlights.
1-1.6 s: the gap between the ducts is blocked by the air-conditioning unit; he plants both hands on it and vaults over sideways without slowing, toward the camera.
2-2.9 s: the guards clumsily climb over the unit.
2.3-3.3 s: the glass skylight fills the path, so he runs three steps along the machine room wall beside it and drops back to the roof. At 3.8 s the guards stop at the glass and aim their flashlights at him.
3.9-4.8 s: the roof ends; he leaps across the gap to the lower roof, lands and goes straight into a shoulder roll.
5.85-6.55 s: the billboard frame blocks the roof; he drops onto his back into a long feet-first slide under it and pops back up on the other side.
7.3-8 s: he steps onto the narrow steel beam and balances with his arms out; the camera slowly drifts out to the side past the roof edge, revealing the long drop to the street below him.

LOOK: shot on a cinema camera with a 35mm lens, practical lighting only (sodium streetlights, lit windows, flashlight beams), natural contrast, light film grain, realistic motion blur, cold night air.

AVOID: video game look, 3D render look, CGI characters, plastic skin, stiff or robotic movement, mannequins, capsules or cylinders, people appearing out of nowhere, stairs going up, text, logos, brand names.

Keep the same three people and the same outfits for the whole take.
```
