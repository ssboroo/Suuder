# KHAR SUUDER — Technical Plan

## Engine decision

Target Unreal Engine 5 for a first-person Windows PC game. The exact minor version must be pinned after checking the available Windows development environment. Do not upgrade the project version casually once assets and plugins are added.

## Project architecture

Use a small, modular C++ foundation with Blueprint-authored content.

### Runtime modules

- Player: movement, camera, interaction component.
- Interaction: interface/base actor and trace-based detection.
- Inventory: item definitions, pickup handling, key-item state.
- Survival: flashlight battery and optional stamina.
- Narrative: objective state, evidence, dialogue triggers, story flags.
- Horror: authored anomaly triggers and later AI director.
- Save: versioned save-game data.
- UI: HUD prompts, subtitles, journal, pause/settings.

Keep game rules in C++ where they benefit from consistency and testability. Use Blueprints for level scripting, authored scare timing, lighting cues, and content assembly.

## Suggested source layout

```
Source/
  Suuder/
    Suuder.Build.cs
    Suuder.cpp
    Suuder.h
    Player/
      SuuderCharacter.h
      SuuderCharacter.cpp
    Interaction/
      InteractableInterface.h
      InteractableInterface.cpp
      InteractionComponent.h
      InteractionComponent.cpp
    Survival/
      FlashlightComponent.h
      FlashlightComponent.cpp
    Narrative/
      StoryStateSubsystem.h
      StoryStateSubsystem.cpp
    Save/
      SuuderSaveGame.h
      SuuderSaveGame.cpp
```

## Content layout

```
Content/
  Core/
  Characters/
  Environments/
    SnowRoad/
    GerInterior/
  Interactables/
  Narrative/
    Evidence/
    Objectives/
  Horror/
    ShadowEvents/
  Audio/
  UI/
  Maps/
    L_SnowRoad
    L_FirstGer
```

## Implementation order

1. Create a valid Unreal project descriptor and source module.
2. Implement first-person character and input mapping.
3. Implement trace-based interaction.
4. Implement flashlight and battery component.
5. Implement objective/evidence state.
6. Implement save game.
7. Create a greybox snow road and ger.
8. Add authored shadow sequence.
9. Add subtitles, pause menu, and accessibility options.
10. Package and test on Windows.

## Input

Use Enhanced Input. Default keyboard/mouse mapping:
- WASD: move.
- Mouse: look.
- Shift: run (optional in slice).
- Ctrl: crouch (optional in slice).
- E: interact.
- F: flashlight.
- Esc: pause.

All actions should be remappable through project settings/UI in a later milestone.

## Performance

- Start with scalable lighting settings.
- Use Lumen only after measuring its cost in the actual scene.
- Use Nanite selectively; it is not a requirement for every asset.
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

A Windows machine with the pinned Unreal Engine version, Visual Studio C++ workload, Windows SDK, and sufficient disk space is required to compile and package. Repository commits alone do not prove a build works.

## Risks

- 16 GB RAM can be tight for Unreal Editor; close other heavy applications and use modest editor settings.
- High-fidelity foliage and volumetric effects can overwhelm the target PC.
- A full 6–8 hour game is a substantial solo project; scope must be controlled.
- Shadow behavior should be staged and art-directed before investing in complex AI.
