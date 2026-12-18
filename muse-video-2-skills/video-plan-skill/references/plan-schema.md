# Plan schema

This complete draft covers 45 seconds. Keep the names shown. Fill references only with observed evidence. Use the active version of the plan and retain previous files.

```json
{
  "version": 1,
  "locked": false,
  "title": "Why coffee tastes bitter at home",
  "format": "faceless",
  "platforms": [
    "9:16"
  ],
  "extra_ratios": [
    "16:9"
  ],
  "target_seconds": 45,
  "language": "en",
  "voice": {
    "kind": "preset",
    "description": "calm male, US",
    "voice_id": null
  },
  "avatar": null,
  "style_key": "Light maple kitchen counter, plain blue ceramic mug. Daylight comes from a window on the left. Fixed overhead camera.",
  "captions": {
    "enabled": true,
    "words_per_chunk": [
      2,
      4
    ],
    "case": "natural",
    "font": "Montserrat Bold",
    "position": "lower_third",
    "highlight_color": "#FFD400",
    "target_words": 3
  },
  "music": {
    "mood": "quiet plucked keys, no vocals",
    "under_voice": true
  },
  "cta": {
    "text": "Save this test",
    "block": 7
  },
  "blocks": [
    {
      "n": 1,
      "role": "hook",
      "start": 0,
      "seconds": 5,
      "voice_line": "Bitter coffee at home? Try a coarser grind on your next brew.",
      "word_budget": [
        11,
        13
      ],
      "emphasis_word": "coarser",
      "shot_size": "close",
      "scene": "Dark beans fall from a steel scoop onto a maple counter beside a plain blue mug, then settle.",
      "on_screen_speech": false,
      "audio_mode": "tts"
    },
    {
      "n": 2,
      "role": "build",
      "start": 5,
      "seconds": 7,
      "voice_line": "First, make a cup the way you usually do. Leave your coffee dose and water exactly the same.",
      "word_budget": [
        15,
        18
      ],
      "emphasis_word": "same",
      "shot_size": "wide",
      "scene": "A glass server fills over a scale and comes to rest.",
      "on_screen_speech": false,
      "audio_mode": "tts"
    },
    {
      "n": 3,
      "role": "build",
      "start": 12,
      "seconds": 7,
      "voice_line": "When the grounds are too fine, your cup of coffee may have more bitterness than you like.",
      "word_budget": [
        15,
        18
      ],
      "emphasis_word": "bitterness",
      "shot_size": "close",
      "scene": "A teaspoon drops fine coffee grounds onto a saucer and lifts away.",
      "on_screen_speech": false,
      "audio_mode": "tts"
    },
    {
      "n": 4,
      "role": "turn",
      "start": 19,
      "seconds": 7,
      "voice_line": "Turn your grinder one step coarser. Set a pinch of each grind on your counter to compare.",
      "word_budget": [
        15,
        18
      ],
      "emphasis_word": "step",
      "shot_size": "medium",
      "scene": "An adult hand turns a grinder dial one click and leaves the frame.",
      "on_screen_speech": false,
      "audio_mode": "tts"
    },
    {
      "n": 5,
      "role": "build",
      "start": 26,
      "seconds": 7,
      "voice_line": "Now brew again with the same amount of coffee and water. Let both cups cool a little.",
      "word_budget": [
        15,
        18
      ],
      "emphasis_word": "again",
      "shot_size": "close",
      "scene": "Water pours into a paper filter, then the stream stops.",
      "on_screen_speech": false,
      "audio_mode": "tts"
    },
    {
      "n": 6,
      "role": "payoff",
      "start": 33,
      "seconds": 6,
      "voice_line": "Taste both. If the new cup tastes sour, try a setting between the two.",
      "word_budget": [
        13,
        15
      ],
      "emphasis_word": "sour",
      "shot_size": "wide",
      "scene": "A second cup slides beside the blue mug and stops.",
      "on_screen_speech": false,
      "audio_mode": "tts"
    },
    {
      "n": 7,
      "role": "cta",
      "start": 39,
      "seconds": 6,
      "voice_line": "Save this test and change just one thing tomorrow. Which cup would you drink again?",
      "word_budget": [
        13,
        15
      ],
      "emphasis_word": "Save",
      "shot_size": "medium",
      "scene": "An adult hand selects the blue mug and lifts it out of frame.",
      "on_screen_speech": false,
      "audio_mode": "tts"
    }
  ],
  "references": [],
  "sources": [
    {
      "claim": "Test a coarser grind when over-extraction causes bitterness. Too coarse can taste sour.",
      "url": "https://www.youtube.com/watch?v=fTe1e1iYUhw"
    }
  ]
}
```

- format accepts faceless, avatar or mixed. For a presenter include avatar.image, avatar.consent, avatar.layout, avatar.pip_corner and layout_by_block. Obtain explicit consent for a real person. For a cloned voice record the owner’s permission and date.
- voice.kind may be preset, clone, native or none. Store the returned voice_type and voice_id when needed. Resolve audio_mode per block before locking. Use tts for separate speech, native for an off-camera voice in the video, on_camera for a visible speaker and silent for no speech. For silent blocks leave voice_line empty and skip speech checks. Record explicit exceptions for purely visual CTA or hook requirements.
- Include up to one emphasis word per block. Its spelling must match the final voice line. Count spoken words against [floor(seconds × 2.2), floor(seconds × 2.6)]. Confirm fit with real take measurements.
- Verify sequential starts with no gaps and that last start plus seconds equals the target. A short pilot needs a separate target. If only one scene is rendered, evaluate the sample against that scope while leaving full-project checks pending.
- For each reference record URL, evidence type, pattern, sample size and limitations. For each factual claim include a verifiable source. Keep sensitive information out of prompts.
