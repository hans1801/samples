# Prompt de instalación (cópialo tal cual en Claude Code o Codex)

```
Instala el kit "grey box en C++ para Seedance 2.6":

1. Clona https://github.com/hans1801/samples en mi carpeta de proyectos y entra a samples/seedance-2-6-greybox-cpp.
2. Revisa si tengo un compilador de C++17 y FFmpeg. Si falta algo, dime qué falta y pídeme permiso antes de instalarlo
   (Mac: xcode-select --install y brew install ffmpeg · Windows: Visual Studio Build Tools y winget install ffmpeg · Linux: build-essential y ffmpeg).
3. Instala la skill skill/greybox-film: en Claude Code cópiala a ~/.claude/skills/greybox-film. En Codex basta con el AGENTS.md de la carpeta.
4. Desde la carpeta del kit, crea build/ y compila el ejemplo films/chase/film.cpp en build/chase, imprime la tabla de planos con --table, genera la hoja de contactos con --sheet
   y renderiza la película completa. Muéstrame la hoja y dime cuánto tardó.
5. Comprueba que el MCP de Higgsfield está conectado (higgsfield.ai/mcp). Si no lo está, dime cómo conectarlo. No generes nada todavía.
```

Después de instalarlo, pide una escena con la skill, por ejemplo:

```
Usa la skill greybox-film. Quiero una escena de [20] segundos: [una idea en una línea].
Primero dame la tabla de planos y espera mi OK.
```
