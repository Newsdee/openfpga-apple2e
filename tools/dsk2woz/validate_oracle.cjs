// validate_oracle.cjs - host-encoder oracle checks
// (PLAN_DSK_WOZ_IMPORT_2026-11-27 section 1)
//
// 1. MiniReplay .do / .dsk (DOS order) / .po (ProDOS order) must all encode
//    to ONE 234,496-byte WOZ with stored CRC 7A0A3158, and its entire TRKS
//    chunk (offset 256..EOF, including padding) must match the independent
//    CiderPress II 1.2.0 reference `Mini Replay v1.1.woz`.
// 2. Regenerates the marker disk and checks DOS/ProDOS encodings agree.
//
// Usage: node validate_oracle.cjs
// Fixture dir (READ-ONLY): E:\Emuls\AppleII\MiniReplay
'use strict';
const fs = require('node:fs');
const path = require('node:path');
const { crc32 } = require('node:zlib');
const encode = require('./dsk-to-woz.cjs');

const FIX = 'E:/Emuls/AppleII/MiniReplay';
let fails = 0;
function check(name, ok, extra = '') {
  console.log(`${ok ? 'PASS' : 'FAIL'} ${name}${extra ? ' ' + extra : ''}`);
  if (!ok) fails++;
}

const ref = fs.readFileSync(path.join(FIX, 'Mini Replay v1.1.woz'));
const doImg = fs.readFileSync(path.join(FIX, 'Mini Replay v1.1.do'));
const dskImg = fs.readFileSync(path.join(FIX, 'Mini Replay v1.1.dsk'));
const poImg = fs.readFileSync(path.join(FIX, 'Mini Replay v1.1.po'));

check('fixture sizes 143360', doImg.length === 143360 && dskImg.length === 143360 && poImg.length === 143360,
  `do=${doImg.length} dsk=${dskImg.length} po=${poImg.length}`);
check('.do and .dsk identical (DOS order)', doImg.equals(dskImg));

const wozDo = encode(doImg, 'dos');
const wozPo = encode(poImg, 'prodos');

check('encoded size 234496', wozDo.length === 234496 && wozPo.length === 234496,
  `dos=${wozDo.length} po=${wozPo.length}`);
check('DOS and ProDOS encodings identical', wozDo.equals(wozPo));
check('stored CRC = 7A0A3158', wozDo.readUInt32LE(8) === 0x7a0a3158,
  `got ${wozDo.readUInt32LE(8).toString(16).toUpperCase()}`);
check('CRC field matches recomputed crc32(12..EOF)',
  wozDo.readUInt32LE(8) === crc32(wozDo.subarray(12)) >>> 0);
// CiderPress is not a whole-container golden: it appends an optional META
// chunk and clears write protect. Parse the reference's chunk list and
// compare the ENTIRE TRKS chunk (including padding) by its own length.
function trksChunk(buf) {
  let at = 12;
  while (at + 8 <= buf.length) {
    const id = buf.toString('latin1', at, at + 4);
    const len = buf.readUInt32LE(at + 4);
    if (id === 'TRKS') return buf.subarray(at + 8, at + 8 + len);
    at += 8 + len;
  }
  return null;
}
const refChunks = (() => { const c = []; let at = 12;
  while (at + 8 <= ref.length) { const id = ref.toString('latin1', at, at + 4);
    const len = ref.readUInt32LE(at + 4); c.push(`${id}@${at}(${len})`); at += 8 + len; } return c; })();
console.log(`info: reference chunks ${refChunks.join(' ')}, size ${ref.length}`);
const trksOurs = trksChunk(wozDo);
const trksRef = trksChunk(ref);
check('TRKS chunk found in both', trksOurs !== null && trksRef !== null,
  `ours=${trksOurs && trksOurs.length} ref=${trksRef && trksRef.length}`);
check('entire TRKS chunk (incl. padding) matches CiderPress reference',
  trksOurs !== null && trksRef !== null && trksOurs.equals(trksRef));
if (trksOurs && trksRef && !trksOurs.equals(trksRef)) {
  for (let i = 0; i < Math.min(trksOurs.length, trksRef.length); i++)
    if (trksOurs[i] !== trksRef[i]) { console.log(`  first diff at TRKS byte ${i} (file offset ${256 + i}): ours ${trksOurs[i]} ref ${trksRef[i]}`); break; }
}

// Marker disk (regenerate into out/ for the RTL testbenches).
const { execFileSync } = require('node:child_process');
execFileSync(process.execPath, [path.join(__dirname, 'gen_marker.cjs'), path.join(__dirname, 'out')], { stdio: 'inherit' });
const m1 = fs.readFileSync(path.join(__dirname, 'out/marker_dos.dsk'));
const m2 = fs.readFileSync(path.join(__dirname, 'out/marker_prodos.po'));
check('marker encodings identical', encode(m1, 'dos').equals(encode(m2, 'prodos')));
check('marker WOZ matches stored golden',
  encode(m1, 'dos').equals(fs.readFileSync(path.join(__dirname, 'out/marker_expected.woz'))));

console.log(fails === 0 ? 'ORACLE ALL CHECKS PASSED' : `ORACLE FAILURES: ${fails}`);
process.exit(fails === 0 ? 0 : 1);
