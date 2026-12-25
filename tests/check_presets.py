#!/usr/bin/env python3
"""Check the bank the SDK hands to the Open-XY builder against the OP-1 source."""
import json
import math
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent.parent
SDK = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else ROOT.parent / "open-xy"
sys.path.insert(0, str(SDK))

from tooling.browser_kit import kit_presets
from tooling.machines import machine_at


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def q15(value):
    return math.floor(value * 32767 + 0.5)


machine = machine_at(ROOT)
bank = kit_presets(machine)
definition = read(ROOT / "definition.json")
source = read(ROOT / "upstream/hundekraft-brassophone.json")["presets"]
template = read(SDK / "tooling/default_preset.json")
template["type"] = "brassophone"
template["engine"].update({"bendrange": 0, "velocity.sensitivity": 0})
controls = ("start", "sweep", "vibrato", "rate")

require(machine.id == "brassophone" and machine.name == "Brassophone", "Device identity changed")
require("nvmsocool" in machine.title and machine.description == "a brass horn that leans into each note",
        "Builder credit or original Hundekraft description changed")
require([(p["id"], p["slot"]) for p in definition["parameters"]] ==
        [(name, i) for i, name in enumerate(controls)], "Saved control order changed")

names = {"default": "Brass", "soft-horn": "Soft Horn", "bright": "Bright", "flutter": "Flutter"}
originals = {}
for item in source:
    key = item["name"].replace(" ", "-")
    names[key] = item["name"].title()
    knobs = item["knobs"]
    originals[key] = [32767 - knobs[0], knobs[1], knobs[2], knobs[3]]

require(len(source) == len(originals) == 12 and len(names) == 16, "Unexpected source names")
require(set(bank) == set(names) == {p.stem for p in (ROOT / "presets").glob("*.json")},
        "Missing or unexpected builder presets")
require(set(definition["presets"]) == set(names.values()), "Preview bank differs")
for key, label in names.items():
    preview = definition["presets"][label]
    words = [q15(preview[control]) for control in controls]
    if key in originals:
        require(words == originals[key], "Wrong OP-1 mapping for " + label)
    if key == "default":
        require(words == [q15(p["default"]) for p in definition["parameters"]],
                "Default preset differs from the control defaults")
    template["engine"]["params"] = words + [0] * 4
    require(bank[key] == read(ROOT / "presets" / (key + ".json")) == template,
            "Builder, file, preview or neutral defaults disagree for " + label)

print("PASS: creator credit, saved slots, 12 originals, 16 builder and preview presets, "
      "zero pitch bend and velocity sensitivity, and all other defaults")
