// gen_marker.cjs - redistributable marker-disk generator for the DSK->WOZ
// RTL converter tests (PLAN_DSK_WOZ_IMPORT_2026-11-27 section 1).
//
// Every track/physical-sector/byte-offset has distinct content, so a wrong
// sector-order table or a wrong source address shows up as a bit mismatch.
// Derives BOTH input orders (DOS .dsk and ProDOS .po) from the same logical
// sector content, so the two encoded WOZ images must be byte-identical.
//
// Usage: node gen_marker.cjs <outdir>
//   writes marker_dos.dsk, marker_prodos.po, marker_expected.woz,
//          marker_src.hex (35840 32-bit words), marker_woz.hex (58624 words)
// Word hex format matches the SDRAM store order: [31:24] = first file byte.
'use strict';
const fs = require('node:fs');
const path = require('node:path');
const encode = require('./dsk-to-woz.cjs');

const ORDER = {
  dos: [0, 7, 14, 6, 13, 5, 12, 4, 11, 3, 10, 2, 9, 1, 8, 15],
  prodos: [0, 8, 1, 9, 2, 10, 3, 11, 4, 12, 5, 13, 6, 14, 7, 15],
};

// Logical content of physical sector `phys` on track `t` (256 bytes).
// Distinct for every (t, phys, i); exercises all byte values.
function sectorContent(t, phys) {
  const b = Buffer.alloc(256);
  for (let i = 0; i < 256; i++)
    b[i] = (t * 7 + phys * 31 + i * 13 + ((i * 29) >> 3) + ((t ^ phys) << 1)) & 0xff;
  return b;
}

function buildFile(layout) {
  const buf = Buffer.alloc(143360);
  for (let t = 0; t < 35; t++)
    for (let phys = 0; phys < 16; phys++) {
      const fileIdx = ORDER[layout][phys];   // encoder: source index for physical id
      sectorContent(t, phys).copy(buf, t * 4096 + fileIdx * 256);
    }
  return buf;
}

function wordsHex(buf) {
  const lines = [];
  for (let i = 0; i < buf.length; i += 4) {
    const w = (((buf[i] << 24) | (buf[i + 1] << 16) | (buf[i + 2] << 8) | buf[i + 3]) >>> 0);
    lines.push(w.toString(16).padStart(8, '0'));
  }
  return lines.join('\n') + '\n';
}

const outdir = process.argv[2];
if (!outdir) throw Error('Usage: node gen_marker.cjs <outdir>');
fs.mkdirSync(outdir, { recursive: true });

const dos = buildFile('dos');
const po = buildFile('prodos');
const wozDos = encode(dos, 'dos');
const wozPo = encode(po, 'prodos');
if (!wozDos.equals(wozPo)) throw Error('marker: DOS-order and ProDOS-order WOZ differ');

// Detection fixtures. 2026-12-05 policy change (TASK_prodos_dsk_import_
// findings): the ProDOS boot signature is diagnostic-only - the boot block
// sits at file block 0 in BOTH order permutations, so a DOS-ordered ProDOS
// image carries it too (ID2/MousePaint class). VDH directory evidence
// decides; the signature alone keeps the slot default.
//  forced:     DOS-layout source + signature at word 0, no VDH anywhere
//              -> default stands (DOS for a DO slot); expected = the
//              DOS-order encoding of the patched source.
//  vdhdo_sig:  forced + valid VDH at the DOS-order location (0xB00)
//              -> DOS encoding (dbg_detect 4). The ID2/MousePaint case.
//  vdhpo_sig:  forced + valid VDH at the PO-order location (0x400)
//              -> ProDOS encoding (dbg_detect 3).
const forced = Buffer.from(dos);
Buffer.from([0x01, 0x38, 0xb0, 0x03]).copy(forced, 0);
const wozForced = encode(forced, 'prodos');
const wozForcedDos = encode(forced, 'dos');
if (wozForced.equals(wozForcedDos)) throw Error('forced fixture does not discriminate orders');

fs.writeFileSync(path.join(outdir, 'marker_dos.dsk'), dos);
fs.writeFileSync(path.join(outdir, 'marker_prodos.po'), po);
fs.writeFileSync(path.join(outdir, 'marker_expected.woz'), wozDos);
fs.writeFileSync(path.join(outdir, 'marker_src.hex'), wordsHex(dos));
fs.writeFileSync(path.join(outdir, 'marker_src_prodos.hex'), wordsHex(po));
fs.writeFileSync(path.join(outdir, 'marker_woz.hex'), wordsHex(wozDos));
fs.writeFileSync(path.join(outdir, 'marker_src_forced.hex'), wordsHex(forced));
fs.writeFileSync(path.join(outdir, 'marker_woz_forced.hex'), wordsHex(wozForced));
fs.writeFileSync(path.join(outdir, 'marker_woz_forceddos.hex'), wordsHex(wozForcedDos));

// VDH-detect fixtures (no boot signature; synthetic volume directory header,
// standard ProDOS layout: storage/namelen at block+4, entry length at +0x23):
//  vdhpo: valid VDH at the ProDOS-order block-2 location (0x400) -> the RTL
//         detector must decide ProDOS (dbg_detect 3).
//  vdhdo: valid VDH at the DOS-order permutation - ProDOS block 2 first half
//         = logical sector 4 = physical sector 8 -> DOS file sector DOS[8]=11
//         = 0xB00 (storage at 0xB04, entry length at 0xB23) -> the detector
//         must decide DOS (dbg_detect 4).
function makeVdh(buf, base) {
  buf[base + 4] = 0xfc;                    // storage type F, name length 12
  buf.write('MYVOLUME', base + 5, 'latin1');
  buf[base + 0x23] = 0x27;                 // entry length
  buf[base + 0x25] = 0x00; buf[base + 0x26] = 0x02;  // block size 512
  return buf;
}
const vdhpo = makeVdh(Buffer.from(dos), 0x400);
const vdhdo = makeVdh(Buffer.from(dos), 0xb00);
const wozVdhPo = encode(vdhpo, 'prodos');
const wozVdhDo = encode(vdhdo, 'dos');
if (encode(vdhpo, 'dos').equals(wozVdhPo)) throw Error('vdhpo fixture does not discriminate orders');
if (encode(vdhdo, 'prodos').equals(wozVdhDo)) throw Error('vdhdo fixture does not discriminate orders');
fs.writeFileSync(path.join(outdir, 'marker_src_vdhpo.hex'), wordsHex(vdhpo));
fs.writeFileSync(path.join(outdir, 'marker_woz_vdhpo.hex'), wordsHex(wozVdhPo));
fs.writeFileSync(path.join(outdir, 'marker_src_vdhdo.hex'), wordsHex(vdhdo));
fs.writeFileSync(path.join(outdir, 'marker_woz_vdhdo.hex'), wordsHex(wozVdhDo));

// Signature + VDH fixtures: the boot signature must not override the VDH
// evidence (ID2/MousePaint class = sig + DO-location VDH -> DOS order).
const vdhdoSig = makeVdh(Buffer.from(forced), 0xb00);
const vdhpoSig = makeVdh(Buffer.from(forced), 0x400);
const wozVdhDoSig = encode(vdhdoSig, 'dos');
const wozVdhPoSig = encode(vdhpoSig, 'prodos');
if (encode(vdhdoSig, 'prodos').equals(wozVdhDoSig))
  throw Error('vdhdo_sig fixture does not discriminate orders');
if (encode(vdhpoSig, 'dos').equals(wozVdhPoSig))
  throw Error('vdhpo_sig fixture does not discriminate orders');
fs.writeFileSync(path.join(outdir, 'marker_src_vdhdo_sig.hex'), wordsHex(vdhdoSig));
fs.writeFileSync(path.join(outdir, 'marker_woz_vdhdo_sig.hex'), wordsHex(wozVdhDoSig));
fs.writeFileSync(path.join(outdir, 'marker_src_vdhpo_sig.hex'), wordsHex(vdhpoSig));
fs.writeFileSync(path.join(outdir, 'marker_woz_vdhpo_sig.hex'), wordsHex(wozVdhPoSig));

// poasdos: the ProDOS-layout source converted in DOS order - the 0.4.8-r2
// raw-slot-unification case G golden (tb_dsk_storage: a remembered legacy
// slot-6 replay must behave exactly like slot 5, i.e. no-evidence source
// -> DOS default table). PLAN_RAW_SLOT_UNIFY_2026-11-29.
const wozPoAsDos = encode(po, 'dos');
if (wozPoAsDos.equals(wozPo)) throw Error('poasdos fixture does not discriminate orders');
fs.writeFileSync(path.join(outdir, 'marker_woz_poasdos.hex'), wordsHex(wozPoAsDos));
console.log(`marker: ${wozDos.length} bytes, CRC ${wozDos.readUInt32LE(8).toString(16).toUpperCase().padStart(8, '0')} -> ${outdir}`);
console.log(`forced: CRC ${wozForcedDos.readUInt32LE(8).toString(16).toUpperCase().padStart(8, '0')} (sig-only fixture: default stands -> DOS-order encode of the patched source, dbg_detect 2)`);
console.log(`vdhpo:  CRC ${wozVdhPo.readUInt32LE(8).toString(16).toUpperCase().padStart(8, '0')} (expect ProDOS-order encode, dbg_detect 3)`);
console.log(`vdhdo:  CRC ${wozVdhDo.readUInt32LE(8).toString(16).toUpperCase().padStart(8, '0')} (expect DOS-order encode, dbg_detect 4)`);
console.log(`vdhdo_sig: CRC ${wozVdhDoSig.readUInt32LE(8).toString(16).toUpperCase().padStart(8, '0')} (sig + DO-location VDH -> DOS encode, dbg_detect 4)`);
console.log(`vdhpo_sig: CRC ${wozVdhPoSig.readUInt32LE(8).toString(16).toUpperCase().padStart(8, '0')} (sig + PO-location VDH -> ProDOS encode, dbg_detect 3)`);
console.log(`poasdos: CRC ${wozPoAsDos.readUInt32LE(8).toString(16).toUpperCase().padStart(8, '0')} (DOS-order encode of the ProDOS-layout source, expect dbg_detect 1)`);
