"""Convert Bloodshot's interleaved GLB showcase into reusable, local-space meshes."""
import argparse
from io import BytesIO
import json
from pathlib import Path
import struct

base = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--source", type=Path, default=base / "Art/nursery.glb")
parser.add_argument("--verify", action="store_true", help="Check the shipped meshes without rewriting them")
options = parser.parse_args()
blob = options.source.read_bytes()
magic, version, size, json_size, kind = struct.unpack_from("<4sIII4s", blob)
assert (magic, version, size, kind) == (b"glTF",2,len(blob),b"JSON")
scene = json.loads(blob[20:20+json_size])
binary = memoryview(blob)[28+json_size:]
assert len(scene["meshes"]) == 6

def rows(index):
    accessor = scene["accessors"][index]
    view = scene["bufferViews"][accessor["bufferView"]]
    fmt = {5126: "f", 5125: "I", 5123: "H"}[accessor["componentType"]]
    stride = {"VEC3": 3, "VEC2": 2, "SCALAR": 1}[accessor["type"]]
    record = struct.Struct("<" + fmt*stride)
    start = view.get("byteOffset",0) + accessor.get("byteOffset",0)
    return [record.unpack_from(binary, start + i*view.get("byteStride", record.size))
            for i in range(accessor["count"])]

output = base / "Content/Garden/Nursery.bin"
with BytesIO() as f:
    f.write(b"B64M")
    for name, mesh in zip(["Bulb","Pip","Bell","Pot","Hive","Cap"],scene["meshes"]):
        part = mesh["primitives"][0]
        attrs = part["attributes"]
        positions, normals = rows(attrs["POSITION"]), rows(attrs["NORMAL"])
        indices = rows(part["indices"])
        assert len(positions)==len(normals) and len(indices)%3==0
        assert max(indices)[0]<len(positions)
        f.write(struct.pack("<II", len(positions), len(indices)))
        for (x,y,z),(nx,ny,nz) in zip(positions,normals):
            f.write(struct.pack("<6f",x,z,y,nx,nz,ny))
        for i, in indices:
            f.write(struct.pack("<I",i))
        print(name, len(positions), "verts,", len(indices)//3, "triangles")
    if options.verify:
        if f.getvalue() != output.read_bytes():
            raise ValueError("Generated geometry differs from Content/Garden/Nursery.bin")
        print("All six generated meshes match the game.")
    else:
        output.write_bytes(f.getvalue())
