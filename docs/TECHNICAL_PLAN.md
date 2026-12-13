# KHAR SUUDER — Technical Plan

## Engine decision

Target Unreal Engine 5.6 for a first-person Windows PC game. Keep the engine version pinned while the initial C++ module and project are stabilized.

## Runtime architecture

- Player: movement, camera, interaction trace, flashlight and battery.
- Interaction: Blueprint-native interactable interface.
- Interactables: reusable battery/evidence pickup actor.
- Save: SaveGame object storing player transform, battery, flashlight state, and reserved fields for evidence/objective state.
- Narrative: objective state, evidence records, dialogue triggers, story flags.
- Horror: authored anomaly triggers first; AI director later.
- UI: HUD prompts, subtitles, journal, pause/settings.

Use C++ for reusable game rules and Blueprint for level scripting, authored scare timing, lighting cues, and content assembly.

## Current C++ source layout

- Source/Suuder/Player — first-person character, camera, flashlight, battery, quick save/load.
- Source/Suuder/Interaction — typed Blueprint interaction interface.
- Source/Suuder/Interactables — battery and evidence pickup actor.
- Source/Suuder/Save — SaveGame data model.
- Source/Suuder/Game — default game mode.

## Content layout

- Content/Maps — authored levels.
- Content/Characters — character assets.
- Content/Environments — snow road, ger interior, settlement, burial field.
- Content/Interactables — pickup and evidence Blueprints.
- Content/Narrative — evidence, objectives, dialogue.
- Content/Horror — shadow events and audio cues.
- Content/Audio — ambience, foley, music.
- Content/UI — HUD, subtitles, journal.

## First greybox generator

Content/Python/create_vertical_slice_map.py uses Unreal Editor Python and built-in primitive meshes to create /Game/Maps/L_SnowRoad. It creates a snowfield, access road, ger blockout, clue props, distant figure marker, lights, fog, and PlayerStart. The script must be run inside the Unreal Editor; repository CI only checks its Python syntax.

## Implementation order

1. Confirm the project opens and C++ compiles in Unreal Engine 5.6.
2. Generate and save the first greybox map.
3. Place a battery pickup and an evidence pickup; configure their properties.
4. Add a contextual interaction prompt and a battery HUD.
5. Connect evidence pickup to a journal and objective state.
6. Extend save/load to persist evidence, objective, and story flags.
7. Author the first shadow anomaly as a controlled level sequence.
8. Package and test on Windows.

## Input

Current keyboard/mouse mappings:
- WASD: move.
- Mouse: look.
- F: flashlight.
- E: interact.
- F5: quick save.
- F9: quick load.

Sprint, crouch, pause, and remapping are later tasks.

## Performance

- Start with scalable lighting settings.
- Measure Lumen cost before enabling it across the entire level.
- Use Nanite selectively; it is not mandatory for every asset.
- Use texture streaming and sensible texture sizes.
- Prefer baked or simpler lighting for small interiors where visual quality permits.
- Profile GPU, CPU, memory, and shader compilation separately.
- Keep a low scalability preset for 16 GB RAM development machines.

## Asset policy

- Prefer original assets, Epic samples with compatible licenses, or assets with documented commercial-use rights.
- Record asset name, source, license, and modifications in an asset register.
- Do not commit large binary assets unless Git LFS is configured and justified.
- Never use copyrighted film/game assets without permission.

## Build and test

A Windows machine with the pinned Unreal Engine version, Visual Studio C++ workload, Windows SDK, and sufficient disk space is required to compile and package. Repository commits and Python CI checks do not prove a build works.

## Risks

- 16 GB RAM can be tight for Unreal Editor; close other heavy applications and use modest editor settings.
- High-fidelity foliage and volumetric effects can overwhelm the target PC.
- A full 6–8 hour game is a substantial solo project; scope must be controlled.
- Shadow behavior should be staged and art-directed before investing in complex AI.
