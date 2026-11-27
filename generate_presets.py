#!/usr/bin/env python3
"""Port Hundekraft's OP-1 Brassophone presets to the Open-XY preset format."""
import argparse
import copy
import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CONTROLS = ("start", "sweep", "vibrato", "rate")
CUSTOM = ("Soft Horn", "Bright", "Flutter")

def q15(value):
    return math.floor(value * 32767 + 0.5)

def convert(knobs):
    # OP-1 blue is inverted: its up position produces a pure sine.
    return [32767 - knobs[0], *knobs[1:4]]

def document(template, params):
    result = copy.deepcopy(template)
    result["type"] = "brassophone"
    result["engine"]["params"] = list(params) + [0] * 4
    result["engine"]["bendrange"] = 0
    result["engine"]["velocity.sensitivity"] = 0
    return result

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, default=ROOT.parent / "open-xy")
    args = parser.parse_args()
    template = json.loads((args.sdk / "tooling" / "default_preset.json").read_text(encoding="utf-8"))
    source = json.loads((ROOT / "upstream" / "hundekraft-brassophone.json").read_text(encoding="utf-8"))
    definition_path = ROOT / "definition.json"
    definition = json.loads(definition_path.read_text(encoding="utf-8"))
    originals = source["presets"]
    if len(originals) != 12 or len({p["name"] for p in originals}) != 12:
        raise ValueError("Expected 12 uniquely named source presets")
    previews = {name: definition["presets"][name] for name in ("Brass", *CUSTOM)}
    output = ROOT / "presets"
    output.mkdir(exist_ok=True)
    defaults = [q15(p["default"]) for p in definition["parameters"]]
    records = {"default": defaults}
    for item in originals:
        words = convert(item["knobs"])
        name = item["name"].title()
        previews[name] = dict(zip(CONTROLS, (word / 32767 for word in words)))
        records[item["name"].replace(" ", "-")] = words
    for name in CUSTOM:
        records[name.lower().replace(" ", "-")] = [q15(previews[name][control]) for control in CONTROLS]
    if len(records) != 16:
        raise ValueError("Preset names must be unique and fit the 16-file limit")
    for name, words in records.items():
        (output / (name + ".json")).write_text(json.dumps(document(template, words), indent=2) + "\n", encoding="utf-8")
    definition["presets"] = previews
    definition_path.write_text(json.dumps(definition, indent=2) + "\n", encoding="utf-8")
    print(f"Wrote {len(originals)} original presets, three custom presets and one default")

if __name__ == "__main__":
    main()
