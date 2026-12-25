// Comprueba que cada herramienta funcione en esta computadora. Deja los resultados en kit/prueba/
import { execFileSync as ej } from 'node:child_process'
import { mkdirSync, writeFileSync, statSync } from 'node:fs'
import { fileURLToPath } from 'node:url'
import esbuild from 'esbuild'
import sharp from 'sharp'
import { chromium } from 'playwright'
const K = fileURLToPath(new URL('.', import.meta.url)), P = K + 'prueba/'
mkdirSync(P, { recursive: true }); let mal = 0
const paso = async (n, f) => { try { console.log('OK   ' + n + ': ' + await f()) } catch (e) { mal++; console.log('MAL  ' + n + ': ' + String(e.stderr || e.message).trim().split('\n').slice(-3).join(' | ')) } }
const kb = f => Math.round(statSync(f).size / 1024) + ' KB'
writeFileSync(P + 'mono.py', `import bpy
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.mesh.primitive_monkey_add();m=bpy.context.object;m.modifiers.new('s','SUBSURF').levels=2
t=bpy.data.materials.new('a');t.use_nodes=True;t.node_tree.nodes['Principled BSDF'].inputs[0].default_value=(.9,.6,.05,1);m.data.materials.append(t)
bpy.ops.export_scene.gltf(filepath=r'${P}mono-crudo.glb',export_apply=True)
s=bpy.context.scene;s.render.engine='BLENDER_EEVEE';s.render.resolution_x=s.render.resolution_y=400
bpy.ops.object.light_add(type='SUN',rotation=(.7,.2,.4));bpy.context.object.data.energy=4
bpy.ops.object.camera_add(location=(0,-6,0),rotation=(1.5708,0,0));s.camera=bpy.context.object
s.render.filepath=r'${P}blender.png';bpy.ops.render.render(write_still=True)
`)
await paso('Blender (modelo e imagen)', () => { ej('blender', ['--background', '--factory-startup', '--python-exit-code', '1', '--python', P + 'mono.py'], { stdio: 'pipe' }); return kb(P + 'mono-crudo.glb') + ' el modelo, ' + kb(P + 'blender.png') + ' la imagen' })
await paso('glTF Transform', () => { ej(K + 'node_modules/.bin/gltf-transform', ['optimize', P + 'mono-crudo.glb', P + 'mono.glb', '--compress', 'meshopt'], { stdio: 'pipe' }); return kb(P + 'mono-crudo.glb') + ' a ' + kb(P + 'mono.glb') })
await paso('Sharp', async () => { await sharp({ create: { width: 512, height: 512, channels: 3, background: '#ffcc00' } }).webp().toFile(P + 'color.webp'); return kb(P + 'color.webp') })
await paso('FFmpeg', () => { ej('ffmpeg', ['-y', '-loglevel', 'error', '-f', 'lavfi', '-i', 'testsrc2=d=1:s=1280x720:r=30', '-f', 'lavfi', '-i', 'sine=d=1', '-pix_fmt', 'yuv420p', '-shortest', P + 'video.mp4'], { stdio: 'pipe' }); return kb(P + 'video.mp4') })
writeFileSync(P + 'escena.js', `import * as T from 'three';import{GLTFLoader}from'three/examples/jsm/loaders/GLTFLoader.js';import{MeshoptDecoder}from'three/examples/jsm/libs/meshopt_decoder.module.js';import m from'./mono.glb'
const r=new T.WebGLRenderer({antialias:true});r.setSize(innerWidth,innerHeight);document.body.append(r.domElement);const s=new T.Scene();s.background=new T.Color('#223');s.add(new T.HemisphereLight('#fff','#446',3));const c=new T.PerspectiveCamera(40,innerWidth/innerHeight,.1,99);c.position.z=6
const l=new GLTFLoader();l.setMeshoptDecoder(MeshoptDecoder);const g=(await l.parseAsync(m.buffer.slice(m.byteOffset,m.byteOffset+m.byteLength),'')).scene;const G=new T.Group();G.add(g);s.add(G);let n=0
r.setAnimationLoop(()=>{G.rotation.y=Math.sin(n/40)*.6;r.render(s,c);n++;window.n=n});const x=r.getContext(),d=x.getExtension('WEBGL_debug_renderer_info');window.gpu=d?x.getParameter(d.UNMASKED_RENDERER_WEBGL):'sin datos'`)
await paso('Three.js + esbuild', async () => { await esbuild.build({ entryPoints: [P + 'escena.js'], outfile: P + 'escena.min.js', bundle: true, minify: true, format: 'esm', nodePaths: [K + 'node_modules'], loader: { '.glb': 'binary' } }); return kb(P + 'escena.min.js') })
await paso('Chrome con Playwright', async () => {
  const nav = await chromium.launch({ channel: 'chrome', args: ['--use-angle=metal', '--enable-gpu', '--ignore-gpu-blocklist'] })
  try {
    const p = await nav.newPage({ viewport: { width: 1920, height: 1080 } }), er = []; p.on('pageerror', e => er.push(e.message))
    await p.setContent('<body style="margin:0"></body>'); await p.addScriptTag({ path: P + 'escena.min.js', type: 'module' })
    await p.waitForFunction(() => window.n > 5, null, { timeout: 15000 }).catch(() => { throw new Error('la escena no cargó ' + er.join(' ')) })
    const a = await p.evaluate(() => window.n); await p.waitForTimeout(2000); const b = await p.evaluate(() => window.n)
    await p.screenshot({ path: P + 'chrome.png' }); return Math.round((b - a) / 2) + ' cuadros por segundo a 1080p, ' + await p.evaluate(() => window.gpu)
  } finally { await nav.close() }
})
console.log(mal ? mal + ' herramienta(s) fallan' : 'Todo funciona'); process.exit(mal ? 1 : 0)
