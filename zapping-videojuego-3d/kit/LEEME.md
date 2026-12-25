# Kit de herramientas

Las librerías se instalan una sola vez con `cd kit && npm install`. Después, comprueba que todo funcione con `node probar.mjs`. Deja sus resultados en `kit/prueba/`.

| Herramienta | Para qué | Cómo se usa |
|---|---|---|
| Three.js | El juego 3D | `import * as THREE from 'three'` |
| esbuild | Unir el juego en un solo archivo | Con `nodePaths: ['<ruta>/kit/node_modules']` encuentra Three.js desde cualquier carpeta |
| glTF Transform | Reducir el peso de los modelos | `cd kit && npx gltf-transform optimize entrada.glb salida.glb --compress meshopt --texture-compress webp --texture-size 1024` |
| Sharp | Reducir y convertir imágenes | `import sharp from 'sharp'` |
| Playwright | Jugar, capturar y medir el juego | Con el Chrome instalado (ver abajo) |
| Blender | Modelar, animar y revisar | `blender --background --factory-startup --python archivo.py` |
| FFmpeg | Video y sonido | `ffmpeg` y `ffprobe` |

## Chrome con tarjeta gráfica
Playwright no tiene su propio navegador descargado. Usa el Chrome instalado:
```js
import { chromium } from 'playwright'
const nav = await chromium.launch({ channel: 'chrome', args: ['--use-angle=metal', '--enable-gpu', '--ignore-gpu-blocklist'] })
```

## Detalles que ahorran tiempo
- Los scripts de Node que importan estas librerías deben estar dentro de `kit/`.
- Un modelo comprimido con meshopt necesita `loader.setMeshoptDecoder(MeshoptDecoder)`, de `three/examples/jsm/libs/meshopt_decoder.module.js`.
- La compresión guarda escalas y posiciones en los nodos del modelo. Para moverlo o escalarlo, ponlo dentro de un `Group`.
- Antes de poner pesos automáticos en Blender, suelda los vértices duplicados. Después comprueba que ninguno quede sin peso.
- Un modelo que mira hacia −Y en Blender mira hacia +Z en Three.js.
