// compare_heuristics.cjs - evaluate the shipped word-0 boot-signature check
// vs the expert VTOC/VDH/catalog-chain heuristic over a corpus of real
// 143360-byte Apple II disk images. Read-only; prints a table.
'use strict';
const fs = require('node:fs');
const path = require('node:path');

const roots = [
  'E:/Emuls/AppleII/BestOf AppleII/Release v0.4',
  'E:/Emuls/AppleII/BestOf AppleII/nib_write_test',
  'E:/Emuls/AppleII/MiniReplay',
  'E:/Emuls/AppleII/HDV',
];
const files = [];
function walk(d) {
  let ents; try { ents = fs.readdirSync(d, { withFileTypes: true }); } catch { return; }
  for (const e of ents) {
    const p = path.join(d, e.name);
    if (e.isDirectory()) walk(p);
    else if (/\.(dsk|do|po)$/i.test(e.name)) {
      try { if (fs.statSync(p).size === 143360) files.push(p); } catch {}
    }
  }
}
for (const r of roots) walk(r);

const DOS = [0,7,14,6,13,5,12,4,11,3,10,2,9,1,8,15];
const PRO = [0,8,1,9,2,10,3,11,4,12,5,13,6,14,7,15];

function vtocOkAt(b, off) {
  if (off + 0x40 > b.length) return false;
  return b[off+1] === 17 && b[off+2] === 15 &&
         (b[off+3] === 3 || b[off+3] === 2 || b[off+3] === 4) &&
         b[off+0x27] === 0x7A &&
         (b[off+0x31] === 1 || b[off+0x31] === 0xFF) &&
         b[off+0x34] === 35 && b[off+0x35] === 16 &&
         b[off+0x36] === 0 && b[off+0x37] === 1;
}
// catalog-chain discriminator at the sector following the VTOC sector
// in the given file: DOS order -> last catalog sector, link 0,0;
// ProDOS order -> mid-chain catalog sector, link 17,nonzero (or any nonzero
// plausible T/S link 13..20 track / sector<16).
function chainHint(b, off) {
  const n = off + 0x100; // next file sector
  if (n + 3 > b.length) return '?';
  const t = b[n+1], s = b[n+2];
  if (t === 0 && s === 0) return 'DOS-chain';
  if (t === 17 && s >= 1 && s <= 15) return 'PO-chain';
  return `?(${t},${s})`;
}
function vdhAt(b, off) { // ProDOS VDH: storage-type nibble 0xF + name checks
  if (off + 0x30 > b.length) return false;
  const st = b[off+4]; // header starts at +4 per expert (address/len prefix)
  if ((st & 0xF0) !== 0xF0) return false;
  const len = st & 0x0F;
  if (len < 1 || len > 15) return false;
  const c0 = b[off+5];
  return c0 >= 0x41 && c0 <= 0x5A; // name starts A-Z
}

console.log('file'.padEnd(52), 'ext', 'myW0', 'vtoc@11000', 'chain', 'VDH@400(po)', 'VDH-do-reinterp');
let nMy = 0, nVtoc = 0, disagree = 0;
for (const f of files) {
  const b = fs.readFileSync(f);
  const ext = path.extname(f).toLowerCase();
  const myW0 = b.readUInt32BE(0) === 0x0138b003; // shipped check (word0, [31:24] first)
  const vtoc = vtocOkAt(b, 0x11000);
  const chain = vtoc ? chainHint(b, 0x11000) : '-';
  // ProDOS VDH candidates: .po-order block 2 = file offset 0x400; for a
  // DOS-order file of a ProDOS disk, block 2 = ProDOS logical sectors 4,5:
  // sector 4 -> DOS file index? physical(prod^-1[4])=2 -> DOS index DOS[2]=14
  // -> 0xE00; sector 5 -> physical 10 -> DOS index DOS[10]=10 -> 0xA00.
  const vdhPo = vdhAt(b, 0x400);
  const vdhDo = vdhAt(b, 0xE00);
  if (myW0) nMy++;
  if (vtoc) nVtoc++;
  console.log(path.basename(f).slice(0, 50).padEnd(52), ext.padEnd(4),
    (myW0 ? 'PO ' : '.  '), (vtoc ? 'DOS33' : '.    '), chain.padEnd(10),
    (vdhPo ? 'PO ' : '.  '), (vdhDo ? 'DO ' : '.  '));
}
console.log(`\ntotal ${files.length}: boot-sig(PO)=${nMy}, valid-VTOC(DOS3.3)=${nVtoc}`);
