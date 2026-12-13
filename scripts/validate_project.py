#!/usr/bin/env python3
"""Fast repository checks; this does not replace an Unreal Engine build."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REQUIRED = [
    "Suuder.uproject",
    "Source/Suuder.Target.cs",
    "Source/SuuderEditor.Target.cs",
    "Source/Suuder/Suuder.Build.cs",
    "Source/Suuder/Suuder.cpp",
    "Source/Suuder/Player/SuuderCharacter.h",
    "Source/Suuder/Player/SuuderCharacter.cpp",
    "Source/Suuder/Interaction/SuuderInteractable.h",
    "Source/Suuder/Interactables/SuuderPickupActor.h",
    "Source/Suuder/Interactables/SuuderPickupActor.cpp",
    "Source/Suuder/Save/SuuderSaveGame.h",
    "Source/Suuder/Save/SuuderSaveGame.cpp",
    "Source/Suuder/Horror/SuuderShadowEvent.h",
    "Source/Suuder/Horror/SuuderShadowEvent.cpp",
    "Source/Suuder/Game/SuuderGameMode.h",
    "Source/Suuder/Game/SuuderGameMode.cpp",
    "Config/DefaultInput.ini",
    "Content/Python/create_vertical_slice_map.py",
    "docs/STORY_BIBLE.md",
    "docs/VERTICAL_SLICE.md",
]

def fail(message: str) -> None:
    print(f"FAIL: {message}")
    raise SystemExit(1)

for relative in REQUIRED:
    if not (ROOT / relative).is_file():
        fail(f"required file missing: {relative}")

try:
    project = json.loads((ROOT / "Suuder.uproject").read_text(encoding="utf-8"))
except (OSError, json.JSONDecodeError) as exc:
    fail(f"invalid Suuder.uproject: {exc}")

if project.get("FileVersion") != 3:
    fail("unexpected Unreal project descriptor FileVersion")
if not any(module.get("Name") == "Suuder" for module in project.get("Modules", [])):
    fail("Suuder runtime module is not declared")

plugin_names = {plugin.get("Name") for plugin in project.get("Plugins", [])}
if not {"PythonScriptPlugin", "EditorScriptingUtilities"}.issubset(plugin_names):
    fail("Unreal Editor Python plugins are not enabled")

input_config = (ROOT / "Config/DefaultInput.ini").read_text(encoding="utf-8")
for key in ("Key=W", "Key=A", "Key=S", "Key=D", "Key=MouseX", "Key=MouseY", "Key=F", "Key=E", "Key=F5", "Key=F9", "Key=J"):
    if key not in input_config:
        fail(f"missing input mapping: {key}")

character = (ROOT / "Source/Suuder/Player/SuuderCharacter.cpp").read_text(encoding="utf-8")
for token in ("ToggleFlashlight", "BatterySeconds", "LineTraceSingleByChannel", "Execute_OnSuuderInteract", "USpotLightComponent", "SaveGameToSlot", "LoadGameFromSlot", "CollectEvidence", "ShowJournal", "EvidenceJournalEntries"):
    if token not in character:
        fail(f"character implementation missing expected feature: {token}")

pickup = (ROOT / "Source/Suuder/Interactables/SuuderPickupActor.cpp").read_text(encoding="utf-8")
for token in ("AddBattery", "EvidenceTitle", "EvidenceId", "CollectEvidence", "OnSuuderInteract_Implementation"):
    if token not in pickup:
        fail(f"pickup implementation missing expected feature: {token}")

shadow_event = (ROOT / "Source/Suuder/Horror/SuuderShadowEvent.cpp").read_text(encoding="utf-8")
for token in ("OnComponentBeginOverlap", "RevealDuration", "SetHiddenInGame", "Conceal"):
    if token not in shadow_event:
        fail(f"shadow event implementation missing expected feature: {token}")

map_script = ROOT / "Content/Python/create_vertical_slice_map.py"
try:
    map_source = map_script.read_text(encoding="utf-8")
    compile(map_source, str(map_script), "exec")
    if "SuuderShadowEvent" not in map_source:
        fail("greybox map does not place the first shadow event")
except SyntaxError as exc:
    fail(f"Unreal map generator has a Python syntax error: {exc}")

print(f"PASS: project descriptor, {len(REQUIRED)} required files, plugins, inputs, gameplay source markers, and map-script syntax validated.")
print("NOTE: Unreal compilation, editor execution, packaging, and runtime tests require the Unreal Engine toolchain.")
