# Development Log

## 2026-12-13 — Foundation and first gameplay systems

### Added
- Project overview, production scope, story bible, eight-chapter outline, character canon, central twist, and four planned endings.
- Game design document, vertical-slice specification, technical plan, and content/cultural guide.
- Unreal Engine 5.6 project descriptor, C++ runtime module, game target, editor target, and default game mode.
- First-person character with WASD movement, mouse look, cone flashlight, seven-minute prototype battery, and battery recharge method.
- Typed Blueprint interaction interface and reusable pickup actor for battery pickups and evidence text.
- Quick save/load source for player transform, battery, and flashlight state; F5 saves and F9 loads.
- Unreal Editor Python tooling and a script that generates the first snow-road / ger greybox level with PlayerStart, fog, lights, clue props, and a distant silhouette marker.
- Repository validation script and GitHub Actions workflow.

### CI status
- GitHub Actions scaffold validation has passed on the current foundation commits.
- These checks validate repository structure and syntax only; they are not Unreal compilation.

### Not yet verified
- Unreal Editor project opening.
- C++ compilation against Unreal Engine 5.6.
- Python greybox script execution inside Unreal Editor.
- Packaged Windows build.
- Runtime behavior, visual quality, and performance.

### Current limitations
- The greybox generator uses engine primitive meshes and is not final art.
- Pickup actor code exists, but pickup instances are not yet placed in the generated map.
- Evidence text currently uses an on-screen debug message; a proper journal and subtitle UI remain.
- Quick save/load does not yet persist collected evidence or objective state.
- The shadow event, objective UI, and final audio/visual assets remain to be implemented.

### Next milestone
Run the latest repository validation, compile the C++ project in Unreal Engine 5.6 on Windows, generate the greybox level, place and configure the battery/evidence actors, then implement the first scripted shadow event.


## 2026-12-13 — Evidence journal and persistence

### Added
- Evidence pickups now carry a stable EvidenceId and register with the player instead of only printing transient debug text.
- Duplicate evidence IDs are ignored by the player journal.
- Press J to review collected evidence entries in the prototype journal.
- F5/F9 save and restore collected evidence IDs and journal text together with player transform and flashlight battery state.
- Added repository validation for the journal implementation and J input mapping.

### Not yet verified
- Unreal Engine 5.6 C++ compilation and in-editor interaction remain unverified in this environment.
- The journal is a functional prototype using on-screen messages, not the final UMG visual interface.
- Evidence pickup actors still need placement and per-instance EvidenceId/title/description configuration in the map.


## 2026-12-13 — First scripted horror event

### Added
- Added a reusable overlap-triggered apparition actor with a one-shot reveal, configurable reveal duration, and optional self-destruction.
- Updated the snow-road greybox generator to place the first apparition trigger on the route toward the ger.
- Extended repository validation to require the horror-event source and verify that the map generator places it.

### Not yet verified
- This is a scripted visual scare prototype, not a pursuing enemy or adaptive AI.
- The silhouette currently uses an Unreal primitive mesh as a placeholder.
- C++ compilation and in-editor trigger behavior still require Unreal Engine 5.6 validation.


## 2026-12-13 — Chapter One playable systems pass

### Added
- Runtime Mongolian HUD and journal panel built with UMG in C++; flashlight battery and objective are visible during play.
- Two-choice dialogue panel and keyboard choice bindings (1/2); the first ger encounter has authored Mongolian dialogue and branching responses/objectives.
- Story choices, resolved beat IDs, and current objective are stored in the save game.
- A stalker AI prototype uses pawn sight and hearing perception, then requests navigation movement toward the player or last heard location.
- A low-frequency procedural wind ambience fallback plays at irregular intervals and emits a noise stimulus for the stalker.
- The greybox generator now places the dialogue beat, stalker, NavMesh bounds volume, and ambient audio director.
- Repository validation now checks all new systems and actor placements.

### Not yet verified / production gaps
- Unreal Engine 5.6 C++ compilation, UHT, editor execution, NavMesh generation, and packaged runtime remain unverified.
- Stalker needs final skeletal mesh, animation, pathfinding tuning, search/retreat states, and player detection balancing.
- Procedural wind is a placeholder; authored wind, footsteps, distant voices, object impacts, and final mix are still required.
- The first dialogue encounter is a prototype two-choice beat; the full Chapter One quest chain, cinematics, voice acting, and consequences remain to be authored.
- UMG layout is functional prototype styling, not final visual polish.
