# Prompts del flujo completo

Cada prompt va en orden. Lo que está entre [corchetes] lo cambias tú. [Tu modelo de video] es cualquiera que acepte un video de referencia.

## 1. Planear los planos (no cuesta créditos)

```
Usa la skill greybox-film. Quiero una escena de cine de [25] segundos: [un auto rojo escapa de una camioneta negra por la ciudad y salta un puente levadizo que se está abriendo].
Dame la lista de planos en una tabla a 24 fps: número, cuadro inicial y final, posición de cámara, lente, movimiento y acción. Entre [8 y 11] planos. Espera mi OK antes de programar.
```

## 2. Construir el previz en C++

```
Programa la escena en films/[nombre]/film.cpp con el motor del kit. Cada objeto principal con su propio color plano, y anota arriba qué significa cada color.
Pon cada cámara, lente y movimiento de la tabla. Mantén la escala y la dirección de pantalla entre cortes. Comprueba con --table que los planos suman [25] segundos.
Haz primero la hoja de contactos con --sheet y revisa cada fila: el sujeto dentro del cuadro, la cámara fuera de los objetos y los dos lados de cada corte. Corrige lo que falle.
Luego renderiza la película completa en 1080p y muéstramela.
```

## 3. Imágenes de referencia (opcional)

```
Con [tu modelo de imagen], haz las imágenes de referencia de esta escena: [el auto rojo], [la camioneta negra] y [la ciudad y el puente antes de que se abra]. Diseños originales, sin texto ni logos. Cotiza antes de generar.
```

## 4. Filmarla con tu modelo de video

```
Usa [tu modelo de video] para hacer la escena en 16:9, [25] segundos, con sonido. El previz marca los cortes, el encuadre y el tiempo; las imágenes marcan el aspecto.
Escribe el prompt por secciones: GOAL, REFERENCES (qué es cada color del previz), LIFE / EXTRAS, CONTINUITY, TIMED SHOTS con segundos, VISUAL STYLE, AUDIO, EXCLUSIONS y MAINTAIN CONSISTENCY.
Describe cómo es cada objeto ([un deportivo rojo de líneas curvas y faros finos]) para que no salga como una caja. Lo que está vacío en el previz se llena con vida: [gente en las veredas, tráfico, autos estacionados]. Diseños originales, sin emblemas ni logos. Sin subtítulos ni texto en pantalla.
Primero un borrador en la versión más barata del modelo: cotízalo, espera mi OK y muéstrame el previz y el borrador lado a lado. Revisa que cada corte caiga donde está en el previz.
```

## 5. Arreglar un plano cambiando un número

```
En el plano [8] el salto se ve muy lejos. Acerca la cámara en film.cpp, renderiza solo ese plano con --shot [8] y muéstramelo.
Después genera solo ese plano con [tu modelo de video], con su nuevo previz, las mismas imágenes y el último cuadro del plano [7] como referencia. Cotiza antes.
Corta cada pieza por número de cuadro y únelas con FFmpeg, con el sonido continuo entre cortes.
```
