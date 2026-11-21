# Showcase projects and terrain workspace

Keep `jsd-editor/` next to `3d-engine/` or `jsd-game-engine/`; they are separate source/build projects. Build the editor normally after applying the combined update. Rebuild any installed engine SDK before using it with this editor.

Open **File > Open engine showcase**, or open `../3d-engine/projects/sundog/sundog.jsdproject`. The hierarchy contains the outpost, landscape instances, rover with wheel/rim and source mesh parts, mission actors, seven particle emitters, lights, audio, screen overlays, cameras and collision proxies. Expand groups or search; select meshes in the viewport. Inspector tabs edit geometry, materials/UVs, motion, physics, optics and components. Advanced component JSON retains and exposes recorded property/visibility tracks. Editing camera FOV, light color/intensity or emitter velocity offsets its recorded track; assigning a new material replaces an object's material-switch track.

Use **Save As** for a personal variant. Save `.jsdproject` and keep the neighboring `.assets` directory with it. Assets, HDR, sound, textures, mesh libraries, motion clips and attribution files are bundled by the engine. Both converted examples (`materials-and-motion.jsdproject`, `physics-sandbox.jsdproject`) use this format. The legacy scene reader is retained.

Turn on **Terrain tools** in the viewport or **View > Terrain workspace**. This pauses playback, switches from the mission camera to an overhead orbit view and initially isolates terrain. The **Terrain editor** dock tab supplies:

- Flat, waves or original SUNDOG base terrain, relief gain and elevation.
- SI width/depth/origin, material assignment and resampled grid resolution (17–1025).
- Raise/lower, smooth, flatten to a world height, paint tint and restore-base brushes with radius/strength.
- A heightmap canvas and direct 3D brushing; one mouse stroke is one undo step.
- Lossless float/tint `.jsdterrain` import/export and normalized 8-bit PNG heightmaps with explicit minimum/maximum heights.

Drag the Terrain editor tab out or enlarge its dock for more map/tool space. Middle-drag or Alt-left orbits, Shift-middle pans and wheel zooms. Uncheck Terrain only to sculpt while viewing objects. Restore Camera to inspect changes from the mission camera. Terrain painting multiplies the assigned PBR surface color; use materials for surface textures. Rigid-body collision proxies remain separate from sculpted terrain; the current preview solver does not generate a heightfield collider.

HUD, FX and Audio preview toggles let you inspect the complete scene. Quality selects the engine's five presets; Complexity caps subdivision. Stop/reset restores the playhead without altering authored data. The delivered showcase uses recorded mission/physics tracks, so editing a landscape does not automatically retarget its rover animation.

Run saved projects from the engine with `./run-project.sh --project path/to/project.jsdproject`. The player uses the same document, terrain and renderer code as the editor. See the engine's `docs/JSDPROJECT.md` for the format and regeneration command.

The 160-second showcase extension includes a **Mountain cave / Deep Refinery** hierarchy group. Scrub to 80 s for the hall, 92 s for machinery, 116 s for the extraction face, and 136 s for departure. Camera and machine tracks remain editable. Interior lighting adaptation is stored in the environment property tracks, with chapters in project metadata. Rebuild the sibling engine (or installed SDK) so the editor uses the extended runtime.
