# Teapot — Audit and Roadmap

> **Reviewed** on 2026-10-11, branch `development/UA/TEA-20` at commit `7c257a6` plus the staged TEA-20 changes.
>
> **Progress:** M0 Stabilise is in progress. [Fix first](#fix-first) steps 1 to 5 are done; step 6 is next.

**Legend** · Severity: 🔴 High · 🟠 Medium · 🟡 Low · Status: ✅ Done · ◐ Partly done · 🧪 Verified by running

## Contents

1. [Summary](#1-summary)
   - [Fix first](#fix-first)
   - [Notion tracking](#notion-tracking)
   - [What is already in good shape](#what-is-already-in-good-shape)
2. [How to read this](#2-how-to-read-this)
3. [Audit, feature by feature](#3-audit-feature-by-feature)
   - [3.1 Rendering pipeline and GL resources](#31-rendering-pipeline-and-gl-resources) · `REN`
   - [3.2 Shaders](#32-shaders) · `SHD`
   - [3.3 Lights](#33-lights) · `LGT`
   - [3.4 Shadows](#34-shadows) · `SHW`
   - [3.5 Camera and input](#35-camera-and-input) · `CAM`
   - [3.6 Models, meshes and assets](#36-models-meshes-and-assets) · `MDL`
   - [3.7 Shape generator](#37-shape-generator) · `SHP`
   - [3.8 Scene and serialization](#38-scene-and-serialization) · `SCN`
   - [3.9 Editor, events and application core](#39-editor-events-and-application-core) · `EDT` `EVT` `APP`
   - [3.10 Build and repository](#310-build-and-repository) · `BLD`
4. [Engine character](#4-engine-character)
5. [Feature To-Do](#5-feature-to-do)
   - [A. Foundations](#a-foundations)
   - [B. Editor workflow](#b-editor-workflow)
   - [C. Rendering](#c-rendering)
   - [D. Signature features](#d-signature-features)
6. [Suggested order](#6-suggested-order)
7. [Decisions](#7-decisions)

---

## 1. Summary

Teapot is a C++20 / OpenGL engine of about 4,300 lines: a static library (`Teapot`) and a sample application (`TeapotApp`). It has:

| Area | What exists |
|---|---|
| Editor | An ImGui docking editor shell with an ImGuizmo transform gizmo |
| Models | Assimp model import |
| Shapes | A generator for cubes, spheres, cylinders and planes |
| Lighting | Phong lighting with directional, point and spot lights |
| Shadows | Shadow maps with a debug view |
| Scenes | XML scene save/load |

The audit found **58 issues**:

| Severity | Issues |
|---|---|
| 🔴 High | 13 |
| 🟠 Medium | 38 |
| 🟡 Low | 7 |
| **Total** | **58** |

Issues by tag:

| Tag | Issues |
|---|---|
| `bug` | 25 |
| `design` | 21 |
| `correctness` | 12 |
| `ux` | 8 |
| `performance` | 5 |
| `robustness` | 5 |
| `build` | 4 |
| `complexity` | 4 |
| `coupling` | 3 |
| `portability` | 3 |
| `dead-code` | 2 |
| `maintainability` | 2 |
| `memory-safety` | 2 |
| `resource-leak` | 2 |

An issue can carry several tags, so the tag counts add up to more than 58.

### Fix first

These are small, and each one either produces wrong output today or is undefined behaviour one step away from normal use.

| Order | Issue | Why first | Implementation status | Notion |
|---|---|---|---|---|
| 1 | [SHW-03](#shw-03), [LGT-01](#lgt-01) | The default scene's spot light casts no shadow, and the directional light is not directional. | ✅ Done 2026-10-16 | [TEA-20] |
| 2 | [SHW-01](#shw-01) | Adding a second light of the same type reads freed memory. | ✅ Done 2026-10-16 | [TEA-20] |
| 3 | [REN-01](#ren-01) | Copies of GL objects delete the object their original still uses. | ✅ Done 2026-10-17 | [TEA-20] |
| 4 | [SHW-02](#shw-02) | Shadows break once enough textures are loaded. | ✅ Done 2026-12-07 · also fixes SHW-04 | [TEA-20] |
| 5 | [MDL-01](#mdl-01) | Imported meshes without a texture render black. | ✅ Done 2026-12-08 | [TEA-20] |
| 6 | [SHP-01](#shp-01) | Saving and reloading changes the size of spheres and cylinders. | Next | [TEA-21] |
| 7 | [CAM-01](#cam-01), [CAM-02](#cam-02) | The camera reacts to UI input, and its speed depends on frame rate. | Open | [TEA-24] for CAM-01 · CAM-02 in draft |
| 8 | [APP-01](#app-01) | Start-up failures are swallowed and end in a crash without a message. | Open | [TEA-22] |
| 9 | [BLD-01](#bld-01) | Assimp headers and library come from different versions. | Open | [TEA-23] for Linux · Windows in draft |

### Notion tracking

The [Tasks board] holds the work selected for tracking. Use Notion's automatic `TEA-…` ID in branches, commits and PRs. Keep audit IDs and feature IDs in the card description so one card can reference several related items. Notion tags describe the type of work, and priority is set for the scope of each card.

A card covers the scope described here. Related work outside that scope and roadmap items with no card link remain in the draft. The implementation status in this document and the workflow status in Notion are tracked independently.

| Notion card | Scope tracked in Notion | Related work still in draft |
|---|---|---|
| [TEA-20] · Add observer events and stabilize rendering | Observer foundation ([EVT-01](#evt-01), [F-02](#f-02)), light and shadow fixes ([LGT-01](#lgt-01), [SHW-01](#shw-01)–[SHW-04](#shw-04), part of [F-24](#f-24)), GL ownership ([REN-01](#ren-01), part of [F-04](#f-04)), imported mesh materials ([MDL-01](#mdl-01), part of [F-08](#f-08)), and Scene viewport resizing (part of [REN-04](#ren-04)). Linux Debug editor verification is complete. | Asset manager in [F-04](#f-04), anti-aliasing in [F-23](#f-23), and remaining work in [F-24](#f-24). |
| [TEA-21] · Preserve primitive sizes when saving and loading scenes | Sphere and cylinder size round trips and fallback for older XML ([SHP-01](#shp-01), shared by [F-09](#f-09) and [F-35](#f-35)). | Remaining scene format and primitive changes in [F-09](#f-09) and [F-35](#f-35). |
| [TEA-22] · Stop cleanly when engine startup fails | Startup failure handling ([APP-01](#app-01)), context checks from [F-00](#f-00), and the startup diagnostic from [F-03](#f-03). | OpenGL version changes in [F-00](#f-00) and the general logger, assertions and GL debug callback in [F-03](#f-03). |
| [TEA-23] · Use matching Assimp headers and library on Linux | Linux Assimp dependency pairing from [BLD-01](#bld-01) and [F-11](#f-11). | Windows Assimp packaging and other [F-11](#f-11) cleanup. |
| [TEA-24] · Route camera input through the Scene viewport | [CAM-01](#cam-01) and the viewport input routing in [EVT-01](#evt-01), [F-02](#f-02) and [F-12](#f-12). The dispatch decision in [EVT-02](#evt-02) is relevant to this work. | Frame-rate independence ([CAM-02](#cam-02), [F-01](#f-01)) and the rest of the input and camera roadmap. |
| [TEA-4] · Add custom materials for each object in the scene | Per-object material properties from [F-08](#f-08) and editable tint ([MDL-07](#mdl-07)). | Other rendering work in [F-08](#f-08), including light-panel controls ([LGT-04](#lgt-04)). |

[Tasks board]: https://app.notion.com/p/1f4448130cbb40b994ada23fb8a450a6
[TEA-4]: https://app.notion.com/p/270116aa5d01414985fe1891d89a91f0
[TEA-20]: https://app.notion.com/p/33155d74876e80f79883d57a1703468f
[TEA-21]: https://app.notion.com/p/44255d74876e81cca756c3514b937962
[TEA-22]: https://app.notion.com/p/44255d74876e8186abe5c2688a734f8f
[TEA-23]: https://app.notion.com/p/44255d74876e81319d9ef7b7b29d7f27
[TEA-24]: https://app.notion.com/p/44255d74876e81fea7ddf9f62dddcbac

### What is already in good shape

- The code is nearly warning-clean: all 25 engine `.cpp` files pass `g++ -Wall -Wextra` with 9 warnings in total.
- Files are grouped by feature, and classes are small enough to read in one sitting.
- Mesh set-up binds and unbinds the vertex array, vertex buffer and index buffer in the correct order.
- The rotation order used to build an object's matrix matches the one used to decompose it, so ordinary gizmo edits round-trip exactly.
- Shadows already use 3×3 percentage-closer filtering, and there is a shadow-map debug window: the seed of the engine's character (section 4).

---

## 2. How to read this

**IDs.** Issues are `AREA-NN`. Features are `F-NN`. The [Notion tracking table](#notion-tracking) maps selected work to `TEA-…` cards.

| Prefix | Area |
|---|---|
| `REN` | rendering |
| `SHD` | shaders |
| `LGT` | lights |
| `SHW` | shadows |
| `CAM` | camera and input |
| `MDL` | models and assets |
| `SHP` | shape generator |
| `SCN` | scene and serialization |
| `EDT` | editor |
| `EVT` | events |
| `APP` | application core |
| `BLD` | build and repository |

**Severity.**

| Severity | Meaning |
|---|---|
| 🔴 **High** | Wrong output or undefined behaviour reachable through normal use, or an architectural blocker. |
| 🟠 **Medium** | A latent or limited defect, or a design problem that blocks planned work. |
| 🟡 **Low** | Cleanup. |

**Issue tags.** `bug` `correctness` `memory-safety` `resource-leak` `performance` `design` `coupling` `complexity` `robustness` `ux` `portability` `build` `dead-code` `maintainability`

`complexity` marks places where the current code is more elaborate than the problem needs.

**Feature labels.** `rendering` `editor-ux` `architecture` `code-quality` `assets` `performance` `tooling` `docs` `identity`

**Each issue has four parts.**

| Part | What it tells you |
|---|---|
| **What is wrong** | The problem, with links to the code. |
| 💡 **Concept** | The idea behind the problem, which is the part worth learning. |
| **Simplest fix** | The plainest change that solves it. |
| **Resolved by** | The roadmap item that closes it. |

**Status.** A fixed issue shows ✅ Done in its table and ends with a **Status** note with the date and the step that fixed it. Its code links then point at the code that replaced the faulty lines.

**How findings were checked.** Every finding originally came from reading the code. The full editor was not run for the audit. Issues marked 🧪 **Verified by running** were additionally confirmed with a small stand-alone program or a compiler check outside the repository:

- the shadow camera NaN (SHW-03), by running the same `glm::lookAt` call;
- copyable GL wrappers and the 100-byte vertex (REN-01, REN-06), with `static_assert`;
- the zero-height aspect ratio (REN-04);
- the transform round trip (MDL-05), by running the same compose and decompose code;
- the warning count (BLD-03), with `g++ 15.2 -fsyntax-only -Wall -Wextra`;
- the Assimp mismatch (BLD-01), by comparing the vendored headers with the installed 6.0.4 headers.

M0 step 4 was checked on 2026-12-07 with a Debug build and a stand-alone harness using the production light/shadow code and shaders in a surfaceless EGL OpenGL 4.5 context. The harness supplied a camera fixture in place of the window-dependent scene setup. It checked texture ids above `GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS`, both light creation orders, two independent light collections, two lights of the same type, sampler and matrix uniforms, actual texture bindings, capacity guards and the shadow toggle, with no GL errors. This verifies bindings and shader compilation/linking; visual output in the full editor has not been checked.

M0 step 5 was checked on 2026-12-08 with a Debug build and a stand-alone surfaceless EGL OpenGL 4.5 harness using the production importer, mesh renderer and shaders. A generated OBJ/MTL fixture contained colored, textured, missing-texture and black materials. Pixel readback checked per-mesh color and texture multiplication under directional, point and spot lighting in alternating draw orders. Additional checks covered procedural vertex colors, dynamically added diffuse textures, texture move state, debug drawing and depth-only drawing without changes to texture bindings. No GL errors occurred.

[TEA-20] was verified on 2026-12-26 in a Linux Debug build on a virtual X11 display. The sample editor handled native window resizing and a window-manager close event. A fixture using the editor frame loop checked Scene resize, collapse and restore, camera aspect ratio, framebuffer colour and depth, the gizmo Scale control, directional and spot shadow maps, and pixels from textured, untextured and missing-texture materials.

---

## 3. Audit, feature by feature

Each area starts with an overview table. Click an ID to jump to the issue.

### 3.1 Rendering pipeline and GL resources

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [REN-01](#ren-01) | GL objects can be copied, and each copy deletes the same GPU object | 🔴 High | [F-04](#f-04) | ✅ Done |
| [REN-02](#ren-02) | There is no renderer; a frame is assembled in four places | 🔴 High | [F-05](#f-05) | Open |
| [REN-03](#ren-03) | Face culling and blending are never enabled | 🟠 Medium | [F-28](#f-28) | Open |
| [REN-04](#ren-04) | Scene framebuffer: resize glitch, zero-size viewport, no anti-aliasing | 🟠 Medium | [TEA-20], [F-23](#f-23) | ◐ Partly done |
| [REN-05](#ren-05) | No linear workflow (gamma) | 🟠 Medium | [F-22](#f-22) | Open |
| [REN-06](#ren-06) | The vertex format carries more than twice the data that is used | 🟠 Medium | [F-30](#f-30) | Open |
| [REN-07](#ren-07) | OpenGL errors are invisible | 🟠 Medium | [F-03](#f-03) | Open |
| [REN-08](#ren-08) | Texture upload has three defects | 🟠 Medium | [F-04](#f-04) | Open |

<a id="ren-01"></a>
## REN-01 — GL objects can be copied, and each copy deletes the same GPU object

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `resource-leak` `design` | [F-04](#f-04) | ✅ Done 2026-10-17 · M0 step 3 |

🧪 **Verified by running**

**What is wrong**

- `Shader`, `Texture`, `VertexBuffer`, `IndexBuffer`, `VertexArray` and `FrameBuffer` each call `glDelete*` in their destructor, yet all of them can be copied.
- A copy holds the same GL id, so whichever copy is destroyed first deletes the object the other still uses.
- `ShadowMapping` has the opposite problem: its destructor is `= default`, so its framebuffer and depth texture are never freed.

Where it bites:

- [`Shadow.h:30`](../Teapot/src/Shadow/Shadow.h#L30) stores two `Shader` copies in every shadow. Destroying a shadow deletes the main and depth programs that everything else draws with. This is harmless today only because shadows are destroyed at exit; it blocks "remove a light".
- [`Model.cpp:183`](../Teapot/src/Models/Model/Model.cpp#L183) calls `textures.emplace_back(...)`. When the vector grows, its elements are copied and the originals destroyed, so the first texture of any material with two diffuse maps is deleted while still referenced.
- [`Model.cpp:39`](../Teapot/src/Models/Model/Model.cpp#L39) (`LoadTextureToModel`) creates a local texture, copies it into every mesh, then the local is destroyed. Every mesh is left with a deleted texture. The function is not called anywhere yet.

> 💡 **Concept.** Ownership and object lifetime. A GL id behaves like a raw pointer: exactly one object must be responsible for deleting it. This is C++'s "rule of three": a class that needs a destructor almost always needs its copy operations written or removed.

**Simplest fix.** Delete the copy constructor and copy assignment in each wrapper (`Shader(const Shader&) = delete;`). The compiler then points at every accidental copy. Keep one owner per object and pass references or pointers everywhere else. Give `ShadowMapping` a destructor that deletes what it created.

✅ **Status.** Done on 2026-10-17, M0 step 3. The six wrappers and `ShadowMapping` cannot be copied. `Texture` can be moved instead, because it lives in a `std::vector`. `Shadow` refers to the shaders that `ModelHandler` owns, `ShadowMapping` frees its framebuffer and depth texture, and `LoadTextureToModel` gives each mesh its own texture. A run that counted every `glDelete*` call found no id deleted twice and every shadow map freed. The asset manager part of F-04 is still open.

<a id="ren-02"></a>
## REN-02 — There is no renderer; a frame is assembled in four places

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `design` `coupling` | [F-05](#f-05) | Open |

**What is wrong**

The order of a frame is implicit in the loop at [`Application.cpp:41`](../Teapot/src/Teapot/Application.cpp#L41). The frame is spread over four places:

| Part of the frame | Where it lives |
|---|---|
| Shadow pass | `ModelHandler::RunAwake` |
| Light uniforms | `Light::RunShader` |
| Clearing and viewport | `ApplicationWindow::UpdateViewport` |
| Drawing | `ModelHandler::DrawModels` |

The class named `Renderer` ([`Renderer.h:13`](../Teapot/src/Renderer/Renderer.h#L13)) is one mesh: a vertex array, its buffers and its textures.

Every rendering feature in the roadmap (debug views, post-processing, transparency, more shadow types) needs one place where the passes of a frame are written down. Today, adding a pass means touching all four places.

> 💡 **Concept.** A frame is a list of passes. Each pass binds a target, sets GL state, and draws a set of objects with a shader.

**Simplest fix.** Rename `Renderer` to `Mesh`. Add one `SceneRenderer` class whose `Render()` calls `ShadowPass()`, `MainPass()` and `DebugPass()` as plain functions, in order.

<a id="ren-03"></a>
## REN-03 — Face culling and blending are never enabled

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `correctness` `performance` | [F-28](#f-28) | Open |

**What is wrong**

- The only `glEnable` in the engine is the depth test at [`ApplicationWindow.cpp:101`](../Teapot/src/Scene/ApplicationWindow.cpp#L101).
- The shadow pass calls `glCullFace` at [`ShadowMapping.cpp:36`](../Teapot/src/Shadow/ShadowMapping.cpp#L36) and [`:53`](../Teapot/src/Shadow/ShadowMapping.cpp#L53), which does nothing while culling is disabled.
- As a result back faces are shaded everywhere, the front-face culling trick meant to reduce shadow artefacts is inactive, and textures with alpha draw as opaque.

> 💡 **Concept.** OpenGL is a state machine. `glCullFace` chooses *which* faces to cull; `glEnable(GL_CULL_FACE)` turns culling on. The winding order of a triangle's vertices decides which side is the front.

**Simplest fix.** Enable culling once at start-up, then fix the windings that this reveals (SHP-03). Add blending only together with a transparency pass, because blending needs objects drawn back to front.

<a id="ren-04"></a>
## REN-04 — Scene framebuffer: resize glitch, zero-size viewport, no anti-aliasing

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` `robustness` | [TEA-20], [F-23](#f-23) | ◐ Partly done |

🧪 **Verified by running** (resize, collapse and restore in the Linux editor)

**Fixed in [TEA-20].**

- The Scene panel keeps its last valid viewport size while collapsed or too small. The resize event reaches the camera only when both dimensions are positive. See [`ApplicationWindow.cpp:104`](../Teapot/src/Scene/ApplicationWindow.cpp#L104).
- `UpdateViewport` resizes the colour and depth attachments before setting the viewport and clearing them. See [`ApplicationWindow.cpp:143`](../Teapot/src/Scene/ApplicationWindow.cpp#L143).

**Still open**

- The colour buffer is 8-bit `GL_RGB` without multisampling ([`FrameBuffer.cpp:14`](../Teapot/src/Renderer/FrameBuffer.cpp#L14)), so edges are jagged.
- `RescaleFrameBuffer` relies on the caller to bind the framebuffer.

> 💡 **Concept.** Framebuffer attachments are textures with a fixed size. Resizing means allocating them again, after which their contents are undefined.

**Next step.** Add multisampling in [F-23](#f-23) and review how the resize path binds the framebuffer.

<a id="ren-05"></a>
## REN-05 — No linear workflow (gamma)

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `correctness` | [F-22](#f-22) | Open |

**What is wrong**

- Colour textures are uploaded in the same format as the file ([`Texture.cpp:34`](../Teapot/src/Renderer/Texture.cpp#L34)), lighting is computed on those values, and the result is written straight out ([`MaterialShader.shader:146`](../Teapot/shaders/MaterialShader.shader#L146)).
- Image files store sRGB-encoded colour, so the lighting maths runs on non-linear numbers: mid-tones come out too dark, highlights clip early and light falloff looks wrong.

> 💡 **Concept.** Gamma. Light adds up linearly; image files and monitors are not linear. Decode on input, compute in linear space, encode on output.

**Simplest fix.** Load colour textures as `GL_SRGB8` or `GL_SRGB8_ALPHA8`, and end the fragment shader with `pow(color, vec3(1.0 / 2.2))`. Normal and roughness maps stay linear.

<a id="ren-06"></a>
## REN-06 — The vertex format carries more than twice the data that is used

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `performance` | [F-30](#f-30) | Open |

🧪 **Verified by running** (size only)

**What is wrong**

- `Vertex` ([`VertexBuffer.h:11`](../Teapot/src/Renderer/VertexBuffer.h#L11)) is 100 bytes. Only position, colour, normal and texture coordinate are bound as attributes ([`Renderer.cpp:20`](../Teapot/src/Renderer/Renderer.cpp#L20)), which is 44 bytes.
- Tangent, bitangent, four bone ids and four bone weights are uploaded and never read.
- Colour is the same value on every vertex of an object.
- Each mesh also keeps its CPU vertex and index arrays for its whole life ([`Renderer.h:28`](../Teapot/src/Renderer/Renderer.h#L28)), although only the index count is needed after upload.

> 💡 **Concept.** Per-object constants belong in uniforms; only data that differs per vertex belongs in attributes.

**Simplest fix.** Move colour to a uniform, remove the bone fields until animation exists, and keep only `indexCount` after upload. Add tangent as a real attribute when normal mapping arrives (F-25).

<a id="ren-07"></a>
## REN-07 — OpenGL errors are invisible

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `robustness` | [F-03](#f-03) | Open |

**What is wrong**

There is no `glDebugMessageCallback` and no `glGetError` anywhere. Mistakes such as REN-08 or an incomplete framebuffer fail silently.

> 💡 **Concept.** OpenGL does not throw and does not return errors. You must ask, or register a callback.

**Simplest fix.** With the 4.6 baseline, create a debug context in Debug builds and register one callback that prints the message. It is about 20 lines, and it will immediately report several issues in this list.

<a id="ren-08"></a>
## REN-08 — Texture upload has three defects

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` | [F-04](#f-04) | Open |

**What is wrong**

In [`Texture.cpp:22`](../Teapot/src/Renderer/Texture.cpp#L22):

1. There is no `glPixelStorei(GL_UNPACK_ALIGNMENT, 1)`. OpenGL assumes each pixel row starts on a 4-byte boundary. An RGB or single-channel image whose row length in bytes is not a multiple of 4 is read skewed, and the read runs past the end of the buffer.
2. A two-channel image (grey plus alpha) leaves `format` at 0, which is a GL error and an empty texture.
3. A failed load prints a message but leaves a texture object with no storage, which is then bound as if valid. It samples as black. ✅ Fixed in M0 step 5: failed image decoding leaves id 0, and the mesh uses its base color when no diffuse map loaded successfully. The other upload defects remain open.

Also, `stbi_set_flip_vertically_on_load(true)` is a global switch that is set again on every load.

> 💡 **Concept.** How pixel data is laid out in memory: channels, row length and alignment.

**Simplest fix.** Set unpack alignment to 1 before `glTexImage2D`. Ask stb for a fixed channel count (`stbi_load(..., 4)`) so there is one code path. On failure, substitute a 1×1 magenta texture so the problem is visible on screen.

### 3.2 Shaders

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [SHD-01](#shd-01) | The shader parser writes out of bounds, and a missing file is silent | 🟠 Medium | [F-34](#f-34) | Open |
| [SHD-02](#shd-02) | A shader that fails to compile is used anyway | 🟠 Medium | [F-34](#f-34) | Open |
| [SHD-03](#shd-03) | Shader and asset paths depend on the working directory | 🟠 Medium | [F-04](#f-04) | Open |
| [SHD-04](#shd-04) | Work repeated per vertex and per frame that can be done once | 🟠 Medium | [F-30](#f-30), [F-24b](#f-24b) | Open |
| [SHD-05](#shd-05) | Light and shadow limits exist only in GLSL | 🟠 Medium | [F-24b](#f-24b), [F-24](#f-24) | Open |

<a id="shd-01"></a>
## SHD-01 — The shader parser writes out of bounds, and a missing file is silent

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` `memory-safety` | [F-34](#f-34) | Open |

**What is wrong**

- `ParseShader` starts with `type = NONE`, which is −1, and then runs `ss[static_cast<int>(type)] << line` ([`Shader.cpp:46`](../Teapot/src/Shader/Shader.cpp#L46)). Any line before the first `#shader` directive, even a comment or a blank line, writes to element −1 of a two-element array. It has not happened yet because all four shader files start with `#shader vertex` on line 1.
- If the file cannot be opened ([`Shader.cpp:30`](../Teapot/src/Shader/Shader.cpp#L30)) nothing is printed; the result is two empty sources and a confusing compile error.

> 💡 **Concept.** Array bounds. A sentinel value such as "none" must never be used as an index.

**Simplest fix.** Check `stream.is_open()` and log the path. Skip lines while `type == NONE`.

<a id="shd-02"></a>
## SHD-02 — A shader that fails to compile is used anyway

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `robustness` | [F-34](#f-34) | Open |

**What is wrong**

- `CompileShader` returns 0 on failure ([`Shader.cpp:129`](../Teapot/src/Shader/Shader.cpp#L129)); `CreateShader` attaches 0, links anyway, and the program is used for drawing.
- A successful compile also prints three status lines per shader.
- The log buffer uses `alloca` ([`Shader.cpp:120`](../Teapot/src/Shader/Shader.cpp#L120)), which is not standard C++.

> 💡 **Concept.** Error handling at a resource boundary: decide what the engine does when an asset is broken.

**Simplest fix.** On failure keep the compiler log, mark the shader invalid, and fall back to a built-in solid-magenta shader. This is also the first half of hot reload: a bad edit must not crash the editor. Use `std::string` for the log.

<a id="shd-03"></a>
## SHD-03 — Shader and asset paths depend on the working directory

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `portability` `design` | [F-04](#f-04) | Open |

**What is wrong**

- The shader directory is the constant `"Teapot/shaders/"` ([`ModelHandlerInterface.h:11`](../Teapot/src/Models/ModelHandlerInterface.h#L11)). The scene file and the model paths inside it are relative too. All of them resolve against wherever the process was started.
- [`LinuxRunProject.sh:18`](../LinuxRunProject.sh#L18) runs the binary without changing to the repository root, so starting the script from another directory fails.
- A project that uses Teapot as a library, as the README offers, has no `Teapot/shaders/` at all.

> 💡 **Concept.** A relative path is resolved against the *current working directory*, not against the executable or the source file.

**Simplest fix.** One asset-root string, set at start-up from an argument, an environment variable or the executable's directory, and one function `ResolvePath(relative)`. Engine shaders live under an engine root, user assets under an application root.

<a id="shd-04"></a>
## SHD-04 — Work repeated per vertex and per frame that can be done once

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `performance` | [F-30](#f-30), [F-24b](#f-24b) | Open |

**What is wrong**

- The vertex shader computes `transpose(inverse(model))` for every vertex ([`MaterialShader.shader:28`](../Teapot/shaders/MaterialShader.shader#L28)): a 4×4 inverse per vertex.
- `Light::RunShader` builds about 25 uniform-name strings with `std::format` every frame ([`Light.cpp:21`](../Teapot/src/Light/Light.cpp#L21)). Each is a heap allocation followed by a hash-map lookup ([`Shader.cpp:93`](../Teapot/src/Shader/Shader.cpp#L93)), and the lookup function searches the map twice.
- Each light function originally sampled the same texture three times. ✅ Since M0 step 5, [`MaterialShader.shader`](../Teapot/shaders/MaterialShader.shader) computes albedo once in `main` and passes it to the light functions. The other costs remain open.

> 💡 **Concept.** Work can run per frame, per object, per vertex or per pixel. Move each calculation to the cheapest level that still gives the right answer.

**Simplest fix.** Compute the normal matrix once per object on the CPU and pass it as a `mat3` uniform. Sample the texture once in `main`. Until lights move into a buffer (F-24b), look up each light's uniform locations once when the light is created.

<a id="shd-05"></a>
## SHD-05 — Light and shadow limits exist only in GLSL

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` `correctness` | [F-24b](#f-24b), [F-24](#f-24) | Open |

**What is wrong**

The shader allows:

| Limit | Where |
|---|---|
| 4 lights per type | [`MaterialShader.shader:87`](../Teapot/shaders/MaterialShader.shader#L87) |
| 2 light matrices | [`:21`](../Teapot/shaders/MaterialShader.shader#L21) |
| two named samplers `map0` and `map1` | [`:41`](../Teapot/shaders/MaterialShader.shader#L41), chosen by a `switch` ([`:181`](../Teapot/shaders/MaterialShader.shader#L181)) |

At audit time the C++ side accepted any number. A fifth light or a third shadow logged "No active uniform variable" once and then had no effect. Since M0 step 4, a third shadow light throws `std::length_error` before changing the light lists. The four-lights-per-type limit is still unchecked for point lights, so this issue remains open.

> 💡 **Concept.** The CPU and the shader share a data layout. Both sides must agree on it.

**Simplest fix.** For now, define the same limits as constants in C++ and refuse, with a log line, to create more. The real fix is a storage buffer for lights and a depth texture array for shadow maps.

### 3.3 Lights

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [LGT-01](#lgt-01) | The directional light behaves as a point light | 🔴 High | [F-24](#f-24) | ✅ Done |
| [LGT-02](#lgt-02) | `Light` does four jobs | 🟠 Medium | [F-15](#f-15) | Open |
| [LGT-03](#lgt-03) | Lights are not scene objects | 🟠 Medium | [F-15](#f-15), [F-09](#f-09) | Open |
| [LGT-04](#lgt-04) | Light panels cannot set colour, and some controls do nothing | 🟡 Low | [F-15](#f-15), [F-08](#f-08) | Open |
| [LGT-05](#lgt-05) | The shadow debug window crashes without shadow lights | 🟡 Low | [F-33](#f-33) | Open |

<a id="lgt-01"></a>
## LGT-01 — The directional light behaves as a point light

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `correctness` | [F-24](#f-24) | ✅ Done 2026-10-16 · M0 step 1 |

**What is wrong**

- `CalcDirLight` uses `normalize(light.position - fs_in.FragPos)` ([`MaterialShader.shader:153`](../Teapot/shaders/MaterialShader.shader#L153)); the line that uses `light.direction` is commented out just above it.
- The "directional" light therefore radiates from a point. Its `direction` field and the "Light Direction" slider change nothing, and shading varies across a flat wall where a sun-like light would be uniform.

> 💡 **Concept.** Light types. A directional light has a direction and no position (parallel rays). A point light has a position and no direction. A spot light has both.

**Simplest fix.** Use `normalize(-light.direction)` in the shader and build the shadow camera from the direction (SHW-03). Remove `position` from `DirectionalLight` once the shadow no longer needs it.

✅ **Status.** Done on 2026-10-16, M0 step 1. The shader uses `-light.direction`, and `DirectionalLight` no longer has a position.

<a id="lgt-02"></a>
## LGT-02 — `Light` does four jobs

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` `coupling` | [F-15](#f-15) | Open |

**What is wrong**

- The class stores light data, uploads uniforms, owns shadow maps and draws its own ImGui windows ([`Light.cpp:105`](../Teapot/src/Light/Light.cpp#L105)).
- It is a public data member of `ModelHandler` ([`ModelHandler.h:15`](../Teapot/src/Models/Model/ModelHandler.h#L15)) and is constructed with references to shader members declared *after* it ([`ModelHandler.h:20`](../Teapot/src/Models/Model/ModelHandler.h#L20)); that works only because its constructor does not touch them.
- It reads the camera from a singleton.

> 💡 **Concept.** Separation of concerns. Data, rendering and user interface change for different reasons, so they should not share a class.

**Simplest fix.** Lights become plain structs in the scene. The renderer reads and uploads them. An editor panel edits them.

<a id="lgt-03"></a>
## LGT-03 — Lights are not scene objects

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` `ux` | [F-15](#f-15), [F-09](#f-09) | Open |

**What is wrong**

- A light is copied in when created and cannot be reached or removed afterwards.
- It cannot be selected or moved with the gizmo.
- It is not written to the scene file, so "Save Scene" loses the lighting set-up.

> 💡 **Concept.** The scene should be the single description of everything that affects the picture.

**Simplest fix.** Store lights in the same list as other scene objects, so they inherit selection, the gizmo and saving.

<a id="lgt-04"></a>
## LGT-04 — Light panels cannot set colour, and some controls do nothing

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟡 Low | `ux` `correctness` | [F-15](#f-15), [F-08](#f-08) | Open |

**What is wrong**

- The ambient, diffuse and specular sliders edit only the red channel and copy it to green and blue ([`Light.cpp:112`](../Teapot/src/Light/Light.cpp#L112)), so lights are always grey.
- The spot light's ambient is exposed, but its use is commented out in the shader ([`MaterialShader.shader:252`](../Teapot/shaders/MaterialShader.shader#L252)); the sandbox still sets it ([`SandboxApp.cpp:14`](../TeapotApp/src/SandboxApp.cpp#L14)).
- Shininess is fixed at 32 for every object ([`Light.cpp:19`](../Teapot/src/Light/Light.cpp#L19)).
- There is no control for the spot cone angles.

**Simplest fix.** Use `ImGui::ColorEdit3`. Use one ambient term for the scene instead of one per light. Move shininess into the material.

<a id="lgt-05"></a>
## LGT-05 — The shadow debug window crashes without shadow lights

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟡 Low | `bug` | [F-33](#f-33) | Open |

**What is wrong**

`SliderInt(..., 0, mv_shadows.size() - 1)` ([`Light.cpp:179`](../Teapot/src/Light/Light.cpp#L179)) underflows for an empty list, and `GetShadowID` ([`Light.h:54`](../Teapot/src/Light/Light.h#L54)) then indexes element 0 of an empty vector.

> 💡 **Concept.** Unsigned arithmetic wraps: `0 - 1` on a `size_t` is a very large number.

**Simplest fix.** Return early when the list is empty.

### 3.4 Shadows

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [SHW-01](#shw-01) | Each shadow holds a reference into a `std::vector` that can move | 🔴 High | [F-24](#f-24) | ✅ Done |
| [SHW-02](#shw-02) | The shadow sampler is given a texture id where a texture unit is required | 🔴 High | [F-24](#f-24) | ✅ Done |
| [SHW-03](#shw-03) | The shadow camera ignores light direction and can be NaN | 🔴 High | [F-24](#f-24) | ✅ Done |
| [SHW-04](#shw-04) | Shadows and lights are matched by two different orderings | 🟠 Medium | [F-24](#f-24) | ✅ Done |
| [SHW-05](#shw-05) | Shadow lookup has no edge handling and a constant bias | 🟠 Medium | [F-24](#f-24) | Open |
| [SHW-06](#shw-06) | Shadow pass cost | 🟠 Medium | [F-24](#f-24), [F-30](#f-30) | Open |

<a id="shw-01"></a>
## SHW-01 — Each shadow holds a reference into a `std::vector` that can move

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `memory-safety` | [F-24](#f-24) | ✅ Done 2026-10-16 · M0 step 2 |

**What is wrong**

- `CreateDirectionalLight` pushes the light into a vector and passes `mv_directionalLights.back().position` to the new `Shadow` ([`Light.cpp:74`](../Teapot/src/Light/Light.cpp#L74); spot lights do the same at [`:81`](../Teapot/src/Light/Light.cpp#L81)).
- The shadow stores it as `const glm::vec3&` ([`Shadow.h:15`](../Teapot/src/Shadow/Shadow.h#L15)).
- When a second light of the same type is added, the vector reallocates and the first shadow's reference points at freed memory, which is then read every frame.
- It has not shown up because the sandbox creates exactly one light of each type.

> 💡 **Concept.** Reference invalidation. Growing a `std::vector` may move all its elements; every pointer and reference into it becomes invalid.

**Simplest fix.** Do not store the reference. Pass the light's position and direction as arguments to `RenderShadow` each frame.

✅ **Status.** Done on 2026-10-16, M0 step 2. `Shadow` stores nothing from its light. Each light records its `shadowIndex`, and the light's current values are passed to `RenderDirectionalShadow` or `RenderSpotShadow` every frame. Checked with AddressSanitizer and two lights of each type.

<a id="shw-02"></a>
## SHW-02 — The shadow sampler is given a texture id where a texture unit is required

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `correctness` | [F-24](#f-24) | ✅ Done 2026-12-07 · M0 step 4 |

🧪 **Verified by running**

**What is wrong**

- [`Shadow.cpp:27`](../Teapot/src/Shadow/Shadow.cpp#L27) sets the sampler uniform to the texture's GL *name*, and [`ShadowMapping.cpp:47`](../Teapot/src/Shadow/ShadowMapping.cpp#L47) activates `GL_TEXTURE0 + depthMapTexture`.
- The two mistakes cancel out as long as texture ids are small. In the default scene the shadow maps are among the first textures created, so it works.
- Because every imported mesh loads its own textures (MDL-02), a few large models push the ids past the number of texture units (a driver limit, commonly 80 to 192). After that `glActiveTexture` fails and shadows disappear.
- An id can also collide with a unit that a material uses.

> 💡 **Concept.** A texture *name* identifies a texture object. A texture *unit* is one of a small number of numbered slots (0, 1, 2 …) that shaders sample from. A sampler uniform holds a unit number, never a name.

**Simplest fix.** Reserve fixed units: material maps on units 0 to 3, shadow maps from unit 8. Set the sampler to `8 + shadowIndex` and bind with `glActiveTexture(GL_TEXTURE0 + 8 + shadowIndex)`.

✅ **Status.** Done on 2026-12-07, M0 step 4. [`TextureUnits.h`](../Teapot/src/Renderer/TextureUnits.h) defines material units 0–3 and shadow units 8–9. [`Light::RunShader`](../Teapot/src/Light/Light.cpp) assigns the sampler and binds the matching texture to the same unit each frame. [`ShadowMapping::BindTexture`](../Teapot/src/Shadow/ShadowMapping.cpp) takes the unit explicitly; GL texture names are used only to identify objects. Material units outside 0–3 and a third shadow light are rejected before creating GL objects or changing the light lists. The existing two-shadow shader capacity is unchanged; extending it belongs to F-24 step 4. The stand-alone GL harness passed with texture ids beyond the driver's unit limit.

<a id="shw-03"></a>
## SHW-03 — The shadow camera ignores light direction and can be NaN

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `correctness` | [F-24](#f-24) | ✅ Done 2026-10-16 · M0 step 1 |

🧪 **Verified by running**

**What is wrong**

`Shadow::RenderShadow` always builds `lookAt(lightPos, origin, +Y)` ([`Shadow.cpp:50`](../Teapot/src/Shadow/Shadow.cpp#L50)).

1. Light direction is ignored. A spot light's shadow always points at the world origin, whatever its `direction` says.
2. When the light is straight above or below the origin, the view direction is parallel to the up vector and `lookAt` divides by zero. The sandbox places its spot light at `(0, 3, 0)` ([`SandboxApp.cpp:13`](../TeapotApp/src/SandboxApp.cpp#L13)). Running the same call gives a view matrix with 8 of its 16 entries NaN. Nothing is drawn into that shadow map, so **the spot light casts no shadow in the default scene** until its position slider is moved off the axis. In the README screenshot it sits at x = −0.943.
3. Projection sizes are fixed: an orthographic box of ±10 units with depth 1 to 20 ([`Shadow.cpp:39`](../Teapot/src/Shadow/Shadow.cpp#L39)), and a 45° perspective ([`:51`](../Teapot/src/Shadow/Shadow.cpp#L51)) regardless of the spot's cone.

> 💡 **Concept.** A shadow map is the scene rendered from the light's point of view, so the light needs a proper camera: a view matrix from its position and direction, and a projection that covers what it lights. `lookAt` needs an up vector that is not parallel to the view direction.

**Simplest fix.** View = `lookAt(pos, pos + direction, up)`, where `up` is +Y, or +Z when the direction is nearly parallel to Y. For a spot light use a perspective projection with field of view = 2 × outer cone angle. For a directional light place the camera back along the direction from the scene centre.

✅ **Status.** Done on 2026-10-16, M0 step 1. The camera follows the light's direction, the up vector switches to +Z near vertical, and the spot's field of view is twice its outer cone angle. The directional box is still ±10 units around the origin until F-24 step 5.

<a id="shw-04"></a>
## SHW-04 — Shadows and lights are matched by two different orderings

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` `design` | [F-24](#f-24) | ✅ Done 2026-12-07 · M0 step 4 |

**What is wrong**

- C++ stores shadows in creation order. The shader counts directional lights first and spot lights second ([`MaterialShader.shader:123`](../Teapot/shaders/MaterialShader.shader#L123)) to choose `map0` or `map1`.
- Create a spot light before a directional light and each receives the other's shadow.
- The counter that names the samplers is a file-level static ([`Shadow.cpp:5`](../Teapot/src/Shadow/Shadow.cpp#L5)) that never resets.

> 💡 **Concept.** Implicit coupling through ordering. When two lists must line up, store the link as data.

**Simplest fix.** Give each light a `shadowIndex` (−1 for none) and upload it with the light.

✅ **Status.** Done on 2026-12-07, M0 step 4. [`Light::RunShader`](../Teapot/src/Light/Light.cpp) uploads each directional/spot light's `shadowIndex`, and [`MaterialShader.shader`](../Teapot/shaders/MaterialShader.shader) uses that index to select both the map and its light-space position. [`Shadow`](../Teapot/src/Shadow/Shadow.cpp) no longer assigns samplers or uses a process-global counter. The stand-alone GL harness checked both creation orders, two independent light collections and two lights of the same type.

<a id="shw-05"></a>
## SHW-05 — Shadow lookup has no edge handling and a constant bias

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `correctness` | [F-24](#f-24) | Open |

**What is wrong**

In `ShadowCalculation` ([`MaterialShader.shader:283`](../Teapot/shaders/MaterialShader.shader#L283)):

- There is no test for fragments outside the light's frustum. With `GL_CLAMP_TO_EDGE` ([`ShadowMapping.cpp:13`](../Teapot/src/Shadow/ShadowMapping.cpp#L13)), anything beyond the far plane is always "in shadow", points beside the frustum reuse the edge texels, and points behind a spot light are projected through and receive false shadows.
- The bias is a constant 0.001 ([`:293`](../Teapot/shaders/MaterialShader.shader#L293)). That is too small at grazing angles, and wrong for perspective depth, which is not linear.
- Point lights cast no shadows.

> 💡 **Concept.** Shadow acne and peter-panning, and what light-space coordinates look like outside the 0 to 1 range.

**Simplest fix.** Return 0 when `projCoords.z > 1.0` or `fragPosLightSpace.w <= 0`. Use `GL_CLAMP_TO_BORDER` with a white border. Use a slope-dependent bias: `max(0.005 * (1.0 - dot(n, l)), 0.0005)`.

<a id="shw-06"></a>
## SHW-06 — Shadow pass cost

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `performance` `resource-leak` | [F-24](#f-24), [F-30](#f-30) | Open |

**What is wrong**

- Every shadow light owns a 4096×4096 depth texture ([`ShadowMapping.h:33`](../Teapot/src/Shadow/ShadowMapping.h#L33)), roughly 64 MB each, with no way to change the resolution.
- Every model is drawn once per light per frame; nothing is culled. Material textures and sampler uniforms were also sent to the depth shader. ✅ Since M0 step 5, [`ModelHandler::DrawShadowCasters`](../Teapot/src/Models/Model/ModelHandler.cpp) calls [`Renderer::DrawGeometry`](../Teapot/src/Renderer/Renderer.cpp), which only binds the vertex array and draws.
- There is no framebuffer completeness check, and the GL objects are never freed (REN-01; ✅ freed since M0 step 3).

The README screenshot reports 48.9 ms per frame (20 FPS) for a small scene. The cause was not measured. Three full passes over unculled high-polygon models is the first thing to check, once a stats panel exists (F-20).

> 💡 **Concept.** A depth-only pass needs positions and nothing else.

**Simplest fix.** Add a `DrawDepthOnly()` to the mesh that binds the vertex array and draws (✅ implemented as `DrawGeometry()` in M0 step 5, also used by debug drawing). Default to 2048². Free the GL objects in the destructor (✅ done in M0 step 3).

### 3.5 Camera and input

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [CAM-01](#cam-01) | The camera reacts to input meant for the UI | 🔴 High | [F-12](#f-12) | Open |
| [CAM-02](#cam-02) | Movement speed depends on frame rate | 🔴 High | [F-01](#f-01) | Open |
| [CAM-03](#cam-03) | The view cube has no lasting effect | 🟠 Medium | [F-12](#f-12) | Open |
| [CAM-04](#cam-04) | Zoom and focus are incomplete | 🟠 Medium | [F-12](#f-12), [F-02](#f-02) | Open |
| [CAM-05](#cam-05) | The camera mixes maths with input and has uninitialised state | 🟠 Medium | [F-12](#f-12) | Open |
| [CAM-06](#cam-06) | The input layer is polling-only | 🟠 Medium | [F-02](#f-02) | Open |

<a id="cam-01"></a>
## CAM-01 — The camera reacts to input meant for the UI

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `ux` | [F-12](#f-12) | Open |

**What is wrong**

- The four `Activate…` functions ([`Camera.h:48`](../Teapot/src/Camera/Camera.h#L48)) poll GLFW directly.
- Nothing checks that the mouse is over the Scene panel or that the user is typing in a field.
- Right-dragging on any panel orbits the camera. Typing `e` in a number field, or pressing W, A, S, D or Q anywhere, moves it.

> 💡 **Concept.** Input routing. Each input should have one consumer, and the UI gets first refusal.

**Simplest fix.** When drawing the Scene panel, record `sceneHovered = ImGui::IsWindowHovered()`. Start a drag only when it is true. Ignore movement keys while `ImGui::GetIO().WantTextInput` is true.

<a id="cam-02"></a>
## CAM-02 — Movement speed depends on frame rate

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `design` | [F-01](#f-01) | Open |

**What is wrong**

- Nothing in the engine measures time. Camera speed is 0.1 units *per frame* ([`Camera.h:183`](../Teapot/src/Camera/Camera.h#L183)).
- `glfwSwapInterval` is never called, so whether the frame rate is capped is left to the driver.
- Holding W moves the camera three times faster at 180 FPS than at 60.

> 💡 **Concept.** Delta time. Express speeds per second and multiply by the seconds elapsed since the previous frame.

**Simplest fix.** In `Run`, take `glfwGetTime()` each frame, subtract the previous value, and pass the difference to `OnUpdate(float dt)`. Call `glfwSwapInterval(1)`.

<a id="cam-03"></a>
## CAM-03 — The view cube has no lasting effect

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` `ux` | [F-12](#f-12) | Open |

**What is wrong**

- `ImGuizmo::ViewManipulate` writes into the camera's view matrix through the non-const `GetViewMatrix()` ([`ApplicationWindow.cpp:178`](../Teapot/src/Scene/ApplicationWindow.cpp#L178)).
- The camera's real state is its eye, target and up vector, and `ActivateFreeMovement` rebuilds the matrix from them every frame ([`Camera.h:117`](../Teapot/src/Camera/Camera.h#L117)), discarding the change.

> 💡 **Concept.** Single source of truth. The matrix is derived data; editing it directly cannot stick.

**Simplest fix.** After `ViewManipulate`, invert the view matrix to read back the new eye position and up vector, keep the same distance to the target, and store those.

<a id="cam-04"></a>
## CAM-04 — Zoom and focus are incomplete

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` `ux` | [F-12](#f-12), [F-02](#f-02) | Open |

**What is wrong**

- `ActivateZoomCamera` ([`Camera.h:120`](../Teapot/src/Camera/Camera.h#L120)) moves the eye but does not rebuild the view matrix. It works only because the sandbox calls `ActivateFreeMovement` after it. It can also move the eye through the target; when the two coincide `lookAt` returns NaN.
- `ProcessMouseScroll` ([`Camera.h:229`](../Teapot/src/Camera/Camera.h#L229)) is private and never called, and no scroll callback is registered. The mouse wheel does nothing.
- "Focus Object" ([`WindowControlUI.cpp:51`](../Teapot/src/Ui/WindowControlUI.cpp#L51)) only changes the target. A small or distant object is not brought into frame.

> 💡 **Concept.** An orbit camera is a target, a distance and two angles. Zoom changes the distance and must keep it above zero.

**Simplest fix.** Clamp the distance to a minimum. Deliver scroll through an event and move along the view direction, scaled by distance. Frame an object using its bounding box.

<a id="cam-05"></a>
## CAM-05 — The camera mixes maths with input and has uninitialised state

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` `bug` | [F-12](#f-12) | Open |

**What is wrong**

- `Camera.h` holds the matrices and also polls the mouse and keyboard, all inline in one 249-line header.
- `m_firstMouseClick` and `m_firstRightMouseClick` ([`Camera.h:185`](../Teapot/src/Camera/Camera.h#L185)) are never initialised, so reading them is undefined behaviour if a button is held on the first frame.
- One "last mouse position" is shared by orbit and pan.
- Clip planes are fixed at 0.1 and 4000.
- There is no orthographic mode.
- `m_yaw` and `m_pitch` are unused.

> 💡 **Concept.** Separate *what a camera is* (position, orientation, projection) from *how it is driven* (a controller that turns input into camera changes).

**Simplest fix.** `Camera` becomes data plus matrix functions. A small `OrbitController` class with `Update(input, dt)` modifies a camera. Initialise every member where it is declared.

<a id="cam-06"></a>
## CAM-06 — The input layer is polling-only

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` `complexity` | [F-02](#f-02) | Open |

**What is wrong**

- `Input` answers "is this key or button down" and "where is the cursor". There is no pressed-this-frame or released edge, no scroll, no modifiers and no mouse delta.
- [`KeyMacros.h:3`](../Teapot/src/Teapot/KeyMacros.h#L3) has letters, digits and punctuation, but no arrows, Shift, Ctrl, Alt, Escape, Delete, Enter, Tab or function keys.
- The class named `WindowsInput` is the GLFW implementation used on Linux too. It sits behind a virtual interface that has only this one implementation, and is created by a static initialiser ([`WindowsInput.cpp:5`](../Teapot/src/Scene/Windows/WindowsInput.cpp#L5)).

> 💡 **Concept.** Polling asks for the state now; events tell you when it changes. An edge is found by comparing this frame's state with the previous frame's.

**Simplest fix.** A plain `InputState` struct with two arrays, `down[]` and `downLastFrame[]`, filled from GLFW callbacks. `Pressed(key)` is `down[key] && !downLastFrame[key]`.

### 3.6 Models, meshes and assets

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [MDL-01](#mdl-01) | Imported meshes without a diffuse texture render black | 🔴 High | [F-08](#f-08) | ✅ Done |
| [MDL-02](#mdl-02) | The same texture is loaded once per mesh | 🟠 Medium | [F-04](#f-04) | Open |
| [MDL-03](#mdl-03) | Import ignores node transforms, missing normals and most maps | 🟠 Medium | [F-31](#f-31), [F-25](#f-25) | Open |
| [MDL-04](#mdl-04) | Path handling assumes `/` and the working directory | 🟠 Medium | [F-04](#f-04) | Open |
| [MDL-05](#mdl-05) | An object's transform is stored twice | 🟠 Medium | [F-06](#f-06), [F-13](#f-13) | Open |
| [MDL-06](#mdl-06) | Model ownership is spread over statics, lambdas and nested shared pointers | 🟠 Medium | [F-06](#f-06) | Open |
| [MDL-07](#mdl-07) | Object colour is baked into the vertices | 🟡 Low | [F-08](#f-08) | Open |

<a id="mdl-01"></a>
## MDL-01 — Imported meshes without a diffuse texture render black

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `correctness` | [F-08](#f-08) | ✅ Done 2026-12-08 · M0 step 5 |

🧪 **Verified by running**

**What is wrong**

- `LoadModel` sets `hasTexture = true` for every model that imports ([`Model.cpp:67`](../Teapot/src/Models/Model/Model.cpp#L67)). The flag is per model, but textures are per mesh.
- A mesh whose material has only a colour is drawn with `hasTexture == 1` and nothing bound on unit 0, which samples as black. The material's colour is never read.
- `Office_chair.mtl` has three such materials, which is why the chair is black in the README screenshot.

> 💡 **Concept.** A material describes a surface: a base colour, optionally multiplied by a texture. The meshes of one model can have different materials.

**Simplest fix.** For each mesh store a `baseColor` (read `AI_MATKEY_COLOR_DIFFUSE`) and a `hasDiffuseMap` flag, and set both as uniforms before drawing that mesh. In the shader: albedo = base colour × (texture if present, else 1).

✅ **Status.** Done on 2026-12-08, M0 step 5. [`Model::ProcessMesh`](../Teapot/src/Models/Model/Model.cpp) reads the imported material's diffuse color, with white as the fallback when the property is absent. [`Renderer`](../Teapot/src/Renderer/Renderer.h) stores the base color and derives its diffuse-map flag from its own successfully loaded textures, updating the flag when a texture is added. Each material draw sets both uniforms. The model-wide `hasTexture` flag is removed. [`MaterialShader.shader`](../Teapot/shaders/MaterialShader.shader) computes base color × optional diffuse texture once and uses it for all three light types, preserving the existing vertex tint. Procedural meshes default to white base color, so their vertex colors remain unchanged. Failed image decoding leaves [`Texture`](../Teapot/src/Renderer/Texture.cpp) unloaded, allowing the same color fallback. Shadow and debug passes use geometry-only drawing and do not upload material uniforms. Pixel readback verified a mixed-material OBJ, draw-order independence, missing files, intentionally black materials and procedural colors. The rest of F-08 remains open.

<a id="mdl-02"></a>
## MDL-02 — The same texture is loaded once per mesh

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `performance` `bug` | [F-04](#f-04) | Open |

**What is wrong**

- The "already loaded?" loop ([`Model.cpp:171`](../Teapot/src/Models/Model/Model.cpp#L171)) searches a list that belongs to the current mesh and is empty at that point, and it compares a full path with a relative one, so it never matches.
- `Laptop.obj` uses `Bake_Col_3.jpg` in three materials, so that image is decoded and uploaded at least three times.
- All loading runs on the main thread at start-up.

> 💡 **Concept.** Caching: key by the resolved file path, load once, share the result.

**Simplest fix.** A `std::map<std::string, Texture*>` in one place that owns all textures. Meshes hold a pointer.

<a id="mdl-03"></a>
## MDL-03 — Import ignores node transforms, missing normals and most maps

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` `correctness` | [F-31](#f-31), [F-25](#f-25) | Open |

**What is wrong**

- `ProcessNode` ([`Model.cpp:72`](../Teapot/src/Models/Model/Model.cpp#L72)) walks the node tree but ignores each node's transform. OBJ files have no hierarchy, so the current assets are fine; an FBX or glTF file would arrive with every part at the origin.
- The import flags ([`Model.cpp:49`](../Teapot/src/Models/Model/Model.cpp#L49)) do not ask for normals to be generated, so a file without normals gets zero normals, and normalising a zero vector in the shader is undefined.
- Tangents are computed and copied, then never uploaded.
- Only diffuse maps are read ([`Model.cpp:152`](../Teapot/src/Models/Model/Model.cpp#L152)), although the assets ship normal, roughness and metallic maps.

> 💡 **Concept.** Model files contain a scene graph: each node's transform is relative to its parent.

**Simplest fix.** Add `aiProcess_GenSmoothNormals`. Add `aiProcess_PreTransformVertices` for now, which bakes node transforms into the vertices, and replace it with a real hierarchy when the scene supports parents.

<a id="mdl-04"></a>
## MDL-04 — Path handling assumes `/` and the working directory

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `portability` | [F-04](#f-04) | Open |

**What is wrong**

- A model's directory is found with `find_last_of('/')` ([`Model.cpp:66`](../Teapot/src/Models/Model/Model.cpp#L66)), which fails for a Windows path with backslashes.
- Texture paths are joined with `"//"` ([`Model.cpp:182`](../Teapot/src/Models/Model/Model.cpp#L182)).
- The scene file stores paths relative to the working directory.

> 💡 **Concept.** Path separators differ between systems; the standard library already handles this.

**Simplest fix.** Use `std::filesystem::path` (`parent_path()` and the `/` operator) together with the asset root from SHD-03.

<a id="mdl-05"></a>
## MDL-05 — An object's transform is stored twice

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` `ux` `bug` | [F-06](#f-06), [F-13](#f-13) | Open |

🧪 **Verified by running**

**What is wrong**

- Each object has a matrix and three vectors for translation, rotation and scale ([`ModelInterface.h:38`](../Teapot/src/Models/ModelInterface.h#L38)).
- The gizmo edits the matrix, after which `DecomposeMtx` recomputes the vectors ([`ApplicationWindow.cpp:192`](../Teapot/src/Scene/ApplicationWindow.cpp#L192)).
- Typing in the number fields edits the vectors, which reach the matrix only when "Manipulate Object" is pressed ([`WindowControlUI.cpp:36`](../Teapot/src/Ui/WindowControlUI.cpp#L36)).

Running the same compose and decompose code shows:

| Case | Result |
|---|---|
| Ordinary rotation (20°, 35°, −50°) with non-uniform scale | Round-trips exactly. |
| Yaw past 90° (0°, 120°, 0°) | Same matrix, but the numbers become (180°, 60°, 180°). This is the pattern visible in `Objects.xml`. |
| Mirrored object (scale −1 on one axis) | Comes back as a different matrix. |
| One axis scaled to 0 | Rotation becomes NaN, which would then be saved. |

> 💡 **Concept.** Single source of truth again. Euler angles are convenient to display but ambiguous to store; a quaternion stores a rotation without that ambiguity.

**Simplest fix.** Store position, rotation as a quaternion, and scale. Build the matrix from them every frame, which is cheap. The gizmo writes back into those three values. Number fields apply immediately. Refuse a scale of zero.

<a id="mdl-06"></a>
## MDL-06 — Model ownership is spread over statics, lambdas and nested shared pointers

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` `complexity` `bug` | [F-06](#f-06) | Open |

**What is wrong**

- Each handler pushes two lambdas that capture `this` into static vectors ([`ModelHandlerInterface.h:20`](../Teapot/src/Models/ModelHandlerInterface.h#L20)) and never removes them. Destroying a handler before the loop ends would call through a dead pointer.
- Models live in a `shared_ptr<vector<shared_ptr<ModelInterface>>>` shared between a handler and the all-static `ModelManager` ([`ModelManager.h:27`](../Teapot/src/Models/ModelManager.h#L27)). Because `ModelManager` is static, models are destroyed during static destruction, after `main` returns, in an order relative to the window ([`SceneContext.cpp:7`](../Teapot/src/Scene/SceneContext.cpp#L7)) that C++ does not define. If the window goes first, every `glDelete*` runs without a GL context.
- The "interface" constructs the concrete `Model` itself ([`ModelHandlerInterface.h:28`](../Teapot/src/Models/ModelHandlerInterface.h#L28)), so the abstraction allows only one implementation.
- `GetModels()` builds a new vector of shared pointers on every call ([`ModelManager.cpp:15`](../Teapot/src/Models/ModelManager.cpp#L15)).

> 💡 **Concept.** Ownership: who creates, who destroys, and in what order. Static objects in different files are destroyed in an order you do not control.

**Simplest fix.** One `Scene` object, owned by `Application`, holds a `std::vector` of scene objects. The application destroys the scene before the window. The two render lists ("lit" and "debug") become a flag on the object.

<a id="mdl-07"></a>
## MDL-07 — Object colour is baked into the vertices

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟡 Low | `design` | [F-08](#f-08) | Open |

**What is wrong**

Colour is written into every vertex at creation ([`Model.cpp:101`](../Teapot/src/Models/Model/Model.cpp#L101) and the shape generators). It cannot change afterwards, and the `color` attribute in the scene file is ignored for imported models.

**Simplest fix.** Make colour a material uniform; the same change as REN-06.

### 3.7 Shape generator

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [SHP-01](#shp-01) | Saving and reloading changes the size of spheres and cylinders | 🔴 High | [F-09](#f-09), [F-35](#f-35) | Open |
| [SHP-02](#shp-02) | Shapes have no texture coordinates and upload uninitialised memory | 🟠 Medium | [F-35](#f-35) | Open |
| [SHP-03](#shp-03) | Geometry defects in the cube, cylinder and plane | 🟠 Medium | [F-35](#f-35) | Open |
| [SHP-04](#shp-04) | More structure than the problem needs | 🟡 Low | [F-35](#f-35) | Open |

<a id="shp-01"></a>
## SHP-01 — Saving and reloading changes the size of spheres and cylinders

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `correctness` | [F-09](#f-09), [F-35](#f-35) | Open |

**What is wrong**

Shapes are constructed in two places with different arguments.

| Shape | "Create" button ([`ShapeFactory.h:21`](../Teapot/src/ShapeGenerator/ShapeFactory.h#L21)) | Scene loader ([`ModelReader.cpp:67`](../Teapot/src/Teapot/ModelReader.cpp#L67)) |
|---|---|---|
| Cube | size 1.0 | size 1.0 |
| Sphere | radius 0.30 | radius 1.0 |
| Cylinder | size 0.30, height 1.0, 30 sectors | size 1.0, height **30**, 30 sectors |

- The loader calls `Cylinder(1.0f, color, 30, 30)`. The third parameter is the height, so a loaded cylinder is 30 units tall.
- The scene file stores only the shape type.
- After save and restart, a sphere made with the button is 3.3 times larger and a cylinder is a different object.

> 💡 **Concept.** One definition for each fact, and a saved file must contain everything needed to rebuild the object.

**Simplest fix.** One function per shape with one set of default parameters, called from both places. Write the parameters into the scene file.

<a id="shp-02"></a>
## SHP-02 — Shapes have no texture coordinates and upload uninitialised memory

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` | [F-35](#f-35) | Open |

**What is wrong**

- No generator writes `texUV`, so primitives cannot be textured.
- The cube and cylinder declare `Teapot::Vertex tmp;` without initialising it ([`Cube.cpp:34`](../Teapot/src/ShapeGenerator/Cube.cpp#L34), [`Cylinder.cpp:42`](../Teapot/src/ShapeGenerator/Cylinder.cpp#L42)), so the fields they do not set contain whatever was on the stack, and that is sent to the GPU.

> 💡 **Concept.** Default initialisation: a local struct of plain floats is not zeroed unless you write `Vertex tmp{};`. UV mapping: each shape needs a rule that maps its surface onto the unit square.

**Simplest fix.** Write `Vertex tmp{};` everywhere. Add UVs: longitude and latitude for the sphere, angle and height for the cylinder, per face for the cube.

<a id="shp-03"></a>
## SHP-03 — Geometry defects in the cube, cylinder and plane

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` `correctness` | [F-35](#f-35) | Open |

**What is wrong**

- **Cube pivot.** z runs from −size to 0 ([`Cube.cpp:28`](../Teapot/src/ShapeGenerator/Cube.cpp#L28), [`:69`](../Teapot/src/ShapeGenerator/Cube.cpp#L69)) while x and y are centred. The pivot is the middle of the top face, so rotation and scaling act around the wrong point.
- **Cube caps.** Top and bottom use the same index order ([`Cube.cpp:94`](../Teapot/src/ShapeGenerator/Cube.cpp#L94)), so one of them faces inward. It is invisible now and will vanish when culling is enabled (REN-03).
- **Cylinder caps.** Both caps use the top radius ([`Cylinder.cpp:107`](../Teapot/src/ShapeGenerator/Cylinder.cpp#L107)); a shape with a different base radius gets the wrong base.
- **Plane.** Offsets are computed as `int` ([`Plane.cpp:28`](../Teapot/src/ShapeGenerator/Plane.cpp#L28)), so a slice size that is not a whole number is truncated and quads overlap. The width and height parameter names are swapped between [`Plane.h:9`](../Teapot/src/ShapeGenerator/Plane.h#L9) and the source file. Plane is commented out of the factory but can still be loaded from a scene file.

> 💡 **Concept.** Winding order and face orientation, and the object-space origin (pivot).

**Simplest fix.** Centre the cube. Reverse the bottom cap's index order. Use the base radius for the base cap. Make the plane offsets `float`. These are a good first target for tests: for every triangle, check that its normal points away from the shape's centre.

<a id="shp-04"></a>
## SHP-04 — More structure than the problem needs

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟡 Low | `complexity` `dead-code` | [F-35](#f-35) | Open |

**What is wrong**

- `Shape` stores `vertices` and also separate `positions`, `colors` and `normals` arrays holding the same data ([`Shapes.h:20`](../Teapot/src/ShapeGenerator/Shapes.h#L20)).
- Each shape class overrides five virtual accessors that return those public members ([`Shapes.h:34`](../Teapot/src/ShapeGenerator/Shapes.h#L34)), and nothing calls them.
- The factory is a `std::map` of `std::function` ([`ShapeFactory.h:19`](../Teapot/src/ShapeGenerator/ShapeFactory.h#L19)).
- `CreateModel(Shape&)` moves the data out of its argument and leaves the caller's object empty.

> 💡 **Concept.** A shape generator is a function from parameters to triangles. It needs no class hierarchy.

**Simplest fix.** `struct MeshData { std::vector<Vertex> vertices; std::vector<unsigned int> indices; };` and plain functions such as `MeshData MakeSphere(float radius, int sectors, int stacks)`. A `switch` on the shape type replaces the map.

### 3.8 Scene and serialization

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [SCN-01](#scn-01) | The scene file is fragile and incomplete | 🟠 Medium | [F-09](#f-09) | Open |
| [SCN-02](#scn-02) | Saving can lose the scene | 🟠 Medium | [F-09](#f-09) | Open |
| [SCN-03](#scn-03) | A failed import still creates an object | 🟠 Medium | [F-09](#f-09) | Open |
| [SCN-04](#scn-04) | There is no `Scene` | 🟠 Medium | [F-06](#f-06) | Open |

<a id="scn-01"></a>
## SCN-01 — The scene file is fragile and incomplete

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` | [F-09](#f-09) | Open |

**What is wrong**

- `type="0" shape="4"` are raw enum values ([`ModelReader.cpp:34`](../Teapot/src/Teapot/ModelReader.cpp#L34)); reordering an enum silently changes the meaning of old files.
- There is no format version.
- Shape parameters, lights, the camera and materials are not saved.
- The class is called `ModelReader` but it reads and writes scenes.

> 💡 **Concept.** Serialization: a stable, versioned description that does not depend on how data is laid out in memory.

**Simplest fix.** Names instead of numbers (`shape="sphere"`), a `version` attribute, and one section per kind of object.

<a id="scn-02"></a>
## SCN-02 — Saving can lose the scene

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `bug` `ux` | [F-09](#f-09) | Open |

**What is wrong**

- `SaveSceneToXML` first opens the file with truncation ([`ModelReader.cpp:104`](../Teapot/src/Teapot/ModelReader.cpp#L104)), then builds the document, then writes it. If the write fails, the old scene is already gone.
- The truncation step is unnecessary, because `save_file` overwrites.
- The "Save Scene" button ([`SandboxApp.cpp:45`](../TeapotApp/src/SandboxApp.cpp#L45)) overwrites `Objects.xml` without asking, and objects that were commented out in the file are lost.

> 💡 **Concept.** Atomic save: write to a temporary file, then rename it over the original. The original is intact until the new file is complete.

**Simplest fix.** Remove the truncation. Save to `path + ".tmp"`, then call `std::filesystem::rename`.

<a id="scn-03"></a>
## SCN-03 — A failed import still creates an object

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `robustness` | [F-09](#f-09) | Open |

**What is wrong**

- When Assimp fails, the `Model` constructor logs and returns ([`Model.cpp:56`](../Teapot/src/Models/Model/Model.cpp#L56)), and `CreateModel` adds the empty model to the list anyway ([`ModelHandlerInterface.h:36`](../Teapot/src/Models/ModelHandlerInterface.h#L36)).
- A scene entry with `shape="0"` and no `path` does the same.
- The empty object appears in the Objects list and is written back on save.

> 💡 **Concept.** A constructor cannot report failure except by throwing. A function that returns success or failure is simpler to check.

**Simplest fix.** A `LoadModel(path)` function that returns null on failure. Add to the scene only on success.

<a id="scn-04"></a>
## SCN-04 — There is no `Scene`

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` | [F-06](#f-06) | Open |

**What is wrong**

- "The scene" is the static `ModelManager`, two handlers, a `Light` inside one handler, and a camera inside `SceneContext`.
- A scene cannot be cleared and replaced, there cannot be two, objects cannot have parents, and saving has to know about each piece separately.

> 💡 **Concept.** One object that owns everything in the world makes loading, saving and clearing single operations.

**Simplest fix.** See [F-06](#f-06).

### 3.9 Editor, events and application core

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [EDT-01](#edt-01) | Engine and editor are one thing | 🟠 Medium | [F-07](#f-07) | Open |
| [EDT-02](#edt-02) | Selecting and editing objects is slow | 🟠 Medium | [F-13](#f-13), [F-14](#f-14), [F-16](#f-16) | Open |
| [EDT-03](#edt-03) | The window size API is misleading | 🟡 Low | [F-07](#f-07) | Open |
| [EVT-01](#evt-01) | The event system is not yet the engine's input path | 🟠 Medium | [F-02](#f-02) | Open |
| [EVT-02](#evt-02) | Event design choices to settle, and machinery to remove | 🟡 Low | [F-02](#f-02) | Open |
| [APP-01](#app-01) | Start-up failures are caught and ignored | 🔴 High | [F-00](#f-00), [F-03](#f-03) | Open |
| [APP-02](#app-02) | Global mutable state | 🔴 High | [F-06](#f-06), [F-07](#f-07) | Open |
| [APP-03](#app-03) | The frame loop has no time step and a fixed shape | 🟠 Medium | [F-01](#f-01), [F-07](#f-07) | Open |
| [APP-04](#app-04) | No logging or assertions | 🟠 Medium | [F-03](#f-03) | Open |

<a id="edt-01"></a>
## EDT-01 — Engine and editor are one thing

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` `coupling` | [F-07](#f-07) | Open |

**What is wrong**

- `ApplicationWindow` creates the OS window, initialises ImGui, builds the dockspace, draws the "Scene" panel and runs the gizmo ([`ApplicationWindow.cpp:61`](../Teapot/src/Scene/ApplicationWindow.cpp#L61)).
- The abstract `Window` owns the scene framebuffer and the gizmo snap values ([`Window.h:54`](../Teapot/src/Teapot/Window.h#L54)).
- An application built on Teapot always gets the editor shell and cannot draw directly to its window.

> 💡 **Concept.** Layering. The runtime should not know that an editor exists; the editor is one application built on the runtime.

**Simplest fix.** See [F-07](#f-07). Do it late, once the renderer has its own class.

<a id="edt-02"></a>
## EDT-02 — Selecting and editing objects is slow

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `ux` | [F-13](#f-13), [F-14](#f-14), [F-16](#f-16) | Open |

**What is wrong**

- Selection is a combo box. There is no click-to-select in the viewport, no object list, no rename, duplicate or undo, and typed transform values need a button press (MDL-05).
- Two objects with the same name cannot both be selected, because ImGui derives widget ids from labels and the "Shape N" counter restarts at 0 on every run ([`WindowControlUI.cpp:106`](../Teapot/src/Ui/WindowControlUI.cpp#L106)).
- "Remove Shape" removes any selected object, including imported models.
- The gizmo is always in world space.

**Simplest fix.** See [F-13](#f-13) and [F-14](#f-14). Until then, wrap each list entry in `ImGui::PushID(index)` so names need not be unique.

<a id="edt-03"></a>
## EDT-03 — The window size API is misleading

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟡 Low | `design` | [F-07](#f-07) | Open |

**What is wrong**

- `ApplicationWindow` keeps a *reference* to the caller's `WindowProps` ([`ApplicationWindow.h:44`](../Teapot/src/Scene/ApplicationWindow.h#L44)) and overwrites its width and height with the Scene *panel* size ([`ApplicationWindow.cpp:115`](../Teapot/src/Scene/ApplicationWindow.cpp#L115)). `GetWidth()` therefore returns the panel size.
- Two typos are part of the public interface: `OnFistUpdate` and `GetHeigth`.

**Simplest fix.** Copy the props. Offer `GetWindowSize()` and `GetViewportSize()` separately. Fix the names.

<a id="evt-01"></a>
## EVT-01 — The event system is not yet the engine's input path

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` | [F-02](#f-02) | Open |

**What is wrong**

- Three events exist: window close, viewport resized and gizmo settings.
- Keyboard, mouse buttons, cursor, scroll and OS-window resize are still polled or not handled; only one GLFW callback is registered ([`ApplicationWindow.cpp:41`](../Teapot/src/Scene/ApplicationWindow.cpp#L41)).

**Simplest fix.** Build on the observer events recorded in [TEA-20]. [TEA-24] covers the Scene viewport routing slice of [F-02](#f-02).

<a id="evt-02"></a>
## EVT-02 — Event design choices to settle, and machinery to remove

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟡 Low | `design` `complexity` | [F-02](#f-02) | Open |

**What is wrong**

- `Event<TData>` is a class template with one static subscriber list per data type. All instances of an event type share one global channel, so an event cannot be scoped to one window or one object.
- Dispatch is immediate. A callback runs inside `Publish`, possibly in the middle of rendering.
- A subscriber cannot mark an event as handled (needed for CAM-01), there is no ordering, and the only way to unsubscribe is to destroy the instance.
- Every `Publish` locks a global recursive mutex and copies the subscriber list ([`Event.h:65`](../Teapot/src/Observer/Event.h#L65)), and every subscriber is a separate `shared_ptr` allocation ([`Event.h:60`](../Teapot/src/Observer/Event.h#L60)). The engine is single-threaded, so the lock protects nothing.

> 💡 **Concept.** The observer pattern, and immediate versus queued dispatch.

**A simpler design to consider.** A plain event queue:

- a `std::vector<Event>`, where `Event` is a small struct with a `type` enum and a few fields;
- GLFW callbacks push onto it;
- once per frame the application loops over the queue and calls `OnEvent(event)` on the editor and then on the camera controller, stopping when one returns "handled".

There are no templates and no mutex, and the order is written in one place. This is an open decision ([section 7](#7-decisions)).

<a id="app-01"></a>
## APP-01 — Start-up failures are caught and ignored

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `bug` `robustness` | [F-00](#f-00), [F-03](#f-03) | Open |

**What is wrong**

- The constructor wraps scene, window and camera creation in `try`/`catch`, prints the message and carries on ([`Application.cpp:12`](../Teapot/src/Teapot/Application.cpp#L12)); the next line creates shaders.
- A failed `glfwInit` ([`ApplicationWindow.cpp:24`](../Teapot/src/Scene/ApplicationWindow.cpp#L24)), a null window ([`:36`](../Teapot/src/Scene/ApplicationWindow.cpp#L36)) and a GLAD failure ([`:43`](../Teapot/src/Scene/ApplicationWindow.cpp#L43)) are not treated as fatal either.
- On a machine without the required GL version, the result is a crash inside the first GL call instead of a message.

> 💡 **Concept.** Fail fast: stop at the first point where continuing cannot work, with a message that says why.

**Simplest fix.** Check each step, log the reason, and return failure from an `Init()` function that `main` checks.

<a id="app-02"></a>
## APP-02 — Global mutable state

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `design` | [F-06](#f-06), [F-07](#f-07) | Open |

**What is wrong**

There are six pieces of global state:

1. `Application::s_Instance` ([`Application.h:47`](../Teapot/src/Teapot/Application.h#L47))
2. `SceneContext`
3. the all-static `ModelManager`
4. the handlers' lambda registries
5. `Input::s_Instance`
6. the shadow counter

UI functions also keep `static` locals ([`WindowControlUI.cpp:63`](../Teapot/src/Ui/WindowControlUI.cpp#L63)). Any code can reach and change any of them. Dependencies are therefore invisible in function signatures, start-up and shutdown order is implicit (MDL-06), and nothing can be tested without opening a window.

> 💡 **Concept.** Explicit dependencies: pass a function what it needs as parameters.

**Simplest fix.** `Application` owns the window, renderer, scene and input as ordinary members and passes references down. Do it gradually: each roadmap item that replaces a subsystem removes that subsystem's global.

<a id="app-03"></a>
## APP-03 — The frame loop has no time step and a fixed shape

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `design` | [F-01](#f-01), [F-07](#f-07) | Open |

**What is wrong**

- In the loop at [`Application.cpp:41`](../Teapot/src/Teapot/Application.cpp#L41) there is no delta time (CAM-02).
- The user's `OnUpdate` runs after the scene has been drawn, so camera input appears one frame late.
- `OnUpdateAwake` is pure virtual, so every application must write an empty override ([`SandboxApp.cpp:24`](../TeapotApp/src/SandboxApp.cpp#L24)).
- Engine UI and application UI share one callback.

> 💡 **Concept.** The classic loop: read input, update with delta time, render, present.

**Simplest fix.** `Update(dt)`, then `Render()`, then `DrawUI()`, each a virtual function with an empty default.

<a id="app-04"></a>
## APP-04 — No logging or assertions

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `maintainability` | [F-03](#f-03) | Open |

**What is wrong**

- There are 26 direct `std::cout` and `std::cerr` calls across 8 files, with no levels and no way to silence or redirect them.
- Successful shader compiles and every texture load print.
- There is no engine assert macro.

**Simplest fix.** See [F-03](#f-03).

### 3.10 Build and repository

| ID | Issue | Severity | Resolved by | Status |
|---|---|---|---|---|
| [BLD-01](#bld-01) | Assimp is wired differently, and riskily, on each platform | 🔴 High | [F-11](#f-11) | Open |
| [BLD-02](#bld-02) | Generated and binary files are tracked | 🟠 Medium | [F-11](#f-11) | Open |
| [BLD-03](#bld-03) | No warnings, tests, CI or formatter | 🟠 Medium | [F-10](#f-10) | Open |
| [BLD-04](#bld-04) | Unused code is compiled and shipped | 🟡 Low | [F-11](#f-11) | Open |

<a id="bld-01"></a>
## BLD-01 — Assimp is wired differently, and riskily, on each platform

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🔴 High | `build` `portability` | [F-11](#f-11) | Open |

🧪 **Verified by running** (header comparison)

**What is wrong**

- **Linux.** The engine compiles against the headers in `Teapot/vendor/assimp/include` but links the system library, which is version 6.0.4 on this machine. The struct layouts differ: the installed `aiScene` has three extra members (`mName`, `mNumSkeletons`, `mSkeletons`) and `aiMesh` has an extra `mTextureCoordsNames`. It works today because the code reads only members that come before the additions. That is luck, not a guarantee.
- **Windows.** Both Debug and Release link `assimp-vc142-mtd.lib`, a prebuilt *debug* library ([`Teapot.lua:56`](../Teapot/Teapot.lua#L56)), and its 14 MB DLL is committed to the repository.

> 💡 **Concept.** ABI. A header and the library it describes must come from the same version, or the two sides disagree about where struct members are.

**Simplest fix.** On Linux, remove the vendored include path and use the system headers. Longer term, build Assimp from source as a submodule on both platforms.

<a id="bld-02"></a>
## BLD-02 — Generated and binary files are tracked

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `build` | [F-11](#f-11) | Open |

**What is wrong**

- Four premake-generated Makefiles are in git and change on every regeneration; they are 4 of the 25 files staged right now.
- `premake5` and `premake5.exe` (3.5 MB together) are committed.
- `imgui.ini` is tracked twice; the one in the root is used and `TeapotApp/imgui.ini` is stale.

**Simplest fix.** Add `Makefile` and `imgui.ini` to `.gitignore` and remove them from the index with `git rm --cached`. Either document the required premake version, or keep the binaries deliberately and say so in the README.

<a id="bld-03"></a>
## BLD-03 — No warnings, tests, CI or formatter

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟠 Medium | `build` `maintainability` | [F-10](#f-10) | Open |

🧪 **Verified by running**

**What is wrong**

- The premake scripts set no warning flags. Checking all 25 engine `.cpp` files with `g++ 15.2 -Wall -Wextra` gives 0 errors and 9 warnings: 7 signed/unsigned comparisons in `Light.cpp` and 2 integer-to-pointer casts for `ImTextureID`. Turning warnings on therefore costs almost nothing.
- `NDEBUG` is never defined, so `assert`, including glm's, stays active in Release.
- There are no tests, no CI workflow (the README badge is SonarCloud only) and no `.clang-format`; tabs and spaces are mixed, and two files start with a byte-order mark.

**Simplest fix.** See [F-10](#f-10).

<a id="bld-04"></a>
## BLD-04 — Unused code is compiled and shipped

| Severity | Tags | Resolved by | Status |
|---|---|---|---|
| 🟡 Low | `build` `dead-code` | [F-11](#f-11) | Open |

**What is wrong**

[`Teapot.lua:17`](../Teapot/Teapot.lua#L17) compiles all of ImGuizmo's extras (GraphEditor, ImSequencer, ImCurveEdit, ImGradient); none is used. ImGui is 1.89.2 WIP, from early 2023.

Unused engine code:

- `Renderer::DrawShape`
- `Renderer::Clear`
- `VertexBuffer::BufferDataModification`
- `Texture::Delete`
- `ShadowMapping::DebugShadow` and its `RenderQuad` (which also uploads 20 bytes instead of 80, [`ShadowMapping.cpp:81`](../Teapot/src/Shadow/ShadowMapping.cpp#L81))
- `BasicDepthDebug.shader`
- `Camera::ProcessMouseScroll`
- `Model::LoadTextureToModel`
- the `BIT` macro
- six unused members in the sandbox ([`SandboxApp.cpp:51`](../TeapotApp/src/SandboxApp.cpp#L51))
- three `#include <future>`

The README tells Linux users to run the binary with `sudo` ([`README.md:77`](../README.md#L77)), which a graphics application should not need.

**Simplest fix.** Delete it. Git keeps the history.

---

## 4. Engine character

> **Teapot is a small, readable OpenGL engine with a built-in editor where everything the renderer does can be seen and changed live.**

This direction builds on what is already distinctive in the code: the Shadow Map Debug window, the live light panels, the gizmo and the parametric shape generator. It also suits a project whose purpose is learning, because the engine's own tools show you what each technique is doing.

**Pillars, in priority order.**

| # | Pillar | What it means |
|---|---|---|
| 1 | **See it.** | Every buffer and every pass can be shown on screen. |
| 2 | **Change it.** | Shaders reload on save; materials and lights are edited live. |
| 3 | **Understand it.** | Explicit passes, plain data, code that reads top to bottom, and examples. |
| 4 | **Build with it.** | The engine works as a library in another project. |

**Guiding principles.**

| # | Principle | What it means |
|---|---|---|
| 1 | **Teapot is a learning project.** | Every issue above names its concept. Every feature below says what building it teaches. |
| 2 | **Fundamentals over cleverness.** | Plain structs and functions, explicit ownership, simple loops, core OpenGL calls. Avoid template metaprogramming, type erasure, deep inheritance, and ranges, concepts or coroutines where a loop will do. |
| 3 | **Build it yourself first, one concept at a time.** | Each step should be small enough to understand and test alone. Use a library only where the problem is not the lesson: image decoding, model import, windowing. No ECS library and no logging library. |
| 4 | **Existing code is held to the same rule.** | The `complexity` tag marks where today's code is heavier than it needs to be. |

---

## 5. Feature To-Do

Sizes are rough guides, not estimates:

| Size | Meaning |
|---|---|
| **S** | Small and self-contained |
| **M** | Touches several files or needs a new concept |
| **L** | Changes the engine's structure |

"Closes" lists the audit issues the feature resolves. "Milestone" is where [section 6](#6-suggested-order) places the feature.

### A. Foundations

| ID | Feature | Size | Milestone | Closes | Status |
|---|---|---|---|---|---|
| [F-00](#f-00) | Explicit OpenGL 4.6 context | S | M1 | APP-01 | Open |
| [F-01](#f-01) | Frame clock and delta time | S | M1 | CAM-02, APP-03 | Open |
| [F-02](#f-02) | Input as events | M | M1 | CAM-04, CAM-06, EVT-01, EVT-02 | Open |
| [F-03](#f-03) | Logger, assert and GL debug callback | S | M1 | REN-07, APP-01, APP-04 | Open |
| [F-04](#f-04) | Non-copyable GL objects and an asset manager | M | M1 | REN-01, REN-08, SHD-03, MDL-02, MDL-04 | ◐ Partly done |
| [F-05](#f-05) | `SceneRenderer` with explicit passes | L | M3 | REN-02 | Open |
| [F-06](#f-06) | Scene as a plain list of objects | L | M5 | MDL-05, MDL-06, SCN-04, APP-02 | Open |
| [F-07](#f-07) | Engine and editor split | L | M5 | EDT-01, EDT-03, APP-02, APP-03 | Open |
| [F-08](#f-08) | Materials | M | M3 | MDL-01, MDL-07, LGT-04 | ◐ Partly done |
| [F-09](#f-09) | Scene format version 2 | M | M5 | SHP-01, SCN-01, SCN-02, SCN-03, LGT-03 | Open |
| [F-10](#f-10) | Warnings, tests and CI | M | M1 | BLD-03 | Open |
| [F-11](#f-11) | Dependency and repository cleanup | S | M1 | BLD-01, BLD-02, BLD-04 | Open |

<a id="f-00"></a>
## F-00 — Explicit OpenGL 4.6 context

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `architecture` | S | [APP-01](#app-01) | M1 | Open |

**Build.**

- Request version 4.6, core profile, on both platforms, plus a debug context in Debug builds.
- Check the window pointer.
- Print vendor, renderer and version at start.
- Exit with a readable message if creation fails.
- Change the shaders to `#version 460 core`.

**You learn.** What an OpenGL context is, core versus compatibility profile, and how version requests work.

<a id="f-01"></a>
## F-01 — Frame clock and delta time

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `architecture` | S | [CAM-02](#cam-02), [APP-03](#app-03) | M1 | Open |

**Build.**

- Measure the time between frames with `glfwGetTime()`.
- Clamp it to a maximum such as 0.1 s so that pausing in a debugger does not produce one enormous step.
- Pass it to `OnUpdate(float dt)`.
- Call `glfwSwapInterval(1)` and add a vsync checkbox.

**You learn.** Frame-rate independence, and why time steps are clamped.

<a id="f-02"></a>
## F-02 — Input as events

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `architecture` | M | [CAM-04](#cam-04), [CAM-06](#cam-06), [EVT-01](#evt-01), [EVT-02](#evt-02) | M1 | Open |

**Build.**

- Register GLFW callbacks for keys, mouse buttons, cursor, scroll and framebuffer size. Each produces a small event.
- Keep `down` and `downLastFrame` arrays for "pressed this frame".
- Complete the key table.
- Deliver events to the UI first and the camera second.

The observer foundation is recorded in [TEA-20]. [TEA-24] covers Scene viewport routing. The broader input roadmap and the event design in [EVT-02](#evt-02) are open.

**You learn.** Polling versus events, edge detection, and routing an event to one consumer.

<a id="f-03"></a>
## F-03 — Logger, assert and GL debug callback

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `code-quality` | S | [REN-07](#ren-07), [APP-01](#app-01), [APP-04](#app-04) | M1 | Open |

**Build.**

- A function `Log(level, const char* format, ...)` that formats with `vsnprintf`, writes to stderr and appends to an in-memory list shown in a "Log" panel.
- A `TEA_ASSERT(condition, message)` macro that logs the file and line and stops.
- A `glDebugMessageCallback` that forwards driver messages to the logger.

**You learn.** Variadic functions, the `__FILE__` and `__LINE__` macros, and how the driver reports errors.

<a id="f-04"></a>
## F-04 — Non-copyable GL objects and an asset manager

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `architecture` `assets` | M | [REN-01](#ren-01), [REN-08](#ren-08), [SHD-03](#shd-03), [MDL-02](#mdl-02), [MDL-04](#mdl-04) | M1 | ◐ Partly done |

**Build.**

- Delete the copy operations of every GL wrapper. ✅ Done in M0 step 3 (REN-01).
- One `AssetManager` owns a `std::map<std::string, Texture*>`, and the same for shaders and meshes. Asking for a path twice returns the existing pointer. Its destructor deletes everything, and it is destroyed before the window.
- Add `ResolvePath()` with an asset root.
- Fix the texture upload defects while moving the code.

**You learn.** Ownership, the rule of three, caching, and how relative paths resolve.

<a id="f-05"></a>
## F-05 — `SceneRenderer` with explicit passes

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `architecture` `rendering` | L | [REN-02](#ren-02) | M3 | Open |

**Build.**

- `Render()` is `ShadowPass(); MainPass(); DebugPass();`. Each is a method that binds its target, sets GL state and loops over objects.
- Count draw calls and triangles along the way.
- Rename `Renderer` to `Mesh`.

**You learn.** The structure of a frame, render targets, and why GL state is set per pass.

<a id="f-06"></a>
## F-06 — Scene as a plain list of objects

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `architecture` | L | [MDL-05](#mdl-05), [MDL-06](#mdl-06), [SCN-04](#scn-04), [APP-02](#app-02) | M5 | Open |

**Build.**

- A `SceneObject` struct with a name, a parent index, position, rotation (quaternion), scale, and optional pointers to a mesh, a material and a light, stored in one `std::vector`.
- World matrix = parent's world matrix × local matrix, computed in one loop per frame with parents stored before their children.
- No ECS library.

**You learn.** Transform hierarchies, quaternions, and why data in arrays is both simple and fast.

<a id="f-07"></a>
## F-07 — Engine and editor split

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `architecture` | L | [EDT-01](#edt-01), [EDT-03](#edt-03), [APP-02](#app-02), [APP-03](#app-03) | M5 | Open |

**Build.**

- The library opens a window and renders a scene into whatever target it is given, the window by default.
- A separate `TeapotEditor` program renders into a texture and shows it in a panel.
- Sample applications link only the library.

**You learn.** Layering and the direction of dependencies.

<a id="f-08"></a>
## F-08 — Materials

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` `architecture` | M | [MDL-01](#mdl-01), [MDL-07](#mdl-07), [LGT-04](#lgt-04) | M3 | ◐ Partly done |

**Build.**

- A `Material` struct: base colour, shininess, and pointers to diffuse, specular and normal textures.
- One per mesh, filled from the imported file's material.
- A function `BindMaterial(material, shader)` sets the uniforms and texture units.

**Progress.** M0 step 5 completed per-mesh imported base color and optional diffuse-map handling, closing MDL-01. A standalone `Material` struct, per-material shininess/specular/normal maps and moving object tint out of vertex data remain open.

**Notion.** The import fix is recorded in [TEA-20]. Editable per-object material properties and tint are tracked in [TEA-4].

**You learn.** What a material is, and how per-object data reaches a shader.

<a id="f-09"></a>
## F-09 — Scene format version 2

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `assets` `editor-ux` | M | [SHP-01](#shp-01), [SCN-01](#scn-01), [SCN-02](#scn-02), [SCN-03](#scn-03), [LGT-03](#lgt-03) | M5 | Open |

**Build.**

- Named values, a `version` attribute, shape parameters, lights, camera and materials.
- A loader that still reads version 1.
- Save through a temporary file and a rename.
- Add New, Open and Save As.

**You learn.** Serialization, format versioning, and atomic file writes.

<a id="f-10"></a>
## F-10 — Warnings, tests and CI

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `tooling` `code-quality` | M | [BLD-03](#bld-03) | M1 | Open |

**Build.**

- Turn on `-Wall -Wextra` (and `/W4` on MSVC) in premake and fix the 9 warnings.
- Add a `TeapotTests` console program with a plain `CHECK(condition)` macro. First tests: shape generators (triangle counts, outward normals), transform compose and decompose, scene save then load gives the same scene, path resolution.
- Then a GitHub Actions workflow that builds and runs it, a `.clang-format` file, and a Debug configuration with AddressSanitizer.

**You learn.** What can be tested without a GPU, and how a sanitizer finds lifetime bugs. It would have reported SHW-01.

<a id="f-11"></a>
## F-11 — Dependency and repository cleanup

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `tooling` | S | [BLD-01](#bld-01), [BLD-02](#bld-02), [BLD-04](#bld-04) | M1 | Open |

**Build.**

- Use matching Assimp headers and library.
- Stop tracking generated Makefiles and `imgui.ini`.
- Compile only the ImGuizmo file that is used.
- Delete the dead code listed in BLD-04.
- Remove `sudo` from the README.

**You learn.** What belongs in version control, and what an ABI mismatch is.

### B. Editor workflow

| ID | Feature | Size | Milestone | Closes | Status |
|---|---|---|---|---|---|
| [F-12](#f-12) | Viewport-aware camera | M | M2 | CAM-01, CAM-03, CAM-04, CAM-05 | Open |
| [F-13](#f-13) | Hierarchy and Inspector panels | M | M5 | EDT-02, MDL-05 | Open |
| [F-14](#f-14) | Viewport picking and selection outline | M | M5 | EDT-02 | Open |
| [F-15](#f-15) | Lights as scene objects | M | M5 | LGT-02, LGT-03, LGT-04 | Open |
| [F-16](#f-16) | Undo and redo | M–L | M5 | EDT-02 | Open |
| [F-17](#f-17) | Asset browser and import | M | M5 | — | Open |
| [F-18](#f-18) | Gizmo options | S | M5 | — | Open |
| [F-19](#f-19) | Grid, axes and a debug-draw API | S–M | M5 | — | Open |
| [F-20](#f-20) | Stats panel | S | M2 | — | Open |
| [F-21](#f-21) | Menu bar, default layout, shortcuts and screenshots | S | M5 | — | Open |

<a id="f-12"></a>
## F-12 — Viewport-aware camera

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` | M | [CAM-01](#cam-01), [CAM-03](#cam-03), [CAM-04](#cam-04), [CAM-05](#cam-05) | M2 | Open |

**Build.**

- `Camera` becomes data.
- An `OrbitController` reacts only while the Scene panel is hovered.
- Scroll moves towards the target, F frames the selection using its bounding box, Shift changes speed, the view cube writes back into the camera, and a toggle switches to orthographic.

**You learn.** Orbit camera maths (a target, a distance and two angles), bounding boxes, and perspective versus orthographic projection.

<a id="f-13"></a>
## F-13 — Hierarchy and Inspector panels

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` | M | [EDT-02](#edt-02), [MDL-05](#mdl-05) | M5 | Open |

**Build.**

- A tree of scene objects with rename, duplicate, delete and re-parent by drag.
- An inspector that edits the selected object's transform, material and light, applying changes immediately.

**You learn.** Immediate-mode UI over a data model, and tree traversal.

<a id="f-14"></a>
## F-14 — Viewport picking and selection outline

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` `rendering` | M | [EDT-02](#edt-02) | M5 | Open |

**Build.**

- The simplest picking is an id pass: draw each object with its index as the colour into an integer texture, then read the pixel under the mouse with `glReadPixels`.
- For the outline, write the selected object into the stencil buffer, then draw it again slightly enlarged where the stencil is not set.

**You learn.** Off-screen render targets, reading pixels back, and the stencil buffer.

<a id="f-15"></a>
## F-15 — Lights as scene objects

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` `rendering` | M | [LGT-02](#lgt-02), [LGT-03](#lgt-03), [LGT-04](#lgt-04) | M5 | Open |

**Build.**

- A light is a component on a scene object, and its position and direction come from the object's transform, so the gizmo moves and aims it.
- Draw an icon at its position and its cone or arrow with debug lines.
- Add and remove lights from the UI.
- Edit colour with a colour picker.

**You learn.** One transform system serving everything in the scene.

<a id="f-16"></a>
## F-16 — Undo and redo

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` | M–L | [EDT-02](#edt-02) | M5 | Open |

**Build.** Start with snapshots:

- before a change, copy the affected object's values into a list;
- undo copies them back;
- an index into the list gives redo.

A class per command is not needed at first.

**You learn.** State snapshots versus command objects, and where each stops scaling.

<a id="f-17"></a>
## F-17 — Asset browser and import

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` `assets` | M | — | M5 | Open |

**Build.**

- List the asset directory with `std::filesystem::directory_iterator`.
- Double-click or drag a model into the viewport to add it to the scene, using ImGui's drag-and-drop payloads.

**You learn.** Walking a directory tree, and passing data between UI widgets.

<a id="f-18"></a>
## F-18 — Gizmo options

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` | S | — | M5 | Open |

**Build.**

- A local/world toggle.
- Snap values editable in the UI.
- W, E, R to switch between translate, rotate and scale.

**You learn.** Local space versus world space.

<a id="f-19"></a>
## F-19 — Grid, axes and a debug-draw API

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` `rendering` | S–M | — | M5 (can move into M2) | Open |

**Build.**

- `DebugLine(a, b, colour)` appends two vertices to a CPU array.
- Once per frame the array is uploaded and drawn with `GL_LINES`, then cleared.
- The grid, world axes, light cones and bounding boxes are all just lines.

**You learn.** Dynamic vertex buffers, and how a small helper API pays for itself.

<a id="f-20"></a>
## F-20 — Stats panel

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` `performance` | S | — | M2 | Open |

**Build.**

- Keep the last few hundred frame times in a ring buffer and plot them.
- Show draw calls and triangles from the renderer.
- Measure GPU time per pass with `GL_TIME_ELAPSED` queries.

**You learn.** Measure before optimising, and the difference between CPU time and GPU time.

<a id="f-21"></a>
## F-21 — Menu bar, default layout, shortcuts and screenshots

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `editor-ux` | S | — | M5 | Open |

**Build.**

- A main menu bar.
- A default docking layout shipped with the editor.
- A shortcut table.
- A screenshot button using `glReadPixels` and `stb_image_write`.

**You learn.** Reading a framebuffer back to the CPU and writing an image file.

### C. Rendering

| ID | Feature | Size | Milestone | Closes | Status |
|---|---|---|---|---|---|
| [F-22](#f-22) | Linear workflow, HDR and tone mapping | S–M | M3 | REN-05 | Open |
| [F-23](#f-23) | Anti-aliasing | S | M3 | REN-04 | Open |
| [F-24](#f-24) | Shadows, version 2 | L | M0 (steps 1–3), M4 (steps 4–7) | SHW-01, SHW-02, SHW-03, SHW-04, SHW-05, SHW-06, LGT-01, SHD-05 | ◐ Partly done |
| [F-24b](#f-24b) | Lights in a storage buffer | M | M4 | SHD-04, SHD-05 | Open |
| [F-25](#f-25) | Normal and specular maps | S | M4 | MDL-03 | Open |
| [F-26](#f-26) | Physically based shading and image-based lighting | L | M4 | — | Open |
| [F-27](#f-27) | Skybox | S | M4 | — | Open |
| [F-28](#f-28) | Transparency | M | M4 | REN-03 | Open |
| [F-29](#f-29) | Post-processing | M–L | M6 | — | Open |
| [F-30](#f-30) | Performance pass | M | M4 | REN-06, SHD-04, SHW-06 | Open |
| [F-31](#f-31) | glTF import with hierarchy and materials | M | M6 | MDL-03 | Open |
| [F-32](#f-32) | Asynchronous asset loading | M | M6 | — | Open |

<a id="f-22"></a>
## F-22 — Linear workflow, HDR and tone mapping

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` | S–M | [REN-05](#ren-05) | M3 | Open |

**Build.**

- sRGB formats for colour textures.
- A `GL_RGBA16F` scene colour buffer.
- A final full-screen pass that applies exposure, a tone-mapping curve (start with Reinhard) and gamma.

**You learn.** Gamma, dynamic range, and the full-screen pass that all post-processing is built on.

<a id="f-23"></a>
## F-23 — Anti-aliasing

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` | S | [REN-04](#ren-04) | M3 | Open |

**Build.**

- Render into a multisampled framebuffer and resolve it with `glBlitFramebuffer` into the texture shown in the panel.
- Carry the resize order and zero-size guard from [TEA-20] into the multisampled path.

**You learn.** Multisampling and framebuffer blits.

<a id="f-24"></a>
## F-24 — Shadows, version 2

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` | L | [SHW-01](#shw-01), [SHW-02](#shw-02), [SHW-03](#shw-03), [SHW-04](#shw-04), [SHW-05](#shw-05), [SHW-06](#shw-06), [LGT-01](#lgt-01), [SHD-05](#shd-05) | M0 (steps 1–3), M4 (steps 4–7) | ◐ Partly done |

**Build, in this order.**

| Step | Work | Fixes | Status |
|---|---|---|---|
| 1 | Light camera from the light's direction | SHW-03, LGT-01 | ✅ Done |
| 2 | Fixed texture units and an explicit `shadowIndex` per light; no stored references | SHW-02, SHW-04; SHW-01 | ✅ Done: references removed in M0 step 2; fixed units and shader indices completed in M0 step 4. |
| 3 | Edge handling and slope-dependent bias | SHW-05 | Open |
| 4 | One depth texture array with a layer per light, sampled with `sampler2DArrayShadow` for hardware-filtered comparison | | Open |
| 5 | Fit the directional light's box to the scene bounds | | Open |
| 6 | Cascades for the directional light | | Open |
| 7 | Cube-map shadows for point lights | | Open |

Steps 1 to 3 belong in the "fix first" milestone. The rest can wait.

**You learn.** The whole shadow-mapping technique, in the order its problems appear.

<a id="f-24b"></a>
## F-24b — Lights in a storage buffer

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` `performance` | M | [SHD-04](#shd-04), [SHD-05](#shd-05) | M4 | Open |

**Build.**

- A `GpuLight` struct made of `vec4` fields, with matching `std430` layout in GLSL.
- One buffer upload per frame and a `lightCount` uniform.
- The shader loops over `lights[i]` and branches on a type field.

**You learn.** Buffer-backed shader data and the memory layout rules (`std140`, `std430`) that make C++ and GLSL agree.

<a id="f-25"></a>
## F-25 — Normal and specular maps

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` | S | [MDL-03](#mdl-03) | M4 | Open |

**Build.**

- Add tangent as a vertex attribute, build the tangent-space matrix in the vertex shader, and sample the normal map in the fragment shader.
- Use the specular map for the specular term.

**You learn.** Tangent space.

<a id="f-26"></a>
## F-26 — Physically based shading and image-based lighting

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` | L | — | M4 | Open |

**Build, in stages.**

1. First, direct lighting with the Cook-Torrance model using metallic and roughness maps.
2. Then the environment: load the `.hdr` (stb reads it), convert it to a cube map, compute the irradiance map, the pre-filtered specular map and the BRDF lookup texture.

The coffee cup asset already ships every map needed.

**You learn.** The microfacet model, energy conservation, and lighting from an environment.

<a id="f-27"></a>
## F-27 — Skybox

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` | S | — | M4 | Open |

**Build.** Draw a cube map as the background, last, with the depth forced to the far plane.

**You learn.** Cube maps and how depth can be used to order a background.

<a id="f-28"></a>
## F-28 — Transparency

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` | M | [REN-03](#ren-03) | M4 | Open |

**Build.**

- Enable face culling.
- Split the draw list into opaque and transparent by a material flag.
- Sort transparent objects by distance, far to near.
- Draw them with blending on and depth writing off.
- Add alpha cut-out with `discard`.

**You learn.** Why order matters for blending, and the difference between depth test and depth write.

<a id="f-29"></a>
## F-29 — Post-processing

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `rendering` | M–L | — | M6 | Open |

**Build.**

- Bloom (bright pass, then repeated blur between two buffers).
- Screen-space ambient occlusion.
- Colour grading.

Needs F-22.

**You learn.** Chaining full-screen passes, and separable filters.

<a id="f-30"></a>
## F-30 — Performance pass

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `performance` `rendering` | M | [REN-06](#ren-06), [SHD-04](#shd-04), [SHW-06](#shw-06) | M4 | Open |

**Build.**

- A bounding box per mesh, computed at load.
- Frustum culling against six planes taken from the view-projection matrix.
- Camera matrices in a uniform buffer shared by all shaders.
- A trimmed vertex layout.
- Instanced drawing for repeated meshes.

Measure with F-20 before and after each step.

**You learn.** Bounding volumes, plane extraction, uniform buffers, and instancing.

<a id="f-31"></a>
## F-31 — glTF import with hierarchy and materials

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `assets` | M | [MDL-03](#mdl-03) | M6 | Open |

**Build.** Assimp already reads glTF. The work is mapping its nodes to scene objects with parents, and its material fields to `Material`.

**You learn.** How a real scene format is structured.

<a id="f-32"></a>
## F-32 — Asynchronous asset loading

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `assets` `performance` | M | — | M6 | Open |

**Build.**

- A worker `std::thread` decodes images and models into CPU memory and pushes results onto a queue guarded by a mutex.
- The main thread takes finished items and uploads them to GL.
- A placeholder is shown until then.

**You learn.** Why GL calls must stay on the context's thread, and a first small use of threads. Leave this until last.

### D. Signature features

| ID | Feature | Size | Milestone | Closes | Status |
|---|---|---|---|---|---|
| [F-33](#f-33) | Render debug views | M | M2 | LGT-05 | Open |
| [F-34](#f-34) | Shader hot reload and uniform inspector | M | M2 | SHD-01, SHD-02 | Open |
| [F-35](#f-35) | Parametric primitives and the Utah teapot | M | M6 | SHP-01, SHP-02, SHP-03, SHP-04 | Open |
| [F-36](#f-36) | Examples and a first-app guide | M | M6 | — | Open |
| [F-37](#f-37) | Architecture documentation | S–M | M6 | — | Open |

<a id="f-33"></a>
## F-33 — Render debug views

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `identity` `rendering` `editor-ux` | M | [LGT-05](#lgt-05) | M2 | Open |

**Build.**

- A `debugView` uniform and a `switch` at the end of the fragment shader: albedo, normal, depth, UV, light-space depth, shadow factor.
- Wireframe with `glPolygonMode`.
- Overdraw with additive blending.
- Turn the Shadow Map Debug window into a general texture viewer for any render target.

**You learn.** Looking at intermediate values is the fastest way to debug a shader.

<a id="f-34"></a>
## F-34 — Shader hot reload and uniform inspector

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `identity` `rendering` `editor-ux` | M | [SHD-01](#shd-01), [SHD-02](#shd-02) | M2 | Open |

**Build.**

- Store each shader file's last-write time and compare it a few times per second.
- On change, recompile. On failure, keep the old program and show the compiler log in a panel.
- For the inspector, `glGetActiveUniform` lists every uniform's name and type; show a slider or colour picker for each.

**You learn.** The life cycle of a shader program, and asking GL to describe a program.

<a id="f-35"></a>
## F-35 — Parametric primitives and the Utah teapot

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `identity` `assets` | M | [SHP-01](#shp-01), [SHP-02](#shp-02), [SHP-03](#shp-03), [SHP-04](#shp-04) | M6 | Open |

**Build.**

- Plain `Make…` functions.
- Inspector sliders regenerate the mesh when a parameter changes.
- UVs, and a choice of flat or smooth normals.
- New shapes: cone, torus, capsule, quad.
- Finally the teapot itself, generated from the public Newell patch data by evaluating its Bézier patches into triangles.

**You learn.** Parametric surfaces, Bézier patches, and normals from derivatives.

<a id="f-36"></a>
## F-36 — Examples and a first-app guide

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `identity` `docs` | M | — | M6 | Open |

**Build.**

- Several small sample programs, each showing one thing: a single triangle, lighting, shadows, a custom shader, rendering to an image without a window.
- A guide that walks through creating a new application with the library.

**You learn.** Writing an example is the best test of whether an API is usable.

<a id="f-37"></a>
## F-37 — Architecture documentation

| Labels | Size | Closes | Milestone | Status |
|---|---|---|---|---|
| `docs` | S–M | — | M6 | Open |

**Build.** A short overview: the frame as a diagram of passes, who owns what, and how to add a pass or a primitive.

**You learn.** Explaining a design exposes what is still unclear in it.

---

## 6. Suggested order

The order follows the engine's character: stabilise, lay foundations, then make the renderer visible early so that every later rendering step can be inspected.

| Milestone | Contents | Result | Status |
|---|---|---|---|
| **M0 Stabilise** | The [fix-first](#fix-first) list in section 1. This includes steps 1 to 3 of [F-24](#f-24). | Shadows and lights are correct, there is no undefined behaviour in normal use, and save/load is faithful. | 🔄 In progress: 5 of 9 steps done |
| **M1 Foundations** | [F-00](#f-00), [F-01](#f-01), [F-02](#f-02), [F-03](#f-03), [F-04](#f-04), [F-10](#f-10), [F-11](#f-11) | Time, input, logging and ownership are solid; the build is clean and tested. | Not started |
| **M2 First signature features** | [F-34](#f-34), [F-33](#f-33), [F-20](#f-20), [F-12](#f-12) | Shaders reload live, intermediate values can be viewed, frame cost is measured, and the camera is comfortable. | Not started |
| **M3 Render structure** | [F-05](#f-05), [F-08](#f-08), [F-22](#f-22), [F-23](#f-23) | One renderer with explicit passes, real materials, correct colour, smooth edges. | Not started |
| **M4 Rendering quality** | [F-24](#f-24) (steps 4 to 7), [F-24b](#f-24b), [F-25](#f-25), [F-26](#f-26), [F-27](#f-27), [F-28](#f-28), [F-30](#f-30) | Many lights, robust shadows, normal maps, physically based shading. | Not started |
| **M5 Scene and editor** | [F-06](#f-06), [F-09](#f-09), [F-13](#f-13), [F-14](#f-14), [F-15](#f-15), [F-16](#f-16), [F-17](#f-17), [F-18](#f-18), [F-19](#f-19), [F-21](#f-21), [F-07](#f-07) | A real scene with hierarchy, a full editing workflow, engine and editor separated. | Not started |
| **M6 Reach** | [F-29](#f-29), [F-31](#f-31), [F-32](#f-32), [F-35](#f-35), [F-36](#f-36), [F-37](#f-37) | Post-processing, glTF, the teapot primitive, examples and documentation. | Not started |

F-19 (debug lines) is cheap and can move into M2 if light cones and bounding boxes would help earlier.

---

## 7. Decisions

### Taken

| Decision | Detail |
|---|---|
| **Character: inspectable renderer.** | Rendering quality and the tools that expose it come first. Editor work is prioritised where it serves inspection. |
| **OpenGL baseline: 4.5 / 4.6 core** on Windows and Linux. | The roadmap may rely on debug output, direct state access, compute shaders and shader storage buffers. macOS is out of scope, because it stops at OpenGL 4.1. |
| **Learning project, fundamentals first.** | See the guiding principles in section 4. |

### Still open

| Question | Options |
|---|---|
| **Event design** ([EVT-02](#evt-02)) | Keep the `Event<TData>` template and add what is missing, or replace it with a plain per-frame event queue. Decide before F-02 builds on it. |
| **Assimp** ([BLD-01](#bld-01)) | System headers on Linux as a quick fix, or build from source on both platforms. |
| **Premake binaries** ([BLD-02](#bld-02)) | Keep them in the repository on purpose, or document the required version and remove them. |

### Parked

These sit outside the chosen character and are not planned:

- physics
- scripting
- audio
- skeletal animation
- particles
- text and 2D rendering
- a play mode
- macOS support
- a Vulkan backend
