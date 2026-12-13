# KHAR SUUDER — Game Design Document

## 1. High concept

A first-person psychological horror survival game set in a fictional, isolated northern Mongolian settlement in winter 1998. A missing father's letter draws Bat-Erdene home, where the environment begins to contradict his memories and his own shadow becomes an unreliable presence.

**Player promise:** feel watched, doubt familiar voices, investigate a mystery, and survive through observation rather than combat.

## 2. Design pillars

### Mongolian place and atmosphere
The setting must feel like a specific place, not a generic horror map with Mongolian props. Use believable distances, weather, domestic spaces, materials, soundscapes, and restrained cultural references. Avoid presenting invented rituals as authentic tradition.

### Psychological uncertainty
Horror escalates through small contradictions:
- a shadow is delayed by a fraction of a second;
- a familiar voice comes from the wrong direction;
- a photograph changes after the player leaves and returns;
- an object appears in a place the player remembers searching.

### Vulnerability
The player has no conventional weapon in the opening slice. They manage light, sound, route choices, and limited supplies.

### Narrative discovery
Notes, recordings, photographs, environmental details, and conversations should each reveal distinct information. Avoid lore dumps.

## 3. Player experience

- Camera: first person.
- Movement: walk, run, crouch, inspect, interact.
- Combat: none in the first slice; later chapters prioritize avoidance and escape.
- Checkpoints: safe-room or chapter checkpoint system.
- Death: short, diegetic reset with minimal loading friction.
- Accessibility: adjustable subtitles, text size, camera shake, head bob, brightness, motion blur, and audio mix.

## 4. Core gameplay loop

1. Enter a space and identify landmarks.
2. Read environmental clues and listen for sound cues.
3. Search for a key item, power source, or memory fragment.
4. Solve a spatial or logic puzzle.
5. Notice a contradiction or shadow anomaly.
6. Decide whether to investigate, hide, or retreat.
7. Reach a temporary safe point and update the objective.

## 5. Systems

### Interaction
A short-range first-person trace detects interactable objects. A contextual prompt appears only when the target is valid. Interactions must support keyboard remapping.

### Flashlight and battery
- Toggle flashlight.
- Battery drains only while the light is on.
- Battery pickups restore a defined amount.
- Low battery produces an audio cue and a subtle light instability.
- The player can find a limited number of cells; scarcity should create tension, not force darkness for long stretches.

### Fear / perception
Fear is a hidden narrative pressure value, not a punishment meter. It can influence authored events, audio layers, and selected visual distortions. It must never randomly obscure essential puzzle information or make controls unusable.

### Shadow anomaly
The shadow is an authored phenomenon first, not a fully simulated enemy in the prototype. Use staged events with clear trigger conditions:
1. baseline shadow behaves normally;
2. shadow delay;
3. shadow looks in a different direction;
4. shadow remains after the player moves;
5. shadow performs an action the player did not perform.

Later, a dedicated AI director can coordinate appearances without unfairly teleporting an enemy into the player's view.

### Inventory
Small, readable inventory with key items, batteries, notes, and quest objects. No crafting in the first slice.

### Save system
Save player transform, objective state, collected key items, battery state, and completed story triggers. Do not save transient scare animation state.

### Dialogue and evidence
Data-driven dialogue and evidence records. All spoken dialogue must have subtitles. Evidence can be inspected and revisited from a journal.

## 6. World structure

1. Snow road — opening and movement tutorial.
2. Khukh Tal settlement — exploration and first NPC contact.
3. Bat-Erdene's childhood home — memory and evidence.
4. Black burial field — outdoor navigation and first serious threat.
5. Underground research facility — revelations and puzzles.

The full game revisits locations with changed context. The initial vertical slice only needs the snow road and first ger.

## 7. Chapter plan

| Chapter | Working title | Target duration | Main function |
|---|---|---:|---|
| 01 | The Last Letter | 35–45 min | Arrival, tutorial, first anomaly |
| 02 | The Empty Settlement | 45–55 min | Exploration, meet Saran |
| 03 | Forgotten Memory | 45–55 min | Childhood home, recordings |
| 04 | The Black Mound | 50–60 min | Outdoor threat, burial mystery |
| 05 | Below the Ground | 55–65 min | Research facility, evidence |
| 06 | Saran's Truth | 45–55 min | Character revelation |
| 07 | Three Shadows | 55–65 min | Identity puzzle and confrontation |
| 08 | Khar Suuder | 45–60 min | Final choice and endings |

Durations are estimates and must be validated through playtests.

## 8. Endings

- Dawn: escape with incomplete certainty.
- The Shadow: become the settlement's next lure.
- A Father's Promise: sacrifice memory to escape.
- The True Memory: uncover the full chain of events and choose what identity means.

Ending selection must be based on explicit story flags and discoveries, not opaque random values.

## 9. First vertical slice scope

The first slice is intentionally narrow:
- roadside arrival;
- vehicle breakdown as a non-drivable cinematic beat;
- short walk to a single ger;
- flashlight and battery pickup;
- one readable note and one photograph;
- one environmental puzzle;
- one shadow event;
- one exit trigger and a simple end-of-slice screen.

## 10. Non-goals for the first slice

- open world;
- combat weapons;
- full enemy navigation AI;
- multiplayer;
- procedural levels;
- all eight chapters;
- final voice acting;
- expensive photorealistic character cinematics.

## 11. Quality bar

A feature is accepted only when it works in a packaged or editor-playable build, has a clear player-facing purpose, and passes its relevant test checklist. Placeholder content must be labelled as placeholder.
