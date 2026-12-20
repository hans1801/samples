# 🎬 Previz en C++: dirige tu video con IA antes de generarlo

![A la izquierda, el boceto en movimiento; a la derecha, el video final hecho con IA](examples/previz-vs-result.gif)

<sub>Izquierda: el boceto que dibujó el agente (gratis). Derecha: el video que hizo Seedance 2.6 Flash siguiendo ese boceto. Personas generadas con IA.</sub>

> 📺 **Video en YouTube:** (pronto)

---

## 🤔 El problema

Cuando le pides un video a una IA solo con texto, la IA decide por ti: dónde pone la cámara, cómo se mueve, en qué segundo pasa cada cosa. Si no te gusta, vuelves a generar y pagas otra vez, sin saber qué va a salir.

## 💡 La solución: un boceto en movimiento

Antes de generar, tu agente de IA (Claude Code o Codex) **dibuja la escena con formas simples**: bloques para los edificios, cilindros para las personas. Ese boceto en movimiento se llama **previz** (previsualización), y es lo que usan los directores de cine antes de filmar.

- **El previz es gratis.** Lo dibuja tu computadora en segundos, sin gastar créditos. Puedes cambiarlo todas las veces que quieras.
- **Ahí decides todo lo que se mueve:** la cámara, el recorrido de cada personaje y el segundo exacto de cada acción.
- **Después, el modelo de video lo usa como guía** y le pone el aspecto real: personas, materiales, luz. Tú solo pagas ese último paso.

Funciona con cualquier modelo de video que acepte un video de referencia (yo lo probé con Seedance 2.6).

---

## 🧭 Cómo se usa

1. **Le cuentas tu idea al agente en una frase.** Por ejemplo: "un mensajero escapa de dos guardias por las azoteas de noche".
2. **El agente te propone los planos** en una tabla: qué pasa en cada segundo y dónde está la cámara. Tú la apruebas o le pides cambios.
3. **El agente dibuja el previz** y te lo muestra. Si algo no te gusta ("la cámara gira muy rápido"), se lo dices y lo corrige. Todo esto sigue siendo gratis.
4. **El agente escribe el prompt y genera el video** con tu modelo, siempre después de decirte cuánto cuesta y esperar tu OK.
5. **Si un plano sale mal**, pides el cambio, el agente ajusta solo ese plano en el previz y regenera solo ese plano. Pagas segundos, no un video entero.

---

## ⚡ Instalación

Necesitas **Claude Code o Codex**. Copia el prompt de [`INSTALL-PROMPT.md`](INSTALL-PROMPT.md) y pégalo en tu agente. Él solo:

- descarga esta carpeta,
- revisa que tengas lo necesario (un compilador de C++ y FFmpeg) y te pide permiso antes de instalar algo,
- instala la skill (las instrucciones que sigue el agente),
- y dibuja un ejemplo para comprobar que todo funciona.

---

## 🧠 Lo que aprendí probando (ya viene incluido)

Probé varias escenas y estos errores costaron créditos. La skill ya los evita, para que tu agente no los repita:

- **Las personas se dibujan como cilindros, sin brazos ni piernas.** Si el boceto tiene muñecos con articulaciones, la IA copia sus poses rígidas y el video sale robótico. Con un cilindro, la IA solo sabe dónde está la persona y cuándo se mueve, y el cuerpo lo hace natural.
- **Solo se dibuja lo que se toca.** El muro que se salta o la pared por la que se corre van en el boceto. La ciudad, las ventanas y los carteles se describen en el texto.
- **La IA copia la cámara del boceto.** Si la cámara gira de golpe, el video sale borroso. Por eso el agente propone movimientos amplios pero suaves.
- **Cada movimiento tiene un motivo.** Si alguien salta, es porque algo le bloquea el camino. Así la escena se entiende sola.
- **El prompt sigue una estructura fija:** qué es la escena, para qué sirve el boceto, cómo son las personas, cómo es el lugar, qué pasa en cada segundo y por qué, qué aspecto de cine tiene, qué evitar y qué debe mantenerse igual. Hay un ejemplo completo que funcionó en [`examples/rooftop-chase-prompt.md`](examples/rooftop-chase-prompt.md).

---

## 📋 Qué hay en la carpeta

| Archivo | Para qué sirve |
|---|---|
| [`skill/greybox-film/`](skill/greybox-film/SKILL.md) | Las instrucciones que sigue tu agente: de tu idea a la tabla de planos, al previz, al prompt y a corregir solo lo que falle. |
| [`engine/greybox.h`](engine/greybox.h) | El programa que dibuja el previz. Un solo archivo de C++, no necesita nada más. |
| [`examples/rooftop-chase-prompt.md`](examples/rooftop-chase-prompt.md) | El prompt del video de arriba, para que veas cómo se escribe uno que funciona. |
| [`films/chase/`](films/chase/film.cpp) | Una escena de ejemplo: un auto escapa de una camioneta y salta un puente levadizo (25 s, 9 planos). |
| [`PROMPTS.md`](PROMPTS.md) | Los prompts para cada paso, por si prefieres escribirlos tú. |
| [`INSTALL-PROMPT.md`](INSTALL-PROMPT.md) | El prompt de instalación. |
| [`AGENTS.md`](AGENTS.md) | Reglas para Codex y otros agentes. |

Los archivos que lee la IA están en inglés porque los sigue mejor; el agente te responde en tu idioma.

---

## ❓ ¿Por qué C++ y no Blender?

Para decidir dónde va la cámara y quién se mueve cuándo, bastan formas simples. Blender sirve para mucho más, pero para esto es demasiado: hay que instalarlo, es pesado y la IA tiene que manejar una aplicación entera. En C++ la escena entera es un archivo de texto que la IA lee y cambia en segundos, y el ejemplo de 25 segundos se dibuja en unos 30 segundos en un Mac, sin tarjeta gráfica. Si buscas realismo en el propio boceto, Blender sigue siendo mejor.

---

## 🛠 Para quien quiera ver por dentro

No necesitas esto para usar el kit: el agente lo hace por ti. Todo se ejecuta desde esta carpeta.

```bash
mkdir -p build                 # la primera vez
c++ -std=c++17 -O2 -I engine films/chase/film.cpp -o build/chase   # compilar (Mac / Linux)
./build/chase --table          # tabla de planos y suma de segundos
./build/chase --sheet          # imagen con el inicio, medio y fin de cada plano
./build/chase --shot 8         # dibujar solo el plano 8
./build/chase --preview        # media resolución, para revisar rápido
./build/chase                  # video completo: 1080p, 24 fps, sin sonido
```

En Windows: `mkdir build` y luego `cl /std:c++17 /O2 /EHsc /I engine films\chase\film.cpp /Fe:build\chase.exe`.

Esta es la imagen de revisión del ejemplo, la que el agente mira antes de mostrarte nada:

![Imagen de revisión del ejemplo de la persecución](examples/chase_sheet.png)

---

## 🎥 Cómo lo usé con Seedance 2.6

Lo probé con Seedance 2.6 por el [MCP de Higgsfield](https://higgsfield.ai/mcp) (la conexión que deja a tu agente generar videos). En una prueba con Seedance 2.6 Flash a 720p, los 8 cortes de la escena de ejemplo cayeron en el mismo segundo que en el previz: 6 exactos y 2 a uno o dos cuadros. El paso a paso está en la skill, en "Example with Seedance 2.6".
