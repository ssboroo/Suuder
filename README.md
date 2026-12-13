# ХАР СҮҮДЭР (KHAR SUUDER)

**A Mongolian psychological horror survival game.**

> Чи харанхуйгаас зугтаж чадна. Харин өөрийнхөө сүүдрээс зугтаж чадахгүй.

A single-player, first-person psychological horror survival game set in a fictional remote settlement in northern Mongolia during winter 1998. The story explores memory, identity, grief, and the fear of being replaced by something that remembers your life better than you do.

## Project status

**Foundation / pre-production.** The repository contains the story bible, design documents, Unreal Engine 5.6 C++ scaffold, movement, cone flashlight, battery/evidence interactions, quick save/load source, and a greybox level-generation script. It is not yet a compiled or verified playable build.

## Planned experience

- Genre: Psychological Horror / Survival
- Camera: First person
- Player count: Single player
- Target platform: Windows x64
- Engine: Unreal Engine 5.6
- Languages: Mongolian and English
- Target playtime: 6–8 hours
- Planned structure: 8 chapters, 4 endings

The Three Shadows legend and supernatural rules are fictional inventions for this game, not claims about authentic Mongolian religious practice or historical events.

## Repository map

- docs/GAME_DESIGN.md — gameplay systems and design pillars
- docs/STORY_BIBLE.md — canon, characters, chapters, twist, endings
- docs/VERTICAL_SLICE.md — first playable milestone and acceptance criteria
- docs/TECHNICAL_PLAN.md — Unreal architecture and implementation order
- docs/CONTENT_GUIDE.md — visual, audio, and cultural direction
- Content/Python/create_vertical_slice_map.py — editor script for the first greybox level
- scripts/validate_project.py — repository structure and syntax checks

## Create the first greybox level

1. Install Unreal Engine 5.6 and the C++ development workload for Visual Studio.
2. Clone this repository and open Suuder.uproject.
3. Allow Unreal to generate project files and compile the Suuder module.
4. In Unreal Editor, open Tools → Execute Python Script.
5. Run Content/Python/create_vertical_slice_map.py.
6. The script creates and saves /Game/Maps/L_SnowRoad with a primitive snowfield, road, ger blockout, clue props, fog, lights, distant silhouette, and PlayerStart.
7. Set L_SnowRoad as the Editor Startup Map and Game Default Map in Project Settings → Maps & Modes, then save project settings.
8. Press Play to test the greybox.

The map generator uses Unreal's built-in primitive meshes. Its output is a blockout for layout testing, not final environment art.

## Prototype controls

- WASD — move
- Mouse — look
- F — flashlight
- E — interact
- F5 — quick save
- F9 — quick load

## Validation

GitHub Actions runs python scripts/validate_project.py on pushes and pull requests. This validates project structure, descriptor JSON, input mappings, expected source markers, and Python syntax. It does not compile Unreal C++, launch the editor, package the game, or prove runtime behavior.

## Current limitations

- No compiled Windows executable is included.
- No Unreal binary map or final art assets are committed; generate the first map with the editor script.
- The flashlight is a cone-light prototype; final flashlight mesh, material, beam tuning, and HUD remain.
- A one-shot apparition trigger is now included in the greybox generator; its silhouette is a temporary primitive placeholder.\n- A Mongolian runtime HUD, evidence journal panel, objective display, and two-choice dialogue panel are implemented in C++.\n- A stalker prototype reacts to player sight and noise and attempts to pursue using navigation.\n- The ambient director generates procedural low-wind audio at irregular intervals; sound assets can also be assigned in the editor.\n- The greybox generator places the first dialogue encounter, stalker prototype, navigation bounds, and ambient director.
- Battery and evidence pickup actor code exists, but pickup instances and journal UI are not yet authored in the level.
- Quick save/load currently stores player transform, battery, and flashlight state; objective/evidence persistence is not yet connected.
- Unreal build and runtime verification require the engine toolchain on Windows.

## Development principles

- Build and test one vertical slice before expanding all chapters.
- Prefer original or properly licensed assets and track provenance.
- Distinguish fictional lore from documented Mongolian tradition.
- Never label a feature complete until it has been implemented and tested in an actual build.
- Keep performance targets realistic for a Windows PC with 16 GB RAM and an RTX 4060.

## License

No license has been selected. All rights reserved by default until a license is explicitly added.
