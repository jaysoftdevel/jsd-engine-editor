# JSD Studio 1.3.2

A standalone native C++ 3D object/scene editor. Put `jsd-engine-editor` next to `3d-engine` (or `jsd-game-engine`). It links the engine for preview rendering, asset decoding and SI rigid-body simulation; the editor is a separate project, not an engine example or a web application.

```text
workspace/
  3d-engine/
  jsd-engine-editor/
```

From `jsd-engine-editor`:

```bash
../3d-engine/install_deps.sh  # compiler, CMake and desktop GL/window dependencies, if needed
./build.sh release
./run.sh
./test.sh
```

JSD Studio 1.3.2 requires JSD Game Engine 0.5.59. All editor/engine/SDL/Jolt/UI dependencies are bundled source; builds do not fetch packages from the internet. Desktop Linux requires an OpenGL 3.3+ driver. `JSD_HEADLESS_ONLY=ON` enables software EGL validation where desktop development headers are unavailable; it is not the normal desktop build.

`JSD_ENGINE_SOURCE_DIR` selects another source path. An existing **rebuilt** engine SDK can be used with `./build.sh release -DJSD_EDITOR_USE_INSTALLED_ENGINE=ON -DCMAKE_PREFIX_PATH=/path/to/engine-sdk`. The default builds the sibling engine directly in the editor's build tree. Build/run from arbitrary working directories is supported. `./build.sh clean` removes editor outputs and keeps source and authored projects. CMake 3.21+, a C++20 compiler and the engine's existing platform dependencies are required.

On Windows, a Visual Studio x64 build uses the same engine source. Run `build.bat Release "-DJSD_ENGINE_SOURCE_DIR=D:/Projects/3d-engine"`. The editor executable and its matching engine and SDL DLLs are staged under `build/win/Release`. The workspace updater also sets the explicitly selected game folder for **File → Open Apex Relay car**.

## Apex Relay car projects

With the game and editor in the same parent folder, choose **File → Open Apex Relay car**.
Save the opened project in place to see its mesh, material, transform and visibility edits
in the running game. The game also reads projects from its packaged `assets/cars` folder
when the source folder is absent.

## Preferences and camera navigation

Open **Edit > Preferences...** to set UI scale (75–200%) and camera pan sensitivity. Text and controls resize live; **Save preferences** persists the settings, while **Cancel** restores the previous values. Right-drag the 3D viewport to move the camera; middle drag or Alt-left drag orbits, and the wheel zooms. These controls also work in the terrain workspace. Navigating from scene-camera preview switches to a free camera and leaves the authored camera unchanged. [Details](docs/PREFERENCES_AND_NAVIGATION.md).

## Showcase and terrain

Open **File > Open engine showcase** or `../3d-engine/projects/sundog/sundog.jsdproject`. Every recorded showcase element is editable, including source mesh parts, effects, HUD, audio, lights and mission/camera tracks. **Terrain tools** opens the dedicated terrain workspace for sculpting, smoothing, flattening, tint painting and heightmap import/export. [Usage and limitations](docs/PROJECTS.md).

## Workspace

- Dockable scene hierarchy, asset browser, 3D viewport, inspector, scene settings and timeline. Layout is retained under the user's configuration folder. View → Reset workspace restores it.
- Add boxes, beveled boxes, spheres, cylinders, cones, tori and planes; point/spot lights, cameras and empty hierarchy nodes. Search, multi-select, duplicate, rename, hide, lock and delete objects. Drag a hierarchy row onto another to parent it; drop on the hierarchy's empty area to detach. Parenting preserves world pose and rejects cycles/shear.
- Move/rotate/scale gizmos with local/world mode and snapping. Precise transform fields use metres and degrees. Apply scale bakes it into the editable mesh.
- Vertex, edge and polygon selection; region extrusion, inset, conforming subdivision, mirror, face deletion/winding, welding and smooth/flat shading. Modifier subdivision/mirror can be previewed and applied. UV projection and a draggable UV canvas are included. Geometry edits and property gestures have undo/redo.
- Per-face PBR material assignment: color, roughness, metalness, clearcoat, emission, transparency, normal scale and double-sided surfaces. Load base color, normal, packed ORM and emissive textures, or drag images from the asset browser. Triplanar preview and texture tiling are available. Missing project images show a magenta placeholder; reload texture files after external edits.
- Transform keys with step/linear/smooth interpolation, timeline scrubbing, frame stepping and playback speed/loop controls. Spin, oscillation and orbit behaviors use SI timing. Gizmo auto-key is available in Motion. `I` records the authored transform at the playhead; “Load playhead pose for editing” copies a sampled pose into the authored fields.
- Engine physics preview: static, swept kinematic and dynamic bodies, primitive collision proxies, mass/density, damping, friction, restitution, initial velocities, gravity and CCD. Bake selected bodies into transform keys. Playback is separate from the authored scene; stopping/resetting the preview does not change geometry or transforms.
- Native shaded/solid/wireframe preview with selection outlines and motion paths. **Quality** selects Minimal, Low, Medium, High or Max engine presets. **Complexity** caps evaluated subdivision at zero, one or all authored levels. Exports always evaluate the full stack. Geometry/effect statistics show the actual rendered work. The first visible scene camera can replace the orbit camera; camera lenses support physical DoF/shutter/exposure through the engine.

## Files and interchange

Save `.jsdproject` projects to retain editable polygons, hierarchy, PBR materials, motion settings/keys, camera/light settings and physical properties. Editable geometry is embedded; shared meshes and captured motion use bundled native asset files. Save copies referenced textures to a neighboring `<project>.assets` directory and writes relative references, so move that directory together with the project. Project writes use a temporary file and rename. Use File → Save/Save as; asterisk marks unsaved edits. File dialogs confirm replacing a file or discarding edits.

Import **OBJ + MTL**, **glTF 2.0** or **GLB** from File → Import, the asset browser or OS file drop. Export the scene or selected objects to the same formats. OBJ exports accompanying MTL/PNG assets and world-space geometry. glTF/GLB retain hierarchy, PBR textures, point/spot lights, cameras and transform animation; procedural movement is sampled at the scene's export FPS. glTF is self-contained with embedded buffers/images; GLB uses binary buffers. Render a preview to PNG or PPM from File → Capture preview.

Projects retain editor-only physics, procedural behaviors and modifiers. Model interchange exports their evaluated geometry/transform animation; bake physics before exporting solver movement. OBJ has no animation/light/camera representation. Import assumes metres/Y up; use object scale and Apply scale to convert differently scaled models. Existing source models are never overwritten by import.

## Controls

| Control | Action |
| --- | --- |
| Middle drag / Alt-left drag | Orbit |
| Right drag / Shift-middle drag | Pan camera |
| Wheel | Dolly/zoom |
| Left click / Ctrl-click | Select / extend selection |
| W / E / S | Move / rotate / scale gizmo |
| F | Frame selection |
| Tab; 1 / 2 / 3 | Toggle mesh edit; vertex / edge / face |
| Space | Play/pause while viewport is focused |
| I | Insert authored transform key |
| Ctrl+D; Delete | Duplicate; delete |
| Ctrl+Z / Ctrl+Shift+Z | Undo / redo |
| Ctrl+S / Ctrl+Shift+S / Ctrl+O | Save / Save as / Open |

Keyboard shortcuts are suspended during text entry. `Ctrl` also enables gizmo snapping temporarily. Property fields support numeric entry and clipboard operations. Component overlays are intentionally x-ray; the gizmo edits the base topology. Use no subdivision in the preview when selecting base faces, or apply the stack first.

## Scope and limits

This is an engine-focused polygon/object editor with working modeling, material, animation and preview tools. It does not reproduce Blender/3ds Max's entire feature set: no character sculpting, rig/skin authoring, CAD booleans, FBX/3DS/Draco, path-traced final renderer or video encoder. Skeletal glTF is baked at bind pose on import with a warning; non-skeletal node animation imports the first clip. Export samples editor motion; the project preserves original step/smooth key settings. Conforming subdivision retains the shape; it is not a Catmull-Clark surface modifier. Triplanar projection is an engine preview mapping; standard model export uses explicit UVs, so project UVs before exporting textured models. An additive material exports as standard alpha blend. Unsupported source extensions and texture transforms may require conversion in another model tool.

Preview physics uses fitted primitive proxies, not polygon collision meshes; static/kinematic/dynamic settings mirror the engine layer. Changing scale during a physics run does not resize its collider; restart preview after changing authored geometry/scale. Complex nonuniform parent transforms that require shear are rejected. Local lights use the engine's physical falloff; they do not add local shadow maps. Mirror/subdivision evaluation is bounded to keep modeling responsive. Edge IDs support up to 65,535 base vertices; vertex/face selection supports larger meshes. Default limits are 10,000 objects, eight million unique editable scene vertices and three subdivision levels; an individual evaluated mesh can reach its safety budget earlier. Large documents require more memory for undo (bounded to 64 snapshots/64 MiB plus the current gesture).

See [validation](docs/VALIDATION.json), [architecture](docs/ARCHITECTURE.md) and [dependencies](docs/THIRD_PARTY.md). Linux validation uses Mesa software GL.

## CLI / repeatable checks

```bash
./run.sh --project scene.jsdproject
./run.sh --offscreen --frames 3 --width 1600 --height 1000 --capture editor.png --validate
./run.sh --offscreen --self-test --frames 3 --report results.json
./run.sh --project scene.jsdproject --offscreen --time 2 --quality max --complexity 2 --frames 2
```

Use `--save path.jsdproject` / `--export model.glb` for a reproducible export of a loaded project. `--help` lists all flags. CPU-only editor tests and the native UI/engine preview smoke check are registered with CTest.
