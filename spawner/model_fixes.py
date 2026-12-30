"""Small fixes to the game's own models, shipped as .binpatch files: only our bytes, never the game's.

Abrams (VHABRAMS_M1A1): four panels of the hull top are missing, so there is a hole behind and left of the turret. The
game's camo Abrams has them. Every corner is already a vertex of the plain model, so the fix only adds the missing
triangles (vertex numbers), to its strip (what the game draws) and its triangle list alike. The plugin applies it to the player's own copy (mods.cpp).

Handling (.DYN, text): the T-72 and T-62 get the Abrams' player speed, weight and balance, the BMPs the Bradley's.
Speed for the computer's drivers stays as it was.

Land Rover (SAS_LANDROVER_WITH_MILAN_SAW): the game's own vehicle has a second gun mount and seat, front left, but its gun
was cut and both guns it is given sit on the post at the back. LANDROVER_TABLES puts the machine gun on the front mount;
landrover() makes that mount like the Humvee's, whose gun is the same: a carriage of our own that rides on the curved rail.

.binpatch: "base <file>", "size <bytes>", "crc <crc32 hex>", then "@ <offset> <bytes deleted> <hex inserted or ->".
"""
import os
import struct
import zlib

# corners of the four panels, object space, cm
_A, _B, _C, _D = (31.4, 146.9, 111.9), (-133.5, 146.9, -20.6), (-93.3, 146.9, -136.9), (104.2, 146.5, -131.5)
_E, _F, _G = (103.1, 146.9, 96.0), (31.4, 165.3, 219.0), (115.1, 165.4, 178.9)
PANELS = [(_A, _B, _C), (_A, _C, _D), (_F, _E, _G), (_A, _E, _F)]


def abrams(kit_evo, base):
    """[(offset, deleted, inserted bytes)] for the plain Abrams' BODY."""
    r = kit_evo.Reader(base)
    node = kit_evo.read_node(r)
    assert node.name == "BODY"
    start = base.index(b"VBUF", base.index(b"VBUF") + 4)     # the second batch: VHAbrams01, the hull
    ver, ext, _fl, _mat, _tex, strip, nv, ns, nl = struct.unpack_from("<9I", base, start + 4)
    assert (ver, ext, nv, len(node.meshes)) == (ver, 0, 422, 2) and ver >= 2
    mesh = node.meshes[1]
    assert len(mesh.positions) == nv

    def vertex(p, side):
        hit = [i for i, q in enumerate(mesh.positions)
               if max(abs(a - b) for a, b in zip(p, q)) < 0.1 and mesh.normals[i][1] * side > 0.9]
        assert hit, p
        return hit[0]

    def rises(t):                                            # winding of (v1 - v0) x (v2 - v0): up or down
        a, b, c = t
        return (b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2])

    # which winding do the model's own top faces have?
    votes = 0
    for t in mesh.triangles:
        ny = sum(mesh.normals[i][1] for i in t) / 3
        if abs(ny) > 0.8:
            votes += 1 if rises([mesh.positions[i] for i in t]) * ny > 0 else -1
    assert abs(votes) > 20
    new = []
    for t in PANELS:
        for side in (1, -1):                                 # both sides, as the game's own panels
            order = t if rises(t) * side * votes > 0 else (t[0], t[2], t[1])
            new += [vertex(p, side) for p in order]
    end = start + 4 + 40 + nv * 36 + (ns * 2 if strip else 0) + nl * 2
    assert base[end:end + 4] == b"VSTP"
    # the strip: joined on with repeated vertices; a triangle must start on an even place to keep its winding
    first = start + 4 + 40 + nv * 36
    last = struct.unpack_from("<H", base, first + ns * 2 - 2)[0]
    more = []
    for i in range(0, len(new), 3):
        more += [last, new[i]] + ([new[i]] if (ns + len(more) + 2) % 2 else []) + new[i:i + 3]
        last = new[i + 2]
    vbpl = base.index(b"VBPL", end)                          # one entry per strip triangle, all 0
    assert struct.unpack_from("<I", base, vbpl + 4)[0] == ns - 2
    return [(start + 4 + 28, 8, struct.pack("<2I", ns + len(more), nl + len(new))),
            (first + ns * 2, 0, struct.pack("<%dH" % len(more), *more)),
            (end, 0, struct.pack("<%dH" % len(new), *new)),
            (vbpl + 4, 4, struct.pack("<I", ns - 2 + len(more))),
            (vbpl + 8 + 4 * (ns - 2), 0, b"\0" * (4 * len(more)))]


# player's speed, weight, box the weight is spread over (cm), balance point (cm) - FUN_00512ed0
HANDLING = {"T72M1": (5.5, 120, (200, 100, 500), (0, 85, 0)), "T62_IRAQTANK": (5.5, 120, (200, 100, 500), (0, 85, 0)),
            "BMP1": (6, 90, (503.2, 350, 600), (0, 100, 0)), "BMP2": (6, 90, (503.2, 350, 600), (0, 100, 0))}


def handling(base, speed, weight, box, balance):
    """version type / speed [player's speed, version 2 on; else twice the first] / wheel, weight / box, balance, ..."""
    import re
    t = [(m.start(), m.end(), m.group()) for m in re.finditer(rb"\S+", base[:400])]
    num = lambda v: b"%f" % v  # noqa: E731
    out, i = [], 3
    if t[0][2] == b"1":
        out += [(t[0][0], 1, b"2"), (t[2][1], 0, b" " + num(speed))]
    else:
        out.append((t[3][0], t[3][1] - t[3][0], num(speed)))
        i = 4
    for k, v in enumerate((weight, *box, *balance)):
        a, b, _ = t[i + 1 + k]
        out.append((a, b - a, num(v)))
    return out


LANDROVER = "SAS_LANDROVER_WITH_MILAN_SAW.EVO"
_UNIT, _MG = "UK_VEH_SAS_LandRover_Milan_LMG_SAW", "UK_VWPN_SAS_LMG_SAW"


def landrover_tables(rows, folder):
    """The Land Rover's rows of the game's tables as .replace.txt files. rows(table) = the game's rows, split at commas.
    Seats: driver, front machine gun, Milan, passenger (the order of the TOW Humvee)."""
    veh = next(r for r in rows("VEHICLE.TXT") if r[0].upper() == _UNIT.upper())
    veh = ["CONNECTOR_GUNNER02" if c == "CONNECTOR_GUNNER01" else "CONNECTOR_GUNNER01" if c == "CONNECTOR_GUNNER02" else
           "CONNECTOR_EXIT_GUNNER02" if c == "CONNECTOR_EXIT_GUNNER01" else
           "CONNECTOR_EXIT_GUNNER01" if c == "CONNECTOR_EXIT_GUNNER02" else c for c in veh]
    gun = next(r for r in rows("WEAPS.TXT") if r[0].upper() == "UK_VWPN_SAS_MG_50CAL")      # the Humvee's gun ...
    gun = [_MG] + ["Connector_Weapon02" if c.upper() == "CONNECTOR_WEAPON01" else c for c in gun[1:]]     # ... at the front
    # the Milan = the Humvee's TOW (user): the game gives it twice the blast. Its own: name, model, mount and the gunner's pose
    milan, tow = (next(r for r in rows("WEAPS.TXT") if r[0].upper() == n) for n in ("UK_VWPN_SAS_MILAN", "US_VWPN_HUMVEE_TOWMG"))
    milan = [m if i in (0, 1, 6, 53) else t for i, (m, t) in enumerate(zip(milan, tow))]
    guns = [[_UNIT, _MG, "WEAPON", "1"], [_UNIT, "UK_VWPN_SAS_Milan", "WEAPON", "1"]]       # last: magazines (of 10, as the TOW)
    for table, new in (("Vehicle", [veh]), ("Weaps", [gun, milan]), ("VehWpns", guns)):
        with open(os.path.join(folder, table + ".replace.txt"), "w", newline="\r\n") as f:
            f.write("".join(",".join(r) + "\n" for r in new))


class _Solids:
    """Our own simple shapes in one mesh: each a stack of four-cornered sections, bottom to top (first axis = up)."""

    def __init__(self, uv):
        self.uv, self.pos, self.nor, self.uvs, self.tri = uv, [], [], [], []

    def _face(self, pts):
        a, b, c = pts[:3]
        u, v = [b[i] - a[i] for i in range(3)], [c[i] - a[i] for i in range(3)]
        n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
        size = sum(q * q for q in n) ** .5 or 1.0
        k = len(self.pos)
        self.pos.extend(pts)
        self.nor.extend([tuple(q / size for q in n)] * 4)
        self.uvs.extend((self.uv[0] + .005 * (i in (1, 2)), self.uv[1] + .02 * (i > 1)) for i in range(4))
        self.tri.extend([(k, k + 1, k + 2), (k, k + 2, k + 3)])

    def add(self, *sections, turn=0.0):
        """sections: (up, side, forward, half width, half length); turn: radians about each section's middle"""
        import math
        c, s = math.cos(turn), math.sin(turn)
        rings = [[(up, y + w * c - f * s, z + w * s + f * c) for w, f in ((hw, hl), (-hw, hl), (-hw, -hl), (hw, -hl))]
                 for up, y, z, hw, hl in sections]
        for low, high in zip(rings, rings[1:]):
            for i in range(4):
                j = (i + 1) % 4
                self._face([low[i], low[j], high[j], high[i]])
        self._face(rings[-1])
        self._face(rings[0][::-1])


def landrover(evo, base):
    """As the Humvee's front gun: the seat is the middle of the curved rail on the dash, the gun's carriage rides on the rail
    75 cm in front of it, so the gunner turns on the spot and the gun swings round him. The game's rail has the same middle as
    its mount, but only 44 cm, too near for this gun: the mount and seat go back against the backrest and the rail is widened."""
    import math
    from conflict_ds_tools import evo_write
    nodes = evo.read(base)
    names = [n.name for n in nodes]
    objs = evo_write.walk(base)
    body, like, last = 0, names.index("50 CAL CARIAGE"), len(nodes) - 1
    mount, gun, seat = (names.index("CONNECTOR_" + n) for n in ("MOUNT02", "WEAPON02", "GUNNER02"))
    assert len(nodes) == 16 and nodes[gun].parent == nodes[seat].parent == "CONNECTOR_MOUNT02"
    keys, count = nodes[0].keys, base.index(struct.pack("<3f", *nodes[0].keys[0][0]) + b"\xcd" * 12)
    assert struct.unpack_from("<I", base, count - 4)[0] == 16
    back = keys[body][0][2]                                  # the body stands that much off the vehicle's middle
    old = (keys[mount][0][0], keys[mount][0][2])             # the rail's middle: side, forward, in the body's axes
    middle = (old[0], -2.0 - back)
    floor = keys[mount][0][1]                                # the mount's height
    SEAT, GUN, RAIL_UP, FAR = 70.0, 190.0, 11.0, 75.0        # heights; the rail goes up as far off the dash as the Humvee's
    hunks = [(count - 4, 4, struct.pack("<I", len(nodes) + 2)),
             (count + 52 * mount + 8, 4, struct.pack("<f", middle[1])),
             (count + 52 * gun, 12, struct.pack("<3f", GUN - floor, 0, FAR)),
             (count + 52 * seat, 12, struct.pack("<3f", SEAT - floor, 0, 0))]
    # the rail: 25 places on an arc of 42 to 46 cm, 60 degrees to each side; now 73 to 77 cm and 48 degrees
    at, moved, REACH = objs[body].geom, set(), 48.0 / 60.0
    for _ in nodes[body].meshes:
        at = base.index(b"VBUF", at + 1)
        nv = struct.unpack_from("<I", base, at + 28)[0]
        for i in range(nv):
            off = at + 44 + 36 * i
            x, y, z, nx, ny, nz = struct.unpack_from("<6f", base, off)
            dx, dz = x - old[0], z - old[1]
            r, turn = math.hypot(dx, dz), math.atan2(dx, dz)
            if 152 < y < 156 and 41 < r < 47 and abs(turn) < math.radians(66) and struct.unpack_from("<I", base, at + 24)[0]:
                t, far = turn * REACH, r - 43.9 + FAR
                c, s = math.cos(t - turn), math.sin(t - turn)
                hunks.append((off, 24, struct.pack("<6f", middle[0] + far * math.sin(t), y + RAIL_UP, middle[1] + far * math.cos(t),
                                                   nx * c + nz * s, ny, nz * c - nx * s)))
                moved.add((round(x, 1), round(y, 1), round(z, 1)))
    assert len(moved) == 25, len(moved)
    o, node = objs[like], nodes[like]
    uv = (0.678, 0.012)                                      # the paint of the post the Milan stands on

    def new_object(name, hash_, parent, index, solids, end):
        part = evo_write.Part(node.textures[0][1], solids.pos, solids.nor, solids.uvs, solids.tri)
        head = bytearray(base[o.start:o.texl])               # laid out as the game's own bracket on the other mount
        head[72:136] = evo_write._name64(name)
        struct.pack_into("<I", head, 136, hash_)
        struct.pack_into("<2I", head, 152, len(solids.tri), len(solids.pos))
        head[176:240] = evo_write._name64(parent)
        struct.pack_into("<I", head, 240, index)
        c, _s, trees = (x - o.start for x in evo_write._header_offsets(base, o.start))
        head[c:c + 128] = evo_write._name128("NOBSP")
        struct.pack_into("<I", head, trees, 0)
        vbob = b"VBOB" + struct.pack("<I", 1) + evo_write._vbuf(part, o.vbuf_flags, o.materials[0].hash)
        return bytes(head) + base[o.texl:o.bbox] + evo_write._bounds([part]) + vbob + end
    # the carriage, in the mount's axes (up, left, forward): a clamp round the rail, a neck and a fork for the gun
    top = 155.0 + RAIL_UP - floor
    ride = _Solids(uv)
    ride.add((top - 6, 0, FAR, 5.5, 3.6), (top + 3, 0, FAR, 5.5, 3.6))
    ride.add((top + 3, 0, FAR, 4.2, 2.8), (top + 9, 0, FAR, 3.0, 2.4))
    ride.add((top + 9, 0, FAR, 6.6, 2.6), (top + 11, 0, FAR, 6.6, 2.6))
    for side in (-1, 1):
        ride.add((top + 11, 5.8 * side, FAR, .8, 2.6), (GUN - floor + 2, 5.8 * side, FAR, .8, 1.8))
    # the rail's feet on the dash, in the body's axes turned the same way
    feet = _Solids(uv)
    for deg in (-24, 34):
        t = math.radians(deg)
        x, z = FAR * math.sin(t), FAR * math.cos(t)
        feet.add((138 - floor, -x, z, 1.6, 1.4), (152.9 + RAIL_UP - floor, -x, z, 1.6, 1.4), turn=t)
    index = len(nodes)
    new = (new_object("MG_MOUNT", 0x605AC536, "CONNECTOR_MOUNT02", index, ride, b"NEXT")
           + new_object("RAIL_FEET", evo_write.texture_hash("RAIL_FEET"), names[body], index + 1, feet, b"DONE"))
    assert base[-4:] == b"DONE" and objs[last].end == len(base)
    still = struct.pack("<3f", 0, 0, 0) + b"\xcd" * 12 + struct.pack("<7f", 1, 1, 1, 0, 0, 0, -1)
    feet_at = (struct.pack("<3f", middle[0], floor, middle[1]) + b"\xcd" * 12 +
               struct.pack("<7f", *keys[mount][1], *keys[mount][2]))
    hunks += [(count + 52 * index, 0, still + feet_at), (len(base) - 4, 4, b"NEXT" + new)]
    return sorted(hunks)


def apply(base, hunks):
    out, at = b"", 0
    for off, cut, ins in hunks:
        out += base[at:off] + ins
        at = off + cut
    return out + base[at:]


def write(base, name, folder, hunks):
    text = "base %s\nsize %d\ncrc %08x\n" % (name, len(base), zlib.crc32(base))
    text += "".join("@ %d %d %s\n" % (o, d, i.hex() or "-") for o, d, i in hunks)
    with open(os.path.join(folder, name.rsplit(".", 1)[0] + ".binpatch"), "w", newline="\n") as f:
        f.write(text)
    return apply(base, hunks)


def hide(base):
    """Draws nothing of a one-piece model, but keeps it solid (collision is stored apart): every strip corner = vertex 0."""
    start = base.index(b"VBUF")
    nv, ns = struct.unpack_from("<2I", base, start + 4 + 24)
    return [(start + 4 + 40 + nv * 36, ns * 2, b"\0" * (ns * 2))]


def write_all(evo, data, folder):
    """All fixes from the extracted archives in `data` into the mod folder."""
    def game_file(name):
        for d in sorted(os.listdir(data)):
            p = os.path.join(data, d, name)
            if os.path.exists(p):
                with open(p, "rb") as f:
                    return f.read()
        raise FileNotFoundError(name)

    base = game_file("VHABRAMS_M1A1.EVO")
    out = {"VHABRAMS_M1A1.EVO": write(base, "VHABRAMS_M1A1.EVO", folder, abrams(evo, base))}
    base = game_file("BH_BODGEPLATE.EVO")                    # bare blue plate in the air at Mission 1's landing zone
    out["BH_BODGEPLATE.EVO"] = write(base, "BH_BODGEPLATE.EVO", folder, hide(base))
    base = game_file(LANDROVER)
    out[LANDROVER] = write(base, LANDROVER, folder, landrover(evo, base))
    assert len(evo.read(out[LANDROVER])) == 18

    def rows(table):
        with open(os.path.join(data, "catalog", table), encoding="latin-1") as f:
            return [[c.strip() for c in line.split(",")] for line in f if line.strip()]
    landrover_tables(rows, folder)
    for model, values in HANDLING.items():
        name = model + ".DYN"
        base = game_file(name)
        out[name] = write(base, name, folder, handling(base, *values))
    return out
