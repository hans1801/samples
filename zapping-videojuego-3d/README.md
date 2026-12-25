# 📺 Zapping: un videojuego 3D creado con un solo prompt

![Los menús de los dos juegos: a la izquierda, el de GPT-6.3 Astra; a la derecha, el de Claude Opus 5.6](imagenes/zapping-dos-versiones.jpg)

Este es el prompt que les di a **GPT-6.3 Astra** (ChatGPT) y a **Claude Opus 5.6** para que cada uno creara su propia versión del mismo videojuego. Los dos recibieron el mismo texto y las mismas herramientas.

> 📺 **Video en YouTube:** https://youtu.be/hyz_1yUjeSI

---

## 🎮 Juega las versiones que crearon

| Modelo | Versión 1 | Versión 2 |
|---|---|---|
| GPT-6.3 Astra | [Jugar](https://zapping.higgsfield.app) | [Jugar](https://zapping-segunda-senal.higgsfield.app) |
| Claude Opus 5.6 | [Jugar](https://zapping-game.higgsfield.app) | [Jugar](https://zapping-2.higgsfield.app) |

La versión 1 es la que salió de este prompt. En la versión 2, cada modelo buscó las cinco peores fallas de su propio juego y las corrigió.

---

## 📋 Qué hay en la carpeta

| Archivo | Para qué sirve |
|---|---|
| [`PROMPT.md`](PROMPT.md) | El prompt completo: historia, personajes, reglas, controles, estilo visual y revisiones |
| [`kit/`](kit) | Las herramientas que menciona el prompt y una prueba para comprobar que funcionan |

---

## ⚡ Cómo usarlo

Necesitas un agente que pueda crear archivos y usar la terminal, como **Claude Code** o **Codex**. También **Node.js**, **Blender** (disponible como `blender` en la terminal), **FFmpeg** y **Google Chrome**.

1. Crea una carpeta para tu juego y copia dentro la carpeta `kit`.
2. Instala las librerías y comprueba que todo funcione:

   ```bash
   cd kit
   npm install
   node probar.mjs
   ```

3. Conecta [Higgsfield MCP](https://higgsfield.ai/mcp) a tu agente. De ahí salen las imágenes, los videos, los modelos 3D y la música.
4. Abre tu agente en la carpeta del juego, copia todo el texto de [`PROMPT.md`](PROMPT.md) y pégalo.

---

## ⚠️ Antes de enviarlo

- **Créditos:** el prompt permite gastar hasta **360 créditos** de Higgsfield. Cambia ese número en la sección 6 si quieres gastar menos.
- **Publicación:** también le permite publicar el juego en internet. Si no quieres eso, borra el paso 7 de la sección 7 y quita «y publicar el juego» de la sección 6.
- **Tiempo:** en mi prueba, un modelo tardó 51 minutos y el otro, seis horas y media.
- **Resultado:** hice una sola prueba con cada modelo. Si lo repites, tu juego puede salir distinto.
- **Windows y Linux:** el kit está probado en Mac. En otro sistema, quita `--use-angle=metal` de `kit/probar.mjs`.

---

## ✏️ Cómo adaptarlo a tu idea

Cambia las secciones 1 a 4 (historia, personajes, juego y controles) por las tuyas y conserva de la 5 a la 9. Ahí está lo que obliga al modelo a planear, probar el juego y corregir sus errores antes de entregarlo.
