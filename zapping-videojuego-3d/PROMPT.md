Crea un videojuego 3D para el navegador llamado Zapping, en tercera persona. Tiene que verse y jugarse como un juego terminado, no como una prueba.

Trabaja solo, de principio a fin: no me hagas preguntas ni esperes mi aprobación. Si algo falla o falta un dato, decide tú, sigue y cuéntamelo al final.

# 1. LA HISTORIA
Lía repara televisores. Una noche de lluvia enciende uno muy antiguo y aparece el Señor Rating, presentador de un programa que ya nadie ve. Para recuperar a su público, se lleva a Tuerca, el perro de Lía, y lo convierte en su nueva estrella. Lía toma el control remoto y entra al televisor a rescatarlo.

Cada canal que supera le devuelve una parte de la señal. Con las tres, llega al estudio del Señor Rating. Al final, Lía y Tuerca vuelven a la sala y apagan el televisor.

# 2. LOS PERSONAJES
- Lía: joven adulta, pelo oscuro y corto, impermeable amarillo con capucha, botas rojas, cinturón de herramientas y un control remoto grande. Curiosa y valiente. Se reconoce por su silueta amarilla.
- Tuerca: perro pequeño, color caramelo, con una mancha oscura en un ojo, una oreja doblada y un collar rojo con una tuerca de metal. Aparece en la sala, en los videos y en el final.
- Señor Rating: alto y muy delgado, traje brillante pasado de moda, peinado enorme y una sonrisa que nunca cambia. Da risa y un poco de miedo.
- Interferencia, el monstruo del canal 7: gigante, con dos brazos y dos piernas, hecho de antenas, cables y televisores rotos.
- Los enemigos menores los diseñas tú, al menos uno por canal.

# 3. EL JUEGO
Una partida completa dura entre 8 y 12 minutos.

LA SALA. Aquí empieza y termina todo. Es un taller acogedor, con lluvia en la ventana. Sirve para aprender a moverse sin peligro. Lía entra a cada canal por el televisor, y la sala cambia un poco cada vez que vuelve.

CANAL 3, DIBUJOS ANIMADOS. Todo parece hecho con recortes de papel.
- Habilidad: Lía es plana. Se pone de canto para pasar por rendijas y para que no la vean.
- Peligro: guardias de papel que vigilan con un cono de luz visible.
- Meta: encontrar tres piezas de antena y llegar a la salida.
- Se pierde una vida si la atrapan.

CANAL 7, ANIME. Una ciudad de noche, con lluvia, neones y mucha velocidad.
- Habilidad: Lía corre por los techos y da saltos enormes.
- Peligro: Interferencia la persigue y golpea los edificios. Una sombra en el piso avisa dónde caerá cada golpe.
- Meta: encender tres repetidoras y llegar a la torre más alta.
- Se pierde una vida al caer o recibir un golpe.

CANAL 9, CONCURSO. Todo es de plastilina, con huellas de dedos y colores vivos.
- Habilidad: Lía pesa. Empuja bloques, hunde botones y rompe paredes blandas.
- Peligro: un reloj que corre y trampas que aplastan.
- Meta: superar tres pruebas distintas frente a un público de plastilina.
- Se pierde una vida si la aplastan o se acaba el tiempo.

FINAL, EL ESTUDIO. Lía cambia entre los tres estilos en vivo, con el control remoto. Cambia su cuerpo y también todo el escenario.
- Fase 1: usa cada habilidad por separado.
- Fase 2: combina dos habilidades seguidas.
- Fase 3: el Señor Rating cambia el canal por su cuenta y hay que reaccionar rápido.
- Al vencerlo, Lía abre la jaula y Tuerca corre hacia ella.

LAS TRANSICIONES. Antes de cada canal, el televisor muestra un video corto que continúa la historia. Al terminar, la cámara entra en la pantalla y empieza el juego, sin cortes bruscos. Los videos se pueden saltar.

# 4. CONTROLES Y REGLAS
En computadora se juega solo con teclado, sin mouse:
- Flechas o WASD: moverse. Shift: correr. Espacio: saltar.
- E: usar la habilidad del canal, abrir y recoger.
- 1, 2 y 3: cambiar de estilo en el final.
- P o Esc: pausa. M: silencio.
La cámara sigue sola a Lía y muestra lo que viene. En celular, controles táctiles que no tapen la acción.

- Tres vidas por canal y puntos de control. Al perderlas todas, se repite el canal, no el juego.
- Puntaje por tiempo, objetos encontrados y vidas. El récord se guarda.
- Cada habilidad se enseña jugando, con un mensaje de una línea, no con una pantalla de texto.
- Una persona que nunca lo jugó debe poder ganar cada canal en uno a tres intentos.
- Pantalla de inicio, pausa, pantalla de fin y selector de canales, todos abiertos desde el principio.
- Modo demostración: el juego se juega solo y gana cada canal, con las mismas reglas que una persona.

# 5. CÓMO TIENE QUE VERSE Y SENTIRSE
- Los tres estilos se distinguen en una sola captura, sin leer nada. Cambian los materiales, las sombras, la luz y la forma de moverse; no es solo un filtro.
- Papel: capas, bordes blancos, sombras de recorte y movimiento a pocos cuadros por segundo.
- Anime: luces de neón, contornos limpios, sombras de dos tonos y líneas de velocidad.
- Plastilina: superficie blanda, imperfecciones, luz de estudio y objetos que se aplastan.
- Cada acción tiene respuesta: animación, sonido y un efecto en pantalla.
- Cada escenario tiene primer plano, zona de juego y fondo, con al menos tres elementos en movimiento.
- Lía y el peligro siempre se distinguen del fondo.
- Los textos son breves, en español neutro, con tildes, y se leen en un celular.

# 6. HERRAMIENTAS Y PARA QUÉ SIRVE CADA UNA
- Higgsfield MCP, para lo que da vida al juego: Nano Banana 3 para imágenes, Muse Video 2 para videos, y sus modelos 3D, esqueletos, animaciones, música y efectos. Los personajes principales salen de aquí. Consulta el costo antes de generar.
- Blender, desde la terminal: para modelar escenarios y objetos importantes, corregir los personajes, ponerles esqueleto cuando haga falta, crear sus movimientos y sacar imágenes de revisión.
- Código: para la jugabilidad, los tres estilos, los efectos y lo simple o repetido, como pasto, lluvia o ventanas lejanas.
- La carpeta kit: Three.js para el juego, esbuild para empaquetarlo, glTF Transform y Sharp para reducir el peso, y Playwright para jugarlo y capturarlo, con el Chrome instalado. Lee primero kit/LEEME.md.
- FFmpeg para video y sonido.
Puedes gastar hasta 360 créditos y publicar el juego. Guarda unos 50 para repetir lo que salga mal.

# 7. ORDEN DE TRABAJO
1. PLAN. Escribe plan.md: un mapa simple de cada canal, cómo se gana y se pierde, los primeros 30 segundos, el estilo visual, la lista de assets con la herramienta de cada uno y el costo en créditos.
2. MAQUETA. Antes de gastar en 3D o video, programa el juego completo con figuras simples, de la sala al final. Ajusta aquí el movimiento, los saltos, la cámara y la dificultad. No sigas hasta que se pueda ganar.
3. PERSONAJES. Para cada uno:
   a. Haz dos diseños en imagen, de frente y de cuerpo entero, con brazos y piernas separados, boca cerrada, luz pareja y fondo liso. Elige el mejor.
   b. Saca de ese diseño la espalda y los dos lados, en la misma postura y al mismo tamaño. Los lados van en perfil exacto: se ve un solo ojo. Comprueba que ropa, manchas y accesorios estén del mismo lado en las cuatro.
   c. Crea el modelo 3D con las cuatro vistas. Con una sola imagen, la espalda sale plana.
   d. Límpialo en Blender y reduce su peso sin perder la cara ni las manos.
   e. Ponle esqueleto. El automático funciona con personas; a Tuerca pónselo en Blender, con cuatro patas, cola y orejas.
   f. Crea sus movimientos y revísalos antes de seguir.
4. ESCENARIOS. Haz una imagen de cómo debe verse cada lugar y constrúyelo hasta acercarte a ella. Pon el mayor detalle en lo que la cámara ve de cerca. Nada de espacios vacíos ni cubos sin textura.
5. VIDEOS Y SONIDO. Un video para el inicio, uno por canal y uno para el final, con los mismos personajes: usa sus imágenes como referencia. Música propia para la sala y para cada canal, y un efecto para cada acción. Haz también un tráiler de 30 segundos en 16:9 con sonido; antes, prueba 5 segundos.
6. JUEGO. Reemplaza la maqueta con todo lo anterior y pasa las revisiones.
7. PUBLICACIÓN. Publica una versión ligera con el creador de webs de Higgsfield. Debe conservar todos los canales y el final, mostrar el avance de la carga, abrir sin iniciar sesión y funcionar en celular. Dame el enlace.

# 8. REVISIONES OBLIGATORIAS
No des nada por bueno sin mirarlo. Guarda las imágenes en la carpeta revision y anota cada defecto y su arreglo en defectos.md. Si algo falla, corrígelo y vuelve a mirarlo antes de seguir.

Personajes, en Blender, por delante, por detrás, de los lados y de cerca:
- Cara, manos y pies bien formados; nada fusionado, flotando, repetido o con huecos.
- Tienen volumen real: de perfil, el cuerpo y la cabeza no se ven planos ni cortados por atrás. La espalda y los colores coinciden con el diseño.
- Lía se reconoce como la misma en los tres estilos.
- Si es un defecto menor, arréglalo en Blender; si es grave, corrige la imagen y genera otra vez.

Animaciones, en una hoja de cuadros seguidos, de frente y de lado:
- Lía necesita como mínimo: quieta, caminar, correr, saltar, caer, usar cada habilidad, empujar, recibir un golpe y celebrar.
- Tuerca: quieto, caminar, correr, ladrar y saltar de alegría. Interferencia: caminar, golpear y caer. El Señor Rating: hablar, burlarse, atacar y perder.
- Los pies no patinan ni atraviesan el piso, los brazos no atraviesan el cuerpo, y la piel y la ropa no se estiran en las articulaciones.
- El paso de un movimiento a otro es suave y la velocidad coincide con el avance.

Escenarios, con capturas dentro del juego junto a su imagen de referencia:
- Se parecen, se entiende por dónde ir y Lía destaca del fondo.
- Nada flota, parpadea ni se atraviesa. Ningún lugar se ve vacío.

Jugabilidad, jugando de verdad con el teclado:
- Los controles responden al instante y la cámara nunca queda detrás de una pared.
- Se puede ganar y perder en cada canal. No hay lugares donde Lía quede atrapada.
- Los errores se sienten justos: el peligro se ve antes de golpear.
- El cambio de estilo en vivo funciona 50 veces seguidas.
- El juego se completa de principio a fin sin usar el selector de canales.
- Sin errores en la consola y a 60 cuadros por segundo en esta computadora, a 1920 × 1080.

Videos y sonido:
- Los personajes son los mismos del juego, sin deformaciones ni textos ilegibles.
- Si hay voces, hablan en español neutro. Nada suena cortado ni demasiado fuerte.

REVISIÓN FINAL. Pide a un segundo agente que no haya trabajado en el juego que lo juegue y mire las capturas. Que ponga nota del 1 al 10 a personajes, animaciones, escenarios, jugabilidad, historia y sonido, con motivos. Corrige lo que tenga menos de 8 y repite, hasta tres vueltas. Si no puedes usar otro agente, haz tú la revisión desde cero, mirando solo las capturas.

# 9. ENTREGA
Carpetas: personajes, escenarios, videos, juego y revision. Conserva todas las versiones, también las descartadas.
Al final dime cómo abrir el juego, el enlace publicado, cuánto tardaste, cuántos créditos usaste, qué notas obtuvo y qué quedó sin resolver. No digas que algo funciona si no lo comprobaste.

Todo debe ser original: nada de marcas, logos ni personajes existentes, ni el estilo de ningún estudio. No uses memorias, archivos ni skills de otros proyectos.
