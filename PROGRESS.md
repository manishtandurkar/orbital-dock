# Progress log (context for future Claude sessions)

This file records what has been built so far and what is left. Keep it updated at the end of each work session. `CLAUDE.md` imports it, so a new Claude Code session loads it automatically.

## Plan

Six milestones, each committed and pushed on branch `feature/core-gameplay`:

1. Engine skeleton (CMake, window, input, timer, state machine, shader, mesh, camera)
2. Models and lighting (Assimp OBJ loading, textures, Blinn-Phong with sun + point lights, skybox, scene graph)
3. Flight, debris, collision (pod thrusters, debris field, sphere/AABB collision, chase camera with shake)
4. Station and docking (rotating station hierarchy, articulating arm, docking tolerance check with hold timer, reparent on dock)
5. EVA and mission flow (first-person hull walk, hold-E repair, life-support timer, win/lose)
6. HUD, audio, polish (ImGui menus and HUD, miniaudio sound events, README)

## Decisions made

- 3D models live in `blender/orbital_dock.blend` (one scene per model) and are exported to OBJ + MTL in `assets/models` with `tools/blender/export_models.py`. Keep the same file names so no code changes are needed. The first placeholders came from a throwaway script; the realistic models that replaced them are built by `tools/blender/build_models.py` (helpers in `model_lib.py`, textures from `make_textures.py`). Rebuilding a model from the script discards hand edits made to it in Blender.
- No CI. Only Linux (Xvfb + Mesa) builds were verified by Claude; macOS and Windows must be checked by the team.
- Third-party code: GLAD (GL 3.3 core, generated with glad 0.1.36, `--no-loader`, loaded via `glfwGetProcAddress`), stb_image and miniaudio 0.11.21 are vendored in `third_party/` with tiny `.c` implementation units. GLFW 3.4, GLM 1.0.1, Assimp 5.4.3 (OBJ importer only) and Dear ImGui 1.91.5 come from `FetchContent`.
- `src/platform/ExecutablePath.cpp` is the only file with OS-specific code. `core/Assets` resolves `assets/...` next to the executable (falls back to the working directory).
- Private members use a trailing underscore (`window_`).

## Status

### Done (verified on Linux under Xvfb, full mission playable end to end)
- M1 engine skeleton: `Window`, `Input` (polled state + GLFW key callback latch so quick taps register), `Timer`, `GameStateMachine`, `Shader`, `Mesh`, `Camera`, `gldebug::checkErrors`.
- M2 rendering: Assimp `Model` + `ModelLibrary`, `Texture`, `Cubemap` starfield skybox, Blinn-Phong (`assets/shaders/blinn_phong.*`) with 1 sun + up to 8 point lights (tone mapping now lives in the post-process pass), `DebugLines`, `SceneNode` hierarchy with reparenting.
- M3 flight: `Pod` thrusters (W/S, A/D yaw, Q/E roll, R/F up/down, mouse pitch/yaw, Space brake), `DebrisField` (72 pieces, drifting/tumbling/despawned, a "hunter" piece aimed at the pod every 7 s), `CollisionResolver` (sphere-sphere, sphere-AABB in each station part's local space, impulse response, hull damage), `ChaseCamera` with screen shake and V toggles cockpit view.
- M4 docking: `Station` spins about Z at 3 deg/s; docking arm folds out (-75 deg to 0) when the docking zone (90 m) is entered; `DockingCheck` (distance 1.5 m, rel speed 1.2 m/s, alignment 10 deg, roll 15 deg, hold 1 s). The docking port is despun (counter-rotates against the station spin, `Station::holdPortSteady`), so it always points the same way and needs no roll matching. On lock the pod is reparented under the port node and 4 clamps close.
- M5 EVA: `EvaController` first-person walk on the deck on top of the hub (station-local, so it rotates with the station), hold E for 2 s at the damaged panel, 120 s life support (`Mission`). Win/Lose screens.
- M6 (partial): ImGui `Hud`, `Menu` (main, pause, end), `AudioEngine` (miniaudio, 8 placeholder WAVs in `assets/audio`, disables itself without a device).
- Particles (`render/ParticleSystem`, additive point sprites): impact sparks, damaged-panel sparks, repair-arc sparks, engine exhaust, docking puff.
- README.md with build steps, controls and lab-requirement mapping.
- Debug: F1 overlay (FPS, collision wireframes); F2 while F1 is on jumps the pod 20 m in front of the port, aligned, for testing/demo rehearsal.

### Realistic models (done)
- All 19 game models replaced (planet unchanged), modelled after real hardware: ISS-style hub (MLI blankets, cupola, radiators, handrails, cable trays, grapple fixtures, spoke collars, arm hinge lugs, aft service module with S-band dish), ISS-style solar wings (mast truss, segmented cell blankets, gold back), 24-module habitat ring with windows and truss-lined spokes, MLI docking tunnel arm, docking port (capture ring, 3 guide petals, drogue, latches, guide lights, cross target), hook clamps, Soyuz-style pod (probe, APAS ring the clamps close around, orbital/descent/service modules, RCS quads, nav lights red port/green starboard, main engine + verniers), EVA deck (truss underframe, grating, guard rails, foot restraint, avionics bulkhead with repair bay), MMOD hull panels, ORU repair panel (fixed and MMOD-damaged with torn petals and sparking wires), EVA floodlight, caged beacon, pistol-grip tool, debris (truss, torn solar panel, wrapped tank, cratered rocks).
- New textures in `assets/textures`: `mli_blanket`, `solar_array`, `radiator`, `gold_foil`; unused `hull_panel.png` and `solar_cells.png` removed.
- Constraints kept: hub/deck/arm/port/clamp pivots and positions from `Station.cpp`, pod docking geometry (probe tip in the drogue at 4.4 m), cockpit eye and nozzle offsets, debris collision radius (bounding-box corner distance) identical to before. New AABB colliders in `Station.cpp` for the aft service module and the two radiators.
- About 88k triangles for all 20 models (ring 31k, hub 14k, pod 7k).
- Verified: export round trip, bounds per model, game loads all models on macOS; assembled-scene renders in Blender (station, docked pod with closed clamps, EVA eye view). Not yet seen running in the game by a person.

### Realism and demo pass (done)
- HDR rendering into a 4x MSAA RGBA16F target, bloom, ACES tone mapping, vignette (`render/PostProcess`).
- Sun shadow mapping, 2048 depth map with 3x3 hardware PCF (`render/ShadowMap`), focused on the camera's view, the EVA deck or the station.
- Earth-like planet with atmosphere rim, HDR sun disc, blue earthshine fill light, darker ambient.
- Smooth textured asteroids; particles for sparks, exhaust, docking puff and the pod explosion.
- Shift fine thrust, station marker/off-screen arrow, TOO FAST warning, soft-capture docking port (contacts under 2 m/s are absorbed).
- Mission area boundary (warning at 550 m, fail at 800 m). Esc no longer quits from the main menu.
- F3 stereo, F11 fullscreen, F4 simulated hit (debug), scene graph panel in F1 overlay.
- State transitions are printed to stdout (`State: Docking -> EVA`) for scripted testing.
- `media/orbital_dock_playthrough.mp4`: old silent recording of menu, flight and docking with the placeholder models.

### Demo mode and video (done)
- `--demo` runs an autopilot (`core/DemoDirector`) that plays a full mission through scripted keyboard/mouse input (`Input::setScriptedFrame`), with cinematic camera shots (station reveal, docking close-up) and lower-third captions (`ui/DemoCaption`). Flight guidance is a thrust-vector controller on the station's spin axis (`Station::approachTargetWorld`), so it works while the arm is still folded.
- `--record-demo <dir>` adds a fixed 60 fps clock (`Timer::useFixedStep`), frame capture (`core/FrameRecorder`, raw RGB into a named pipe) and offline audio (`AudioEngine(true)`, miniaudio with no device). `tools/record_demo.sh` drives ffmpeg. The run is deterministic.
- `media/orbital_dock_demo.mp4`: 83 s, 2560x1440, 60 fps, H.264 + AAC, about 90 MB (the 110 MB recording re-encoded once at CRF 18, SSIM 0.997 against the original, to fit under GitHub's 100 MB file limit). New recordings come out near 110 MB, so re-encode them the same way before committing.

### End-to-end test results (Linux, Xvfb, real keyboard/mouse via xdotool)
- Menu, Controls toggle, Start, pause/resume, Restart, Main Menu, Quit: pass.
- Flight with debris impacts, damage, shake, proximity warnings: pass.
- Docking via fine thrust and via soft capture at 1.4 m/s, clamps, EVA transition: pass.
- EVA walk, hold-E repair, win screen, Fly Again (pod un-parented from port): pass.
- Lose by hull destroyed (explosion), by life support, by leaving mission area: pass.
- Stereo in flight and EVA, fullscreen toggle: pass.

### Not yet done / next
- macOS: compiles and launches (Apple clang 21, CMake 4.4, branch `fix/macos-build`). The fix: Assimp's bundled zlib fails to compile against the new macOS SDK (`fdopen` macro clash in `zutil.h`), so on Apple `ASSIMP_BUILD_ZLIB` is OFF and the system zlib is used. The full checklist below (gameplay, sound, FPS) still needs a manual run on the Mac.
- Windows: builds and runs on the Windows laptop (tested by a teammate on their laptop, 2026-11-09).
- Difficulty eased 2026-11-09 after a Mac playtest felt too hard: docking tolerance 2.5 m, 2.0 m/s, 20 deg align, 30 deg roll, 0.5 s hold; soft capture under 3 m/s; max impact damage 12; 48 debris, hunter every 15 s; 120 s life support; 2 s repair, interact reach 3.5 m and 50 deg cone. Autopilot `--demo` still wins. Optional: re-record the demo video including EVA and the win screen.
- 2026-11-28: teammate's `enhancements` branch merged into `main` (487e3ed): F1 graphics-pipeline toggles, F3 cycles Off / VR side-by-side / red-cyan anaglyph, 250 m HUD radar, debrief docking speed and pilot rating, number keys 1-5 alias F1-F4/F11. Docking port made despun so it no longer rotates. Docking made much easier with auto-capture: within 35 m in front of the deployed port and facing it within 70 deg, `Game::guidePodIntoPort` takes over (player thrust ignored), blends the pod's velocity smoothly into a guided glide (centre on the axis, slow down near the port) and turns it to the docked orientation. The HUD nav marker now points at an APPROACH gate 25 m out on the port axis instead of the station, because a recorded playtest showed players flying at the station from the wrong side and overshooting.

- 2026-11-28 level system (not yet tested by a person; autopilot won levels 1-5 before the last Pod tweak, then testing was stopped at the user's request): `gameplay/LevelConfig.h` (5 levels: Training Run, Routine Repair, Debris Storm, Night Side, Manual Dock), level select with unlocks and best grade saved in `progress.txt` next to the exe (`core/LevelProgress`), Next Level button, tutorial prompts (`Game::tutorialPrompt`), up to 3 repair panels (`Station::setRepairPanelCount`, `EvaController` targets nearest unrepaired), per-level debris (`DebrisField::configure`, pool of 96 nodes), station spin, life support, night lighting (`Station::setPowerFailing`), fuel (`Pod::setFuelCapacity`). S brakes while moving forward; Shift+S is a gentle reverse. HUD: speed colours, brake hint, fuel bar, panels counter, docking computer AUTO/OFFLINE. `--level N` starts the demo or game on level N.

### Notes
- An old remote branch `claude/magical-cannon-9rcwph` points at the same commit; it could not be deleted from the cloud session and can be deleted on GitHub.

## Testing on your own laptops (start here)

### 1. Get the code
```
git clone https://github.com/manishtandurkar/orbital-dock.git
cd orbital-dock
git checkout feature/core-gameplay
```
The first configure downloads GLFW, GLM, Assimp and ImGui, so it needs internet. Building Assimp takes a few minutes the first time only.

### 2. macOS
Install the Xcode command line tools (`xcode-select --install`) and CMake (`brew install cmake`). Then:
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/orbital_dock
```

### 3. Windows
Install Visual Studio 2022 with the "Desktop development with C++" workload (it includes CMake). In a "Developer PowerShell for VS 2022":
```
cmake -S . -B build
cmake --build build --config Release
build\Release\orbital_dock.exe
```

### 4. What to check (same list on both laptops)
1. Window opens, main menu shows the station, planet and stars. Controls button expands the list.
2. Start Mission: fly with W, mouse look, A/D, Q/E, R/F, Space brake, V cockpit view. Debris hits shake the screen and cost hull. Sound plays (thrusters, impacts, ambient hum).
3. Follow the APPROACH marker; inside 90 m the arm unfolds and the docking computer appears. Line up and push in gently with Shift + W. Shortcut for rehearsals: F1 then F2 jumps to the approach.
4. Clamps lock, then EVA: walk with WASD to the sparking panel, hold E for 2 s. Mission Complete screen.
5. Lose paths: F1 then F4 four times (hull destroyed), wait out the 120 s oxygen in EVA, or fly more than 800 m away.
6. Esc pause menu: Resume, Restart, Main Menu, Quit. F3 stereo, F11 fullscreen, F1 shows FPS (target 60).
7. The terminal prints `State: A -> B` lines on every phase change, useful when reporting bugs.

### 5. If something goes wrong
- Compile error: paste the full error into Claude Code on that laptop; this file and CLAUDE.md give it the context. Keep fixes cross-platform.
- "Cannot open asset" / black screen: run the exe from the build folder and check `assets/` was copied next to it (CMake does this after every build).
- Low FPS on an integrated GPU: lower `kShadowResolution` in `src/render/Renderer.cpp` (2048 to 1024) and `kSamples` in `src/render/PostProcess.cpp` (4 to 2).
- No sound: the main menu says so when no audio device is found; check the system output device.
- Docking too hard for the live demo: widen `DockingTolerance` in `src/physics/DockingCheck.h`.

## How Claude verified on Linux

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j8
Xvfb :99 -screen 0 1280x720x24 & DISPLAY=:99 ./build/orbital_dock
```
Linux needs `libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl-dev libasound2-dev`.
