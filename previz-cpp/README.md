# 🎬 Previz en C++: dirige tu video con IA antes de generarlo

Planea una escena de cine con código antes de pagar un solo segundo de video. Un motor 3D mínimo en C++ dibuja la escena con formas simples: dónde va la cámara, qué lente usa, dónde está cada cosa y en qué cuadro cae cada corte. Ese video gris (el **previz**) se lo das a tu modelo de video como guía, y el modelo pone el aspecto real.

Sirve con cualquier modelo de video que acepte **un video de referencia**. El previz es un MP4 normal.

> 📺 **Video en YouTube:** (pronto)

![Hoja de contactos del ejemplo](examples/chase_sheet.png)

---

## ⚡ Instalación en un solo prompt

Necesitas Claude Code o Codex. Copia el prompt de [`INSTALL-PROMPT.md`](INSTALL-PROMPT.md) en tu agente: clona esta carpeta, revisa que tengas compilador de C++ y FFmpeg (te pide permiso antes de instalar nada), instala la skill y renderiza el ejemplo.

El previz es gratis e ilimitado: solo pagas el video final en el modelo que elijas.

---

## 📋 Qué hay en la carpeta

| Archivo | Qué es |
|---|---|
| [`engine/greybox.h`](engine/greybox.h) | El motor: un solo archivo de C++, sin dependencias. Dibuja cajas, cilindros, esferas y personas (cápsulas) con colores planos, mueve cámaras con lentes reales y escribe el MP4 con FFmpeg. |
| [`films/chase/film.cpp`](films/chase/film.cpp) | Ejemplo de 25 s y 9 planos: un auto rojo escapa de una camioneta negra y salta un puente levadizo. |
| [`skill/greybox-film/`](skill/greybox-film/SKILL.md) | La skill para tu agente: de la idea a la tabla de planos, al previz, al prompt para tu modelo de video y a arreglar solo los planos que fallen. |
| [`PROMPTS.md`](PROMPTS.md) | Los prompts del flujo completo, en orden. |
| [`INSTALL-PROMPT.md`](INSTALL-PROMPT.md) | El prompt de instalación. |
| [`AGENTS.md`](AGENTS.md) | Instrucciones para Codex y otros agentes. |
| [`examples/`](examples/) | El previz del ejemplo ya renderizado, su hoja de contactos y un prompt completo que funcionó ([`rooftop-chase-prompt.md`](examples/rooftop-chase-prompt.md)). |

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

---

## 🎥 Ejemplo: cómo lo usé con Seedance 2.6

Lo probé con Seedance 2.6 por el [MCP de Higgsfield](https://higgsfield.ai/mcp). En el borrador con Seedance 2.6 Flash a 720p, los 8 cortes del ejemplo cayeron a menos de un cuadro de donde están en el previz. El paso a paso está en la skill, en "Example with Seedance 2.6".

**Lo que aprendí probando:** las personas van como **cápsulas**, sin brazos ni piernas. Con muñecos articulados, el modelo copia sus poses rígidas aunque el prompt diga que no. El previz decide cómo se mueve el cuerpo y el prompt decide cómo se ve: por eso el prompt va en 8 bloques (qué es, para qué sirve el previz, personas, lugar, tiempos con su causa, aspecto de cine, qué evitar y continuidad) y nunca dice "copia el previz exactamente". La skill ya trae estas reglas.

La skill, los prompts y el prompt de instalación están en inglés para que la IA los siga mejor; el agente te responde en tu idioma.
