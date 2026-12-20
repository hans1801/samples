---
name: greybox-film
description: Planea una escena de cine como un grey box en C++ (formas grises, cámaras y cortes exactos) y la convierte en video real con Seedance 2.6 por el MCP de Higgsfield. Úsala cuando pidan planear tomas con código, un grey box, un storyboard en 3D o "dirigir" una escena antes de generarla con IA.
---

# Grey box en C++ → Seedance 2.6

Tú (el agente) escribes la escena en C++ con el motor `engine/greybox.h` de esta carpeta, la renderizas como un video gris y se la das a Seedance 2.6 como guía. El grey box decide **dónde va la cámara, qué lente usa, dónde está cada cosa y en qué cuadro cae cada corte**. Seedance pone el aspecto real.

Carpeta del kit: la que contiene `engine/greybox.h` (normalmente `samples/seedance-2-6-greybox-cpp`). Si no está, sigue `INSTALL-PROMPT.md`.

## Reglas
- No gastes créditos de Higgsfield sin cotizar primero (`estimate_video_cost`) y sin el OK del usuario.
- Pide permiso antes de instalar cualquier herramienta.
- Diseños originales: nada de personajes, marcas ni lugares con derechos.
- Todo en cuadros enteros a 24 fps. Los planos se tocan: `shot[i].end == shot[i+1].start`.

## Paso 1 — Lista de planos (no cuesta nada)
Con la idea del usuario, escribe una tabla: nº, cuadro inicial y final, posición de cámara, lente (mm), movimiento y acción. Entre 6 y 11 planos. Suma los segundos. **Espera su OK antes de programar.**

## Paso 2 — La película en C++
1. Copia `films/chase/` a `films/<nombre>/` y reescribe `film.cpp`, con `film.name = "<nombre>";` (si no, todo sale como `out/film.mp4`). Mira `films/chase/film.cpp` como ejemplo completo.
2. API del motor (todo en metros, Y hacia arriba):
   - `s.box(Pose, V3 tamaño, Col)` o `s.box(V3 base, V3 tamaño, Col, yaw)` — caja con origen en el centro de su base.
   - `s.cylinder(...)`, `s.sphere(centro, radio, Col)`, `s.ellipsoid(centro, V3 radios, Col)` (dunas, rocas, cúpulas), `s.ground(x0,z0,x1,z1,y,Col)`.
   - `s.person(Pose, Col cuerpo, altura=1.75, paso=0, agachado=0..1, Col cabeza)`: mira hacia +Z con yaw 0; la franja negra de la cara marca hacia dónde mira. `paso = 0.4*sin(t*7)` para caminar.
   - Luces y pantallas: `s.glow = true;` antes de añadir la forma y `s.glow = false;` después (sin sombreado).
   - Cielo y niebla: `s.sky = C::orange;` y `s.fog = 300;` (metros; 0 la apaga).
   - `pitch` positivo levanta el frente (+Z) de una pieza; `yaw` positivo gira hacia +X.
   - `Pose{pos, yaw, pitch, roll}` y `pose.apply(punto)` para colgar piezas de un objeto.
   - `ease(t, t0, t1)` rampa suave 0→1; `lerp(a, b, u)`; `deg(grados)`.
   - Colores planos en `C::` (red, black, yellow, blue, green, orange, purple, steel, water, building, road…). **Cada objeto principal con su color**, y anótalo en un comentario arriba del archivo.
   - `Film film; film.build = scene; film.shots = {{inicio, fin, "nota", [&](double t, double u){ return cam(pos, objetivo, lente); }}, ...}; return run(film, argc, argv);`
   - La acción va en funciones del tiempo (`hero(t)`, `suvZ(t)`) para que todas las cámaras vean lo mismo.
3. Mantén escala y dirección de pantalla entre cortes. Sujeto siempre dentro del cuadro.

## Paso 3 — Compilar y revisar (bucle hasta que se vea bien)
Ejecuta todo **desde la carpeta del kit** (`out/` y `build/` son relativas a ella).
```
mkdir -p build                    # la primera vez (Windows: mkdir build)
c++ -std=c++17 -O2 -I engine films/<nombre>/film.cpp -o build/<nombre>      # Mac / Linux
cl /std:c++17 /O2 /EHsc /I engine films\<nombre>\film.cpp /Fe:build\<nombre>.exe   # Windows (MSVC)
./build/<nombre> --table          # tabla de planos y suma de segundos
./build/<nombre> --sheet          # out/<nombre>_sheet.png: inicio, medio y fin de cada plano
./build/<nombre> --shot 7 --preview   # un solo plano, rápido
./build/<nombre>                  # película completa 1080p, 24 fps, sin sonido, cortes secos
```
Abre la hoja de contactos y revisa **cada fila**: ¿se ve el sujeto?, ¿la cámara quedó dentro de un objeto?, ¿los dos lados de cada corte (fin de una fila, inicio de la siguiente) tienen sentido? Corrige el número que falle en `film.cpp` y vuelve a renderizar. Muestra el video al usuario.

## Paso 4 — Imágenes de referencia (opcional, cuesta créditos)
Con Higgsfield: una hoja de personaje por protagonista, una imagen del lugar antes de que pase nada y primeros planos de los objetos clave. Diseños originales, sin texto.

## Paso 5 — Seedance 2.6
1. Sube `out/<nombre>.mp4` con `media_upload` (PUT con curl) y `media_confirm`.
2. Borrador barato primero: `seedance_2_6_flash`, 720p, `mode: omni_reference`, el grey box con rol `video_references`, imágenes con rol `image_references`, duración = duración del grey box (máx. 30 s), 16:9, con sonido. Cotiza y pide OK.
3. Prompt en inglés, por secciones:
   - **GOAL** — qué escena es, en una frase.
   - **REFERENCES** — qué significa cada color del grey box ("the red box is the hero car…") y qué imagen es cada cosa.
   - **LIFE / EXTRAS** — el grey box solo lleva lo que importa para la acción; Seedance deja vacío lo que está vacío. Describe aquí la gente, el tráfico, los animales o el ambiente de fondo, y di que las zonas vacías del grey box no son vacías en la película. No los modeles en C++: con el prompt basta.
   - **CONTINUITY** — qué no aparece hasta cierto plano.
   - **TIMED SHOTS** — un renglón por plano con sus segundos y su acción.
   - **VISUAL STYLE** — luz, lente, color; cuadro limpio, sin polvo ni humo tapando la lente.
   - **AUDIO** — el sonido descrito con palabras, sin música si no la quiere.
   - **EXCLUSIONS** — sin subtítulos, sin texto, sin logos, sin cajas grises. Si hay autos, productos o ropa: "original unbranded designs, no badges" (si no, salen marcas reales).
   - **MAINTAIN CONSISTENCY** — mismos personajes y objetos en todos los planos.
   Di que use el grey box **como guía de cámara, encuadre y cortes**, y que no copie su movimiento rígido cuadro por cuadro.
4. Muestra grey box y borrador lado a lado (`ffmpeg ... hstack`) y comprueba que cada corte cae donde está en el grey box. Con su OK, haz la versión final con `seedance_2_6` (720p o 1080p), cotizando antes.

## Paso 6 — Arreglar solo lo que falla
- Plano débil: cámbialo en `film.cpp`, renderízalo solo con `--shot N` y genera **solo ese plano** en Seedance con ese grey box, las mismas imágenes y el último cuadro del plano anterior como imagen de referencia.
- Corta cada pieza por número de cuadro y únelas con FFmpeg. Sonido continuo entre cortes.
