# 🎬 Previz en C++: dirige tu video con IA antes de generarlo

Decide la cámara, el recorrido y el segundo exacto de cada acción **antes de gastar un solo crédito**. Tu agente dibuja la escena con formas simples en C++, y ese video gris (el **previz**) guía a tu modelo de video.

![Previz en C++ a la izquierda, resultado con Seedance 2.6 Flash a la derecha](examples/previz-vs-result.gif)

<sub>Izquierda: el previz (gratis, se renderiza en segundos). Derecha: borrador con Seedance 2.6 Flash a 720p, usando ese previz y el prompt de [`examples/rooftop-chase-prompt.md`](examples/rooftop-chase-prompt.md). Personas generadas con IA.</sub>

> 📺 **Video en YouTube:** (pronto)

---

## 🧭 Cómo funciona

| | Paso | Quién lo hace | Costo |
|---|---|---|---|
| 1 | Cuentas la idea en una frase y apruebas la tabla de planos | Tú | Gratis |
| 2 | El agente arma el previz en C++ y revisa su propia hoja de cuadros | El agente | Gratis |
| 3 | El agente escribe el prompt en 8 bloques y genera con tu modelo de video | El agente, con tu OK | Créditos del modelo |
| 4 | Si un plano falla, cambias un número y regeneras solo ese plano | Tú y el agente | Solo ese plano |

**El previz decide cómo se mueve todo; el prompt decide cómo se ve.** Sirve con cualquier modelo de video que acepte un video de referencia: el previz es un MP4 normal.

---

## ⚡ Instalación en un solo prompt

Necesitas Claude Code o Codex. Copia el prompt de [`INSTALL-PROMPT.md`](INSTALL-PROMPT.md) en tu agente: clona esta carpeta, revisa que tengas compilador de C++ y FFmpeg (te pide permiso antes de instalar nada), instala la skill y renderiza el ejemplo.

---

## 💡 Lo que aprendí probando

- **Las personas van como cápsulas**, sin brazos ni piernas. Con muñecos articulados, el modelo copia sus poses rígidas aunque el prompt diga que no.
- **Solo se modela lo que se toca**: el obstáculo que se salta, la pared por la que se corre. La ciudad, las ventanas y los carteles van en el texto.
- **Nada aparece de la nada**: todos están en cuadro, o entrando, desde el primer segundo.
- **El modelo copia la cámara del previz**: un giro brusco da cuadros borrosos justo en la acción.
- **El prompt va en 8 bloques**: qué es, para qué sirve el previz, las personas, el lugar, los tiempos con su causa, el aspecto de cine, qué evitar y la continuidad. Nunca dice "copia el previz exactamente".
- **Cada movimiento tiene un motivo**: alguien quiere algo y algo se lo impide. Si un prompt solo daría lo mismo, el previz no hace falta.

La skill ya trae todas estas reglas, así que tu agente no repite estos errores.

---

## 📋 Qué hay en la carpeta

| Archivo | Qué es |
|---|---|
| [`skill/greybox-film/`](skill/greybox-film/SKILL.md) | La skill para tu agente: de la idea a la tabla de planos, al previz, al prompt y a arreglar solo los planos que fallen. |
| [`engine/greybox.h`](engine/greybox.h) | El motor: un solo archivo de C++, sin dependencias. Cajas, cilindros, esferas y personas como cápsulas, cámaras con lentes reales y MP4 con FFmpeg. |
| [`examples/rooftop-chase-prompt.md`](examples/rooftop-chase-prompt.md) | Un prompt completo que funcionó, el del GIF de arriba. |
| [`films/chase/film.cpp`](films/chase/film.cpp) | Ejemplo de 25 s y 9 planos: un auto rojo escapa de una camioneta negra y salta un puente levadizo. |
| [`PROMPTS.md`](PROMPTS.md) | Los prompts del flujo completo, en orden. |
| [`INSTALL-PROMPT.md`](INSTALL-PROMPT.md) | El prompt de instalación. |
| [`AGENTS.md`](AGENTS.md) | Instrucciones para Codex y otros agentes. |

La skill, los prompts y el prompt de instalación están en inglés para que la IA los siga mejor; el agente te responde en tu idioma.

---

## 🛠 Comandos del motor

Todo se ejecuta desde esta carpeta.

```bash
mkdir -p build                 # la primera vez
c++ -std=c++17 -O2 -I engine films/chase/film.cpp -o build/chase   # compilar (Mac / Linux)
./build/chase --table          # tabla de planos y suma de segundos
./build/chase --sheet          # hoja de cuadros: inicio, medio y fin de cada plano
./build/chase --shot 8         # renderizar solo el plano 8
./build/chase --preview        # media resolución, para revisar rápido
./build/chase                  # película completa: 1080p, 24 fps, sin sonido, cortes secos
```

En Windows: `mkdir build` y luego `cl /std:c++17 /O2 /EHsc /I engine films\chase\film.cpp /Fe:build\chase.exe`.

El ejemplo completo (600 cuadros en 1080p) se renderiza en unos 30 segundos en un Mac, sin GPU. Esta es su hoja de cuadros, la que el agente revisa antes de mostrarte nada:

![Hoja de cuadros del ejemplo de la persecución](examples/chase_sheet.png)

---

## 🎥 Cómo lo usé con Seedance 2.6

Lo probé con Seedance 2.6 por el [MCP de Higgsfield](https://higgsfield.ai/mcp). En el borrador con Seedance 2.6 Flash a 720p, los 8 cortes del ejemplo de la persecución cayeron a menos de un cuadro de donde están en el previz. El paso a paso está en la skill, en "Example with Seedance 2.6".
