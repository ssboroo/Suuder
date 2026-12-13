# KHAR SUUDER — Vertical Slice Specification

## Goal

Deliver a focused 20–30 minute first-person horror experience that proves the core mood, interaction loop, flashlight resource, environmental storytelling, and first shadow anomaly.

This is the first milestone. It is not the full game.

## Player journey

### Beat 1 — Snow road (0–5 min)
- Start in first person beside a disabled vehicle.
- Show movement and look controls unobtrusively.
- The radio emits static and a short voice fragment.
- Objective: find a way toward the distant light.

### Beat 2 — Roadside search (5–10 min)
- Player finds a flashlight and one battery.
- Introduce interaction prompt and pickup feedback.
- A trail of footprints leads toward a ger, then stops without explanation.
- No enemy chase.

### Beat 3 — The ger (10–20 min)
- Enter one small, carefully dressed interior.
- Inspect a photograph and a handwritten note.
- Find a second clue that unlocks the exit or reveals a hidden compartment.
- Sound design shifts subtly when the player looks away from the photograph.

### Beat 4 — Shadow event (20–25 min)
- Trigger only after the player has inspected the key evidence.
- Player notices their shadow lagging behind.
- If they turn back, the shadow appears normal.
- On the next light change, it remains still for a short beat after the player moves.
- No loud sting is required; prioritize unease.

### Beat 5 — Slice ending (25–30 min)
- The radio plays Bat-Erdene's name.
- The player opens the ger door and sees a figure at a distance.
- Cut to title card: KHAR SUUDER.
- Save completion flag and show a short teaser.

## Required features

- First-person movement and camera.
- Interaction trace with prompt.
- Flashlight toggle.
- Battery drain and pickup.
- Inspectable note and photograph.
- One objective state.
- One scripted shadow anomaly.
- Pause menu and settings.
- Save/load of slice progress.
- Mongolian UI and subtitle baseline.

## Acceptance criteria

A tester must be able to:
1. launch the project in the documented Unreal version;
2. start a new game;
3. move, look, and interact without input lock;
4. pick up and use the flashlight;
5. observe battery drain and collect a battery;
6. inspect the note and photograph;
7. trigger the shadow event by following the intended clue sequence;
8. reach the slice ending;
9. save, quit, reload, and retain the expected objective and collected items;
10. complete the slice without crashes or progression blockers.

## Performance target

Initial target: 1080p, scalable settings, stable 40+ FPS on an RTX 4060-class GPU with 16 GB system RAM. This is a target for later measurement, not a current verified result.

## Out of scope

- full settlement;
- full cast voice acting;
- combat;
- final monster AI;
- all endings;
- final-quality cinematic assets;
- Steam integration.

## Test checklist

- [ ] Fresh project opens in documented Unreal version.
- [ ] No missing project modules.
- [ ] Player can move and look.
- [ ] Interaction prompt appears only on valid targets.
- [ ] Flashlight drains battery only while active.
- [ ] Battery pickup respects maximum capacity.
- [ ] Story clue triggers exactly once.
- [ ] Shadow event is repeatable after loading and does not soft-lock.
- [ ] Objective state survives save/load.
- [ ] Packaged Windows build launches on a clean test machine.
