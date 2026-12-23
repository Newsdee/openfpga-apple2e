#!/usr/bin/env node
// Byte-parity gate for the a2o editor's pack/unpack port (M6d).
//
// The editor (a2o_editor.html) re-implements the .a2o packer in JS so it can
// pack live in the browser. This harness extracts that pure packer region by
// text markers, packs a shared INI corpus in JS, runs the same corpus through
// a2o_pack.py (test_a2o_parity.py), and compares bytes: accept => identical
// hex, reject => both reject. It guards the JS port against drift from the
// Python reference (whose rules the RTL loader mirrors).
//
// Python executable: override with the A2O_PYTHON env var (default is the
// MSYS2 UCRT64 python - the Windows python/python3 stubs are blocked here).
//
// Run (cwd-independent; node + python, no other deps):
//   node tools/test_a2o_parity.js
// Exit 0 = parity holds. Markers are stable anchors; if the editor's pure
// packer region moves, update the two findIndex() strings below.
const fs = require('fs');
const path = require('path');
const { execFileSync } = require('child_process');
const EDITOR = path.join(__dirname, 'a2o_editor.html');
const PYHELPER = path.join(__dirname, 'test_a2o_parity.py');
const PYTHON = process.env.A2O_PYTHON || 'C:/msys64/ucrt64/bin/python.exe';

const html = fs.readFileSync(EDITOR, 'utf8');
const lines = html.split(/\r?\n/);
const startIdx = lines.findIndex(l => l.includes('const MAGIC = [0x41, 0x32];'));
const endIdx = lines.findIndex(l => l.includes('// ---- model + UI'));
if (startIdx < 0 || endIdx < 0 || endIdx <= startIdx) { console.log('EXTRACT FAIL markers'); process.exit(2); }
const region = lines.slice(startIdx, endIdx).join('\n');
let M;
try { M = new Function(region + '\n;return {parseText,pack,unpack,VERSION,VERSION_3};')(); }
catch (e) { console.log('JS EVAL FAIL: ' + e.message); process.exit(2); }

function cmdPage(n){ let s = '[P]\n'; for (let i=1;i<=n;i++) s += 'Cmd' + String(i).padStart(2,'0') + ' = ' + String.fromCharCode(64+i) + '\n'; return s; }
const corpus = [
  {name:'small_v2',  text:'[D]\nUp = K\n',        version:2},
  {name:'cmd12_v2',  text:cmdPage(12),            version:2},
  {name:'cmd12_v3',  text:cmdPage(12),            version:3},
  {name:'cmd13_v2',  text:cmdPage(13),            version:2},
  {name:'cmd13_v3',  text:cmdPage(13),            version:3},
  {name:'twokey_v2', text:'[P]\nTalk = T G\n',    version:2},
  {name:'seq_v3',    text:'[P]\nSeq = A B C\n',   version:3},
];
const js = corpus.map(it => {
  try { const m = M.parseText(it.text, it.version); const b = M.pack(m, it.version);
        return {hex: Buffer.from(b).toString('hex').toUpperCase(), err:null}; }
  catch(e){ return {hex:null, err:String(e && e.message || e)}; }
});
const py = JSON.parse(execFileSync(PYTHON, [PYHELPER],
   {input: JSON.stringify(corpus), maxBuffer: 1e7}).toString());
let fail = 0;
for (let i=0;i<corpus.length;i++){
  const a=js[i], b=py[i];
  if ((a.err===null)!==(b.err===null)) { console.log('MISMATCH '+corpus[i].name+': jsErr=['+a.err+'] pyErr=['+b.err+']'); fail++; }
  else if (a.err===null && a.hex!==b.hex) { console.log('MISMATCH '+corpus[i].name+':\n  js='+a.hex+'\n  py='+b.hex); fail++; }
  else console.log('OK '+corpus[i].name+(a.err===null? ' ('+String(a.hex.length/2)+' bytes)':' rejected-both'));
}
console.log(fail===0 ? 'A2O PARITY PASS ('+corpus.length+' cases)' : 'A2O PARITY FAIL ('+fail+' mismatches)');
process.exit(fail===0?0:1);