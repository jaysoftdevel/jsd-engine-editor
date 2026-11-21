# Preferences and viewport camera

Open **Edit > Preferences...**.

- **UI scale:** 75–200%, with 100/125/150/175/200% presets. Text is rebuilt at the selected size and display density; control dimensions and spacing scale together. Changes appear immediately. The Preferences window keeps its save/cancel buttons visible on smaller displays.
- **Pan sensitivity:** 0.1–4 times the default camera movement rate.
- **Save preferences:** persist the active values and close the window.
- **Cancel** or the window close button: restore the values from before opening Preferences.
- **Reset defaults:** preview the default values; save to retain them or cancel to revert.

Desktop settings are stored in `$XDG_CONFIG_HOME/jsd-editor/preferences.json`,
or `~/.config/jsd-editor/preferences.json`. The existing layout.ini location is
retained. Preferences are separate from scene/project files and undo history.
Malformed or unsupported settings fall back to defaults without being overwritten.

| Mouse gesture in the 3D viewport | Action |
| --- | --- |
| Right drag | Pan camera position and focus point together |
| Middle drag or Alt+left drag | Orbit around the focus point |
| Shift+middle or Shift+Alt+left drag | Pan camera |
| Wheel | Zoom |

A drag must start inside the rendered viewport, and stays captured until the
button is released even if the pointer leaves it. Losing window focus cancels
the drag. Toolbars, dialogs and property fields retain their own mouse input.
Pan speed accounts for camera distance, field of view and viewport height.

Camera navigation also works in the terrain workspace and does not sculpt or
move scene objects. Starting navigation while **Camera** preview is enabled
adopts the current view and switches to the free viewport camera. Enable
**Camera** again to return to the authored scene camera/animation.

For repeatable offscreen runs, `--ui-scale 1.5` sets a session override,
`--preferences` opens the window, and `--preferences-file /path/preferences.json`
selects a test/settings file. Offscreen mode otherwise does not read or write
the user's preferences. Session overrides are saved only by Save preferences.
