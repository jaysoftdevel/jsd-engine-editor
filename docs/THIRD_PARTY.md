# Bundled source dependencies

| Component | Pinned source | License / purpose |
| --- | --- | --- |
| Dear ImGui | ocornut/imgui, v1.91.9b-docking | MIT; docking, inspector, hierarchy, dialogs, timeline and UI GL backend |
| ImGuizmo | CedricGuillemet/ImGuizmo, 1.83 | MIT; 3D transform handles |
| nlohmann/json | nlohmann/json, v3.11.3 | MIT; project and glTF serialization |
| JSD engine | neighboring source/SDK | engine license; rendering, asset decoding, physics, SDL platform |

Upstream references: https://github.com/ocornut/imgui/tree/v1.91.9b-docking,
https://github.com/CedricGuillemet/ImGuizmo/tree/1.83,
https://github.com/nlohmann/json/tree/v3.11.3.

Complete license texts accompany these source files. The only ImGuizmo compatibility change replaces its obsolete `CaptureMouseFromApp()` calls with `SetNextFrameWantCaptureMouse(true)` for ImGui 1.91. Source files may have a normalized final newline. No dependency is fetched during a build. The engine continues to compile its bundled SDL/Jolt/cgltf/stb/SMAA and retains their original notices. ImGui includes its own default embedded font and stb headers; no proprietary font is bundled.
