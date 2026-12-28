#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Generate & strictly verify 2 offline 32-voice DX7 starter banks (64 voices)
from the authentic FM6_FACTORY[8] and FM6_ROM[16] tables in this repository.
Outputs base64-encoded 4096-byte packed VMEM banks for web/webapp/studio/index.html."""
import base64
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

OPMAX = [99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 3, 3, 7, 3, 7, 99, 1, 31, 99, 14]
VMAX  = [99, 99, 99, 99, 99, 99, 99, 99, 31, 7, 1, 99, 99, 99, 99, 1, 5, 7, 48]


def clamp(v, lo, hi):
    return lo if v < lo else (hi if v > hi else v)


def sanitize_155(v):
    out = list(v[:155])
    while len(out) < 155:
        out.append(0)
    for i in range(126):
        out[i] = clamp(out[i], 0, OPMAX[i % 21])
    for i in range(126, 145):
        out[i] = clamp(out[i], 0, VMAX[i - 126])
    for i in range(145, 155):
        c = out[i] & 0x7F
        out[i] = c if 32 <= c <= 126 else 32
    return out


def unpack_128_to_155(b):
    v = [0] * 155
    for k in range(6):
        o = b[k * 17:(k + 1) * 17]
        d = k * 21
        for i in range(11):
            v[d + i] = o[i] & 0x7F
        v[d + 11] = o[11] & 3
        v[d + 12] = (o[11] >> 2) & 3
        v[d + 13] = o[12] & 7
        v[d + 20] = (o[12] >> 3) & 15
        v[d + 14] = o[13] & 3
        v[d + 15] = (o[13] >> 2) & 7
        v[d + 16] = o[14] & 0x7F
        v[d + 17] = o[15] & 1
        v[d + 18] = (o[15] >> 1) & 31
        v[d + 19] = o[16] & 0x7F
    for i in range(9):
        v[126 + i] = b[102 + i] & 0x7F
    v[134] &= 31
    v[135] = b[111] & 7
    v[136] = (b[111] >> 3) & 1
    for i in range(4):
        v[137 + i] = b[112 + i] & 0x7F
    v[141] = b[116] & 1
    v[142] = (b[116] >> 1) & 7
    v[143] = (b[116] >> 4) & 7
    v[144] = b[117] & 0x7F
    for i in range(10):
        v[145 + i] = b[118 + i] & 0x7F
    return sanitize_155(v)


def pack_155_to_128(v):
    v = sanitize_155(v)
    b = bytearray(128)
    for k in range(6):
        o = k * 21
        d = k * 17
        for i in range(11):
            b[d + i] = v[o + i] & 0x7F
        b[d + 11] = (v[o + 11] & 3) | ((v[o + 12] & 3) << 2)
        b[d + 12] = (v[o + 13] & 7) | ((v[o + 20] & 15) << 3)
        b[d + 13] = (v[o + 14] & 3) | ((v[o + 15] & 7) << 2)
        b[d + 14] = v[o + 16] & 0x7F
        b[d + 15] = (v[o + 17] & 1) | ((v[o + 18] & 31) << 1)
        b[d + 16] = v[o + 19] & 0x7F
    for i in range(9):
        b[102 + i] = v[126 + i] & 0x7F
    b[110] &= 31
    b[111] = (v[135] & 7) | ((v[136] & 1) << 3)
    for i in range(4):
        b[112 + i] = v[137 + i] & 0x7F
    b[116] = (v[141] & 1) | ((v[142] & 7) << 1) | ((v[143] & 7) << 4)
    b[117] = v[144] & 0x7F
    for i in range(10):
        b[118 + i] = v[145 + i] & 0x7F
    return bytes(b)


def parse_fm6_factory():
    txt = (ROOT / "build" / "gen" / "felucca_fm6.h").read_text(encoding="utf-8")
    m = re.search(r"FM6_FACTORY\[\d+\]\[128\][^{]*=\s*\{(.*?)\n\};", txt, re.S)
    assert m, "FM6_FACTORY not found"
    body = re.sub(r"/\*.*?\*/", "", m.group(1), flags=re.S)
    blocks = re.findall(r"\{([0-9xXa-fA-F,\s]+)\}", body)
    out = []
    for blk in blocks:
        vals = [int(x, 0) & 0x7F for x in re.findall(r"0x[0-9a-fA-F]+|\d+", blk)]
        if len(vals) == 128:
            out.append(bytes(vals))
    assert len(out) == 8, f"Expected 8 FM6_FACTORY patches, got {len(out)}"
    return out


def parse_fm6_rom():
    txt = (ROOT / "firmware" / "src" / "eng_fm6_rom.h").read_text(encoding="utf-8")
    body = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
    m = re.search(r"FM6_ROM\[\]\s*RES2_FM6\s*=\s*\{(.*)\};", body, re.S)
    assert m, "FM6_ROM[] not found"
    def OP(r1, r2, r3, r4, l1, l2, l3, l4, bp, ld, rd, lc, rc, rs, am, kv, ol, cr, fi, dt):
        return [r1, r2, r3, r4, l1, l2, l3, l4, bp, ld, rd, lc, rc, rs, am, kv, ol, 0, cr, fi, dt + 7]
    def OPX(r1, r2, r3, r4, l1, l2, l3, l4, bp, ld, rd, lc, rc, rs, am, kv, ol, cr, fi, dt):
        return [r1, r2, r3, r4, l1, l2, l3, l4, bp, ld, rd, lc, rc, rs, am, kv, ol, 1, cr, fi, dt + 7]
    OP_OFF = OP(99, 99, 99, 99, 99, 99, 99, 0, 39, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0)
    def PEG(r1, r2, r3, r4, l1, l2, l3, l4):
        return ([r1, r2, r3, r4], [l1, l2, l3, l4])
    PEG_FLAT = PEG(99, 99, 99, 99, 50, 50, 50, 50)
    def LFO(spd, dly, pmd, amd, sync, wave, pms):
        return (spd, dly, pmd, amd, sync, wave, pms)
    NO_LFO = LFO(35, 0, 0, 0, 1, 0, 0)
    def VOICE(o1, o2, o3, o4, o5, o6, peg, alg, fb, oks, lfo, name):
        ops = [o1, o2, o3, o4, o5, o6]
        v = [0] * 155
        for n in range(1, 7):
            dst = (6 - n) * 21
            for i in range(21):
                v[dst + i] = ops[n - 1][i]
        for i in range(4):
            v[126 + i] = peg[0][i]
            v[130 + i] = peg[1][i]
        v[134] = alg - 1
        v[135] = fb
        v[136] = oks
        for i in range(7):
            v[137 + i] = lfo[i]
        v[144] = 24
        for i in range(10):
            v[145 + i] = ord(name[i]) if i < len(name) else 32
        return pack_155_to_128(v)
    ns = {"OP": OP, "OPX": OPX, "OP_OFF": OP_OFF, "PEG": PEG, "PEG_FLAT": PEG_FLAT,
          "LFO": LFO, "NO_LFO": NO_LFO, "VOICE": VOICE}
    raw_items = m.group(1).strip()
    out = list(eval("[" + raw_items + "]", {"__builtins__": {}}, ns))
    assert len(out) == 16, f"Expected 16 FM6_ROM patches, got {len(out)}"
    return out


CARRIERS = {
    0: 0x05, 1: 0x05, 2: 0x09, 3: 0x09, 4: 0x15, 5: 0x15, 6: 0x12, 7: 0x12,
    8: 0x12, 9: 0x09, 10: 0x09, 11: 0x15, 12: 0x15, 13: 0x09, 14: 0x09, 15: 0x15,
    16: 0x15, 17: 0x01, 18: 0x01, 19: 0x01, 20: 0x15, 21: 0x1F, 22: 0x1F, 23: 0x1F,
    24: 0x1F, 25: 0x13, 26: 0x13, 27: 0x09, 28: 0x15, 29: 0x15, 30: 0x1F, 31: 0x3F,
}


def tweak_voice(pk, name, fb_d=0, mod_ol_d=0, mod_fc_d=0, car_det_spread=0,
                atk_d=0, rel_d=0, lfs_set=None, lpmd_set=None, trnsp_d=0, alg_set=None):
    v = unpack_128_to_155(pk)
    if alg_set is not None:
        v[134] = clamp(alg_set, 0, 31)
    v[135] = clamp(v[135] + fb_d, 0, 7)
    v[144] = clamp(v[144] + trnsp_d, 0, 48)
    if lfs_set is not None:
        v[137] = clamp(lfs_set, 0, 99)
    if lpmd_set is not None:
        v[139] = clamp(lpmd_set, 0, 99)
    cmask = CARRIERS.get(v[134], 0x01)
    spread = [0, 1, -1, 2, -2, 3]
    si = 0
    for k in range(6):
        o = k * 21
        is_car = bool((cmask >> (5 - k)) & 1)
        if is_car:
            v[o + 20] = clamp(v[o + 20] + spread[si % 6] * car_det_spread, 0, 14)
            v[o + 0] = clamp(v[o + 0] + atk_d, 0, 99)
            v[o + 3] = clamp(v[o + 3] + rel_d, 0, 99)
            si += 1
        else:
            v[o + 16] = clamp(v[o + 16] + mod_ol_d, 0, 99)
            if v[o + 17] == 0:
                v[o + 18] = clamp(v[o + 18] + mod_fc_d, 0, 31)
    for i in range(10):
        v[145 + i] = ord(name[i]) if i < len(name) else 32
    return pack_155_to_128(v)


def verify_bank(voices, label):
    assert len(voices) == 32, f"{label}: expected 32 voices"
    for idx, pk in enumerate(voices):
        assert len(pk) == 128, f"{label}[{idx}]: bad length"
        assert all(0 <= b <= 127 for b in pk), f"{label}[{idx}]: non-7bit byte"
        nm = bytes(pk[118:128]).decode("ascii")
        assert all(32 <= ord(c) <= 126 for c in nm), f"{label}[{idx}]: bad name {nm!r}"
        # round-trip check
        rt = pack_155_to_128(unpack_128_to_155(pk))
        assert rt == pk, f"{label}[{idx}] ({nm}): pack/unpack mismatch"
    print(f"OK {label}: 32/32 verified DX7 VMEM voices")


def main():
    fac = parse_fm6_factory()
    rom = parse_fm6_rom()
    all24 = fac + rom

    bank1 = list(all24) + [
        tweak_voice(fac[0], "PIANO HYB", fb_d=1, mod_ol_d=8, mod_fc_d=1, car_det_spread=2, rel_d=-4),
        tweak_voice(fac[0], "WARM RHODE", fb_d=0, mod_ol_d=-6, car_det_spread=1, lfs_set=34, lpmd_set=8),
        tweak_voice(rom[2], "LATELY BAS", fb_d=2, mod_ol_d=10, rel_d=10),
        tweak_voice(rom[4], "VIBRAPHONE", mod_ol_d=-8, rel_d=-16, lfs_set=42, lpmd_set=10),
        tweak_voice(fac[4], "ANALOG PAD", fb_d=1, mod_ol_d=6, car_det_spread=3, atk_d=-10, rel_d=-8),
        tweak_voice(rom[3], "CELESTA", mod_ol_d=-6, trnsp_d=12, rel_d=-12),
        tweak_voice(rom[12], "BREATH FLT", fb_d=2, mod_ol_d=5, atk_d=-8, lfs_set=38, lpmd_set=12),
        tweak_voice(rom[10], "KOTO PLUCK", fb_d=2, mod_ol_d=12, mod_fc_d=1, rel_d=8),
    ]

    bank2 = [
        tweak_voice(fac[0], "DX7 EP 2", fb_d=1, mod_ol_d=4, car_det_spread=1),
        tweak_voice(rom[0], "SWEET TINE", mod_ol_d=-10, rel_d=-6, lfs_set=28, lpmd_set=6),
        tweak_voice(rom[0], "BARK EP", fb_d=3, mod_ol_d=12, mod_fc_d=0, rel_d=6),
        tweak_voice(fac[0], "GLASS EP", mod_ol_d=-4, mod_fc_d=2, car_det_spread=2, rel_d=-8),
        tweak_voice(rom[5], "FUNK CLAV", fb_d=2, mod_ol_d=10, rel_d=12),
        tweak_voice(rom[5], "MUTED CLAV", fb_d=1, mod_ol_d=-6, rel_d=18),
        tweak_voice(rom[6], "JAZZ DRAW", fb_d=1, mod_ol_d=-8, lfs_set=48, lpmd_set=8),
        tweak_voice(rom[6], "GOSPEL ORG", fb_d=2, mod_ol_d=8, car_det_spread=2, lfs_set=58, lpmd_set=14),
        tweak_voice(fac[6], "SOFT FLUTE", mod_ol_d=-12, atk_d=-6, rel_d=-8),
        tweak_voice(fac[6], "PIPE ORGAN", fb_d=1, mod_ol_d=6, trnsp_d=0, rel_d=-10),
        tweak_voice(rom[14], "SUB FM BAS", fb_d=0, mod_ol_d=-14, trnsp_d=-12, rel_d=6),
        tweak_voice(rom[14], "ACID FM BS", fb_d=3, mod_ol_d=14, rel_d=8),
        tweak_voice(rom[2], "PUNCH BASS", fb_d=2, mod_ol_d=6, rel_d=14),
        tweak_voice(fac[2], "DEEP FM BS", mod_ol_d=-8, trnsp_d=-12, rel_d=-4),
        tweak_voice(fac[2], "WOOD BASS", mod_ol_d=-4, mod_fc_d=-1, rel_d=10),
        tweak_voice(rom[2], "PLUCK BASS", fb_d=1, mod_ol_d=10, mod_fc_d=1, rel_d=16),
        tweak_voice(fac[5], "SOFT MARIM", mod_ol_d=-10, rel_d=-8),
        tweak_voice(rom[11], "WARM KALIM", mod_ol_d=-8, rel_d=-10),
        tweak_voice(rom[13], "ISLAND STL", mod_ol_d=6, car_det_spread=2, rel_d=-6),
        tweak_voice(rom[15], "DEEP CHIME", mod_ol_d=-4, trnsp_d=-12, rel_d=-12),
        tweak_voice(fac[1], "ICE BELL", mod_ol_d=4, mod_fc_d=2, trnsp_d=12, rel_d=-10),
        tweak_voice(rom[10], "SILK HARP", mod_ol_d=-6, car_det_spread=2, rel_d=-14),
        tweak_voice(fac[7], "NYLON MUTE", mod_ol_d=-8, rel_d=10),
        tweak_voice(rom[7], "LUSH STRGS", mod_ol_d=-6, car_det_spread=3, atk_d=-14, rel_d=-14),
        tweak_voice(rom[8], "MIST PAD", mod_ol_d=-10, car_det_spread=3, atk_d=-18, rel_d=-18),
        tweak_voice(fac[4], "WARM CHOIR", mod_ol_d=-4, car_det_spread=2, atk_d=-12, rel_d=-12),
        tweak_voice(rom[8], "SHIMR PAD", mod_ol_d=6, mod_fc_d=2, car_det_spread=3, atk_d=-16, rel_d=-16),
        tweak_voice(rom[7], "TAPE STRGS", fb_d=1, mod_ol_d=-2, car_det_spread=4, lfs_set=22, lpmd_set=10),
        tweak_voice(rom[1], "WARM BRASS", fb_d=1, mod_ol_d=-6, atk_d=-8, rel_d=-6),
        tweak_voice(fac[3], "SYN BRASS", fb_d=2, mod_ol_d=8, car_det_spread=2, atk_d=-4),
        tweak_voice(rom[9], "SOFT LEAD", mod_ol_d=-10, car_det_spread=1, lfs_set=44, lpmd_set=10),
        tweak_voice(rom[12], "SOLO FLUTE", mod_ol_d=-6, atk_d=-4, lfs_set=40, lpmd_set=14),
    ]

    verify_bank(bank1, "DX7 Factory Classics (32)")
    verify_bank(bank2, "DX7 Studio Keys & Atmos (32)")

    out = {
        "banks": [
            {"id": "classics", "name": "DX7 Factory Classics (32)", "b64": base64.b64encode(b"".join(bank1)).decode("ascii")},
            {"id": "studio",   "name": "DX7 Studio Keys & Atmos (32)", "b64": base64.b64encode(b"".join(bank2)).decode("ascii")},
        ]
    }
    dst = ROOT / "build" / "gen" / "dx7_banks.json"
    dst.write_text(json.dumps(out, indent=2), encoding="utf-8")
    print(f"Wrote {dst} ({dst.stat().st_size} B)")


if __name__ == "__main__":
    main()
