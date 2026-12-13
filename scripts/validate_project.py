#!/usr/bin/env python3
"""Fast repository checks; this does not replace an Unreal Engine build."""
import json
from pathlib import Path
import sys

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
    "Source/Suuder/Game/SuuderGameMode.h",
    "Source/Suuder/Game/SuuderGameMode.cpp",
    "Config/DefaultInput.ini",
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

input_config = (ROOT / "Config/DefaultInput.ini").read_text(encoding="utf-8")
for key in ('Key=W', 'Key=A', 'Key=S', 'Key=D', 'Key=MouseX', 'Key=MouseY', 'Key=F', 'Key=E'):
    if key not in input_config:
        fail(f"missing input mapping: {key}")

character = (ROOT / "Source/Suuder/Player/SuuderCharacter.cpp").read_text(encoding="utf-8")
for token in ("ToggleFlashlight", "BatterySeconds", "LineTraceSingleByChannel", "Execute_OnSuuderInteract"):
    if token not in character:
        fail(f"character implementation missing expected feature: {token}")

print(f"PASS: project descriptor, {len(REQUIRED)} required files, inputs, and prototype feature markers validated.")
print("NOTE: Unreal compilation, editor launch, map creation, packaging, and runtime tests require the Unreal Engine toolchain.")
