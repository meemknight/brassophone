#!/usr/bin/env python3
"""Check every shipped preset against the OP-1 source and OP-XY neutral defaults."""
import json
import math
from pathlib import Path
import sys

root=Path(__file__).resolve().parent.parent
sdk=Path(sys.argv[1]) if len(sys.argv)>1 else root.parent/"open-xy"
source=json.loads((root/"upstream/hundekraft-brassophone.json").read_text(encoding="utf-8"))
definition=json.loads((root/"definition.json").read_text(encoding="utf-8"))
template=json.loads((sdk/"tooling/default_preset.json").read_text(encoding="utf-8"))
files={p.stem:p for p in (root/"presets").glob("*.json")}
expected_names={"default","soft-horn","bright","flutter"}
expected_names.update(p["name"].replace(" ","-") for p in source["presets"])
def require(condition,message):
    if not condition: raise ValueError(message)
require(len(source["presets"])==12 and len(files)==16 and set(files)==expected_names,"Missing or unexpected preset files")
for item in source["presets"]:
    preset=json.loads(files[item["name"].replace(" ","-")].read_text(encoding="utf-8"))
    k=item["knobs"]
    words=[32767-k[0],k[1],k[2],k[3]]
    require(preset["engine"]["params"]==words+[0]*4,"Wrong engine mapping: "+item["name"])
    preview=definition["presets"][item["name"].title()]
    require([math.floor(preview[n]*32767+0.5) for n in ("start","sweep","vibrato","rate")]==words,"Preview differs: "+item["name"])
for name,path in files.items():
    value=json.loads(path.read_text(encoding="utf-8"))
    require(value["type"]=="brassophone" and value["platform"]=="OP-XY" and value["version"]==4 and value["regions"]==[],"Invalid preset: "+name)
    require(value["engine"]["bendrange"]==0 and value["engine"]["velocity.sensitivity"]==0,"Pitch bend or velocity is not zero: "+name)
    engine=dict(value["engine"])
    del engine["params"]
    engine["bendrange"]=template["engine"]["bendrange"]
    require(engine==template["engine"],"Other engine fields changed: "+name)
    for key in ("envelope","fx","lfo","octave"):
        require(value[key]==template[key],"Non-engine setting changed: "+name+" / "+key)
default=json.loads(files["default"].read_text(encoding="utf-8"))
require(default["engine"]["params"][:4]==[math.floor(p["default"]*32767+0.5) for p in definition["parameters"]],"Default preset does not match control defaults")
print("PASS: 12 source presets, preview mappings, 16 device files, neutral pitch bend/velocity and all other defaults")
