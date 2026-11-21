# Shared project core (1.1)

Document, mesh tools, model interchange, portable asset storage, terrain and preview simulation now live in the engine under `jsd::project`. `studio-core` is an interface target linking the engine; studio headers retain source aliases for existing editor code. Both editor preview and standalone engine project player call `ProjectRenderer`. ImGui and the terrain editing UI remain exclusively in the editor.

# Editor / engine boundary

`jsd-editor` is a sibling CMake project. `studio-core` owns authoring data, polygon tools, project persistence, interchange and preview simulation. `jsd-editor` adds a Dear ImGui docking interface and ImGuizmo transforms. It links public `JSD::GameEngine`; no game/showcase implementation is copied into the editor.

`Document` holds stable object IDs, hierarchy, SI transforms, polygon vertices/faces/material slots, behaviors/keys, lights, cameras and body settings. Preview evaluates a separate pose map. The engine creates GPU meshes/materials, renders its own full post-processing pipeline and simulates rigid bodies. The authoring document is not a save of transient solver state. Undo records document snapshots per gesture/action and clears redo after a new edit.

`Context::outputFramebuffer` is a new optional engine callback. With it set, the engine's final output and readback restoration target an application-owned FBO. Existing window/offscreen users leave it empty and retain output FBO zero. The editor owns a resizable RGBA preview texture, embeds it in the docked viewport and renders the UI afterward in the same GL context. There is no per-frame CPU image copy and no second rendering implementation. Buffer dimensions follow the preview panel; its quality selector calls the engine's existing preset API.

The output target must be complete, live for the renderer's lifetime and resident in the same GL context. All engine/editor GL calls run on the main thread. SDL routes native events to ImGui; text, clipboard, mouse wheel, file drop and focus are handled explicitly. Dear ImGui and ImGuizmo do not replace the scene renderer.

OBJ uses indexed editable polygon import, relative material resources and triangulated export. glTF/GLB are decoded with the engine asset pipeline and exported with standard PBR data and sampled transform channels. PNG writes use a small standard lossless RGBA encoder (uncompressed DEFLATE); no binary image-writing dependency is required. Project textures are copied on save; embedded model images are decoded into a temporary import cache until saved into the project bundle.

Physics proxies derive from evaluated bounds and scale. Preview samples controller movement and resolves physical poses through the engine; nonphysical descendants follow a physically moved parent. Bake converts these world poses back to local transform keys. The collider fit and rigid-body limitations are described in README.md and the engine's PHYSICS.md.
