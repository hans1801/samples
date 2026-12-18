# 🎬 Skill pack de Higgsfield para Muse Video 2

Las 7 skills que usé en el video para que Claude haga un comercial completo con **Muse Video 2**: investiga el mercado, planea el video, genera las escenas, pone la voz, edita y revisa la calidad. Las skills son de **Higgsfield** y se pueden compartir libremente.

> 📺 **Video en YouTube:** (pronto)

---

## 📋 Qué hace cada skill

| Skill | Qué hace |
|---|---|
| `market-research-skill` | Arma un informe de mercado con fuentes: competencia, publicaciones de tu nicho, anuncios que llevan meses activos y quejas de clientes. |
| `content-brief-skill` | Convierte esa investigación en un brief con evidencia, guiones orgánicos y prompts para anuncios. |
| `video-plan-skill` | Parte de videos de referencia, saca su patrón (gancho, duración de cada toma, ritmo) y planea el tuyo por bloques. Copia el patrón, nunca el material ni las palabras. |
| `scenes-skill` | Genera las escenas del plan con Higgsfield: cotiza el costo, prueba una escena primero y mantiene la continuidad con referencias compartidas. |
| `voice-and-avatar-skill` | Revisa la voz nativa o agrega voz en off medida, música opcional y un presentador aprobado. Si una línea no entra en su escena, la reescribe en vez de acelerar la voz. |
| `auto-edit-skill` | Corta el video sobre la voz, pone subtítulos de pocas palabras, zoom en las palabras clave y música baja. Exporta en 9:16 y 16:9. |
| `quality-gate-skill` | Revisa el video editado: calidad técnica, voz, subtítulos, continuidad y entrega, y avisa lo que falta antes de publicar. |

---

## ⚙️ Cómo instalarlas

Antes necesitas conectar Higgsfield a tu agente: [higgsfield.ai/mcp](https://higgsfield.ai/mcp).

**En Claude Code:** copia las 7 carpetas a `~/.claude/skills/`. O descarga [`agent-skills-muse-video-2.zip`](agent-skills-muse-video-2.zip), pásaselo a Claude Code y pídele: *«instala estas skills en mis skills de Claude Code»*.

**En Claude (web o app):** sube cada `.zip` de la carpeta [`zips/`](zips/) en **Configuración → Skills** (una skill por archivo).

Después, cada prompt nombra la skill que usa. Por ejemplo: *«Usa video-plan-skill para planear un comercial de 30 segundos de una bebida energética.»*

---

## 📂 Archivos

| Archivo | Qué es |
|---|---|
| [`agent-skills-muse-video-2.zip`](agent-skills-muse-video-2.zip) | El pack completo, tal como lo comparte Higgsfield. |
| [`zips/`](zips/) | Cada skill en su propio `.zip`, lista para subir a Claude. |
| Las 7 carpetas | Las mismas skills sin comprimir, para leerlas o copiarlas a Claude Code. |
