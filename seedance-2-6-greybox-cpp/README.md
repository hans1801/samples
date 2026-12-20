# 🎬 Grey box en C++ para Seedance 2.6

Planea una escena de cine con código antes de pagar un solo segundo de video. Un motor 3D mínimo en C++ dibuja la escena con formas grises: dónde va la cámara, qué lente usa, dónde está cada cosa y en qué cuadro cae cada corte. Después **Seedance 2.6** usa ese video como guía y hace la escena real.

> 📺 **Video en YouTube:** (pronto)

![Hoja de contactos del ejemplo](examples/chase_sheet.png)

---

## ⚡ Instalación en un solo prompt

Necesitas Claude Code o Codex y el [MCP de Higgsfield](https://higgsfield.ai/mcp) conectado. Copia el prompt de [`INSTALL-PROMPT.md`](INSTALL-PROMPT.md) en tu agente: clona esta carpeta, revisa que tengas compilador de C++ y FFmpeg (te pide permiso antes de instalar nada), instala la skill y renderiza el ejemplo.

---

## 📋 Qué hay en la carpeta

| Archivo | Qué es |
|---|---|
| [`engine/greybox.h`](engine/greybox.h) | El motor: un solo archivo de C++, sin dependencias. Dibuja cajas, cilindros, esferas y personas con colores planos, mueve cámaras con lentes reales y escribe el MP4 con FFmpeg. |
| [`films/chase/film.cpp`](films/chase/film.cpp) | Ejemplo de 25 s y 9 planos: un auto rojo escapa de una camioneta negra y salta un puente levadizo. |
| [`skill/greybox-film/`](skill/greybox-film/SKILL.md) | La skill para tu agente: de la idea a la tabla de planos, al grey box, a Seedance 2.6 y a arreglar solo los planos que fallen. |
| [`PROMPTS.md`](PROMPTS.md) | Los prompts del flujo completo, en orden. |
| [`INSTALL-PROMPT.md`](INSTALL-PROMPT.md) | El prompt de instalación. |
| [`AGENTS.md`](AGENTS.md) | Instrucciones para Codex y otros agentes. |
| [`examples/`](examples/) | El grey box del ejemplo ya renderizado y su hoja de contactos. |

---

## 🛠 Comandos del motor

Todo se ejecuta desde esta carpeta.

```bash
mkdir -p build                 # la primera vez
c++ -std=c++17 -O2 -I engine films/chase/film.cpp -o build/chase   # compilar (Mac / Linux)
./build/chase --table          # tabla de planos y suma de segundos
./build/chase --sheet          # hoja de contactos: inicio, medio y fin de cada plano
./build/chase --shot 8         # renderizar solo el plano 8
./build/chase --preview        # media resolución, para revisar rápido
./build/chase                  # película completa: 1080p, 24 fps, sin sonido, cortes secos
```

En Windows: `mkdir build` y luego `cl /std:c++17 /O2 /EHsc /I engine films\chase\film.cpp /Fe:build\chase.exe`.

El ejemplo completo (600 cuadros en 1080p) se renderiza en unos 30 segundos en un Mac, sin GPU.
