# Install prompt (paste it as is into Claude Code or Codex)

```
Install the "C++ previz" kit. Talk to me in my language.

1. Clone https://github.com/hans1801/samples into my projects folder and go to samples/previz-cpp.
2. Check whether I have a C++17 compiler and FFmpeg. If something is missing, tell me what and ask before installing it
   (Mac: xcode-select --install and brew install ffmpeg · Windows: Visual Studio Build Tools and winget install ffmpeg · Linux: build-essential and ffmpeg).
3. Install the skill skill/greybox-film: in Claude Code copy it to ~/.claude/skills/greybox-film. In Codex the AGENTS.md in the folder is enough.
4. From the kit folder, create build/, compile the example films/chase/film.cpp into build/chase, print the shot table with --table, make the contact sheet with --sheet
   and render the full film. Show me the sheet and tell me how long it took.
5. Tell me which video models I have connected that accept a reference video. Do not generate anything yet.
```

After installing, ask for a scene with the skill, for example:

```
Use the greybox-film skill. I want a [20]-second scene: [a one-line idea].
Give me the shot table first and wait for my OK.
```
