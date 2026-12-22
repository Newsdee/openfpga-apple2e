#!/usr/bin/env node
// Logic tests for the a2o editor's multi-profile (M6a) code - headless.
//
// The editor (a2o_editor.html) is a browser tool; its profile-management
// functions are DOM-coupled. This harness extracts the profile globals + model
// functions from a2o_editor.html by text markers, runs them against a stub DOM
// and a recorded-state object, and asserts the model logic:
//   add / switch / close / copy-page / deep-copy / fnameFromPath / syncActive /
//   renderTabs. It tests MODEL logic, not event wiring or real rendering -
// those need a browser (see the M5g owner checklist).
//
// The pack/unpack JS<->Python byte parity is a separate gate:
//   node tools/test_a2o_parity.js   (when checked in; else the dev harness).
//
// Run (cwd-independent; node only, no deps):
//   node tools/test_a2o_editor.js
// Exit 0 = all pass. Markers are stable anchors; if M6b/c restructure the
// preview or add profile functions, re-check the four findLine() anchors.
const fs = require('fs');
const path = require('path');
const EDITOR = path.join(__dirname, 'a2o_editor.html');

const html = fs.readFileSync(EDITOR, 'utf8');
const lines = html.split(/\r?\n/);
function findLine(sub, from){
  from = from || 0;
  for (let i = from; i < lines.length; i++) if (lines[i].includes(sub)) return i;
  return -1;
}
const gStart = findLine('let profileVersion = VERSION_3;');
const gEnd   = findLine('let selP = 0, selC = 0, selTarget = 1;');
const fStart = findLine('function syncActive(){');
const fEnd   = findLine('// Key cells in the command list');
if (gStart < 0 || gEnd < 0 || gEnd < gStart || fStart < 0 || fEnd < 0 || fEnd <= fStart){
  console.log('EXTRACT FAIL: gStart=' + gStart + ' gEnd=' + gEnd +
              ' fStart=' + fStart + ' fEnd=' + fEnd +
              ' (a2o_editor.html structure changed - update the anchors)');
  process.exit(2);
}
const globalsSrc = lines.slice(gStart, gEnd + 1).join('\n');
const funcsSrc   = lines.slice(fStart, fEnd).join('\n');

// ---- bookkeeping + assertions (module scope; visible to eval via closure)
let PASS = 0, FAIL = 0; const LOG = [];
function t(name, fn){ try { fn(); PASS++; } catch (e) { FAIL++; LOG.push('FAIL ' + name + ': ' + (e && e.message || e)); } }
function eq(a, b, msg){ if (a !== b) throw new Error((msg ? msg + ': ' : '') + 'expected ' + JSON.stringify(b) + ', got ' + JSON.stringify(a)); }
function ok(c, msg){ if (!c) throw new Error(msg || 'expected truthy'); }

// ---- shared state the stubs record into
const TESTSTATE = { status: [], renders: 0, confirmRet: true, els: {} };

// ---- fake DOM (enough for renderTabs; innerHTML='' clears children)
function makeEl(tag){
  const children = [], lis = {}, classSet = new Set();
  let _html = '';
  const el = {
    tagName: String(tag || 'div').toUpperCase(),
    className: '', textContent: '', title: '', value: '', type: '',
    maxLength: 0, disabled: false, checked: false, placeholder: '',
    style: {}, dataset: {}, children: children,
    appendChild: function(c){ children.push(c); return c; },
    append: function(){ for (let i = 0; i < arguments.length; i++) children.push(arguments[i]); },
    addEventListener: function(ev, fn){ (lis[ev] = lis[ev] || []).push(fn); },
    removeEventListener: function(){},
    querySelector: function(){ return makeEl('div'); },
    querySelectorAll: function(){ return []; },
    replaceWith: function(){},
    focus: function(){}, select: function(){}, blur: function(){}, click: function(){},
    setAttribute: function(){}, getAttribute: function(){ return null; },
    classList: {
      toggle: function(){}, add: function(c){ classSet.add(c); },
      remove: function(c){ classSet.delete(c); }, contains: function(c){ return classSet.has(c); }
    }
  };
  Object.defineProperty(el, 'innerHTML', {
    get: function(){ return _html; },
    set: function(v){ _html = v; if (v === '') children.length = 0; }
  });
  return el;
}

// ---- stubs the extracted code references (module scope, seen by eval)
const $ = function(sel){ return (TESTSTATE.els[sel] = TESTSTATE.els[sel] || makeEl(sel)); };
const document = { createElement: makeEl, addEventListener: function(){}, querySelector: $ };
const VERSION = 2, VERSION_3 = 3, MAX_BYTES = 512, CAPACITY_BYTES = 2048;
const MAX_PAGES = 8, MAX_CMDS = 12, MAX_NAME = 16, MAX_KEYSEQ = 8;
function setStatus(m, e){ TESTSTATE.status.push([m, !!e]); }
function render(){ TESTSTATE.renders++; }
function updateVersionUI(){}
function confirm(){ return TESTSTATE.confirmRet; }

// ---- tests (run inside eval: see extracted globals/funcs + module stubs)
const testCode = `
function mk(label){ return {label:label, mode:'tap', key:0x41, key2:0, multi:false, keys:[]}; }
function mkpg(name, n){ const cmds=[]; for (let i=0;i<n;i++) cmds.push(mk(name+i)); return {name:name, cmds:cmds}; }
function reset(){
  profiles.length = 0;
  profiles.push({name:'mygame', version:3, pages:[{name:'My Game', cmds:[{label:'Climb ladder',mode:'tap',key:0x4B,key2:0,multi:false,keys:[]}]}]});
  activeProf = 0; pages = profiles[0].pages; profileVersion = 3; selP = 0; selC = 0; selTarget = 1;
  TESTSTATE.status.length = 0; TESTSTATE.renders = 0; TESTSTATE.confirmRet = true;
  for (const k in TESTSTATE.els) delete TESTSTATE.els[k];
}

t('initial state', function(){
  reset();
  eq(profiles.length, 1, 'profile count');
  eq(profiles[0].name, 'mygame', 'default name');
  eq(activeProf, 0, 'activeProf');
  ok(pages === profiles[0].pages, 'pages is the live view');
  eq(profileVersion, 3, 'v3 default');
});

t('deepCopyPage deep-copies keys', function(){
  const pg = {name:'P', cmds:[{label:'A', mode:'seq', key:0, key2:0, multi:false, keys:[0x41,0x42]}]};
  const cp = deepCopyPage(pg);
  eq(cp.name, 'P');
  eq(cp.cmds.length, 1);
  ok(cp.cmds !== pg.cmds, 'cmds array is a copy');
  ok(cp.cmds[0] !== pg.cmds[0], 'cmd object is a copy');
  ok(cp.cmds[0].keys !== pg.cmds[0].keys, 'keys array is a copy');
  cp.cmds[0].keys.push(0x43);
  eq(pg.cmds[0].keys.length, 2, 'original keys untouched');
  cp.cmds[0].label = 'Z';
  eq(pg.cmds[0].label, 'A', 'original label untouched');
});

t('fnameFromPath strips extensions', function(){
  eq(fnameFromPath('Dungeon.a2o'), 'Dungeon');
  eq(fnameFromPath('MAP.ini'), 'MAP');
  eq(fnameFromPath('note.txt'), 'note');
  eq(fnameFromPath('X.A2O'), 'X', 'case-insensitive');
  eq(fnameFromPath(''), 'profile', 'empty defaults');
  eq(fnameFromPath('plain'), 'plain', 'no extension kept');
});

t('addProfile(name,version,pages)', function(){
  reset();
  const pg = [mkpg('Pg', 1)];
  addProfile('Test', 3, pg);
  eq(profiles.length, 2, 'profile added');
  eq(activeProf, 1, 'new profile active');
  eq(profiles[1].name, 'Test');
  eq(profileVersion, 3, 'version from arg');
  ok(pages === profiles[1].pages, 'pages relinked');
  eq(TESTSTATE.els['#fname'].value, 'Test', 'fname synced');
  ok(TESTSTATE.renders > 0, 'render called');
});

t('addProfile() defaults', function(){
  reset();
  addProfile();
  eq(profiles.length, 2);
  eq(profiles[1].name, 'Profile 2', 'default name = Profile (len+1)');
  eq(profiles[1].pages.length, 1, 'default one page');
  eq(profiles[1].pages[0].name, 'Page 1');
  eq(profileVersion, 3, 'inherits current version (v3)');
  ok(pages === profiles[1].pages, 'pages relinked');
});

t('switchProfile relinks + resets selection', function(){
  reset();
  addProfile('B', 3, [mkpg('bp', 1)]);
  eq(activeProf, 1);
  selC = 5; selTarget = 2; selP = 0;
  switchProfile(0);
  eq(activeProf, 0);
  ok(pages === profiles[0].pages, 'pages relinked to 0');
  eq(profileVersion, 3, 'version from profile 0');
  eq(selC, 0, 'selC reset');
  eq(selTarget, 1, 'selTarget reset');
  eq(TESTSTATE.els['#fname'].value, 'mygame', 'fname synced');
});

t('switchProfile clamps selP to page count', function(){
  reset();
  addProfile('Big', 3, [mkpg('p1',1), mkpg('p2',1), mkpg('p3',1)]);
  eq(activeProf, 1);
  selP = 2;
  switchProfile(0);
  eq(activeProf, 0);
  eq(pages.length, 1, 'profile 0 has one page');
  eq(selP, 0, 'selP clamped from 2 to 0');
});

t('switchProfile same index is a no-op', function(){
  reset();
  const before = TESTSTATE.renders;
  switchProfile(0);
  eq(TESTSTATE.renders, before, 'no render on no-op switch');
});

t('copyPageTo deep-copies into dest', function(){
  reset();
  addProfile('Dest', 3, [mkpg('d', 1)]);
  switchProfile(0);
  selP = 0;
  copyPageTo(1);
  eq(profiles[1].pages.length, 2, 'dest now two pages');
  eq(profiles[1].pages[1].name, 'My Game', 'copied name');
  ok(profiles[1].pages[1] !== profiles[0].pages[0], 'different objects');
  profiles[1].pages[1].cmds[0].label = 'MUT';
  eq(profiles[0].pages[0].cmds[0].label, 'Climb ladder', 'source untouched');
});

t('copyPageTo collision-safe name', function(){
  reset();
  addProfile('Dest', 3, [{name:'My Game', cmds:[mk('z')]}]);
  switchProfile(0);
  selP = 0;
  copyPageTo(1);
  const nm = profiles[1].pages[1].name;
  ok(nm !== 'My Game', 'name differs from existing');
  eq(nm.indexOf('My Game'), 0, 'name starts with the base');
  eq(nm.length <= MAX_NAME, true, 'name within MAX_NAME');
  eq(profiles[1].pages.length, 2);
});

t('copyPageTo refuses at MAX_PAGES', function(){
  reset();
  const eight = [];
  for (let i = 0; i < 8; i++) eight.push(mkpg('p' + i, 1));
  addProfile('Dest', 3, eight);
  switchProfile(0);
  selP = 0;
  TESTSTATE.status.length = 0;
  copyPageTo(1);
  eq(profiles[1].pages.length, 8, 'no page added');
  ok(TESTSTATE.status.some(function(s){ return s[1] && /already has/.test(s[0]); }), 'error status set');
});

t('copyPageTo to self is ignored', function(){
  reset();
  const before = profiles[0].pages.length;
  copyPageTo(0);
  eq(profiles[0].pages.length, before, 'no copy when dest === active');
});

t('closeProfile removes + keeps active valid', function(){
  reset();
  addProfile('B', 3, [mkpg('b', 1)]);
  addProfile('C', 3, [mkpg('c', 1)]);
  eq(profiles.length, 3);
  closeProfile(2);
  eq(profiles.length, 2);
  eq(activeProf, 1, 'active clamped after closing the last');
  ok(pages === profiles[activeProf].pages, 'relinked');
});

t('closeProfile keeps the active profile when closing an earlier one', function(){
  reset();
  addProfile('B', 3, [mkpg('b', 1)]);
  addProfile('C', 3, [mkpg('c', 1)]);
  closeProfile(0);
  eq(profiles.length, 2);
  eq(activeProf, 1, 'active decremented');
  eq(profiles[activeProf].name, 'C', 'still on C (the active profile, shifted down)');
  ok(pages === profiles[activeProf].pages, 'relinked to the active profile');
});

t('closeProfile guards the last profile', function(){
  reset();
  closeProfile(0);
  eq(profiles.length, 1, 'cannot close the only profile');
});

t('closeProfile respects confirm=false', function(){
  reset();
  addProfile('B', 3, [mkpg('b', 1)]);
  TESTSTATE.confirmRet = false;
  closeProfile(1);
  eq(profiles.length, 2, 'not closed when confirm is false');
});

t('syncActive writes version back', function(){
  reset();
  profileVersion = 3;
  syncActive();
  eq(profiles[0].version, 3, 'version written back');
});

t('renderTabs builds one tab per profile + count', function(){
  reset();
  addProfile('B', 3, [mkpg('b', 1)]);
  renderTabs();
  const bar = TESTSTATE.els['#proftabs'];
  ok(bar, 'proftabs element exists');
  eq(bar.children.length, 2, 'two tabs');
  eq(TESTSTATE.els['#profcount'].textContent, '2 profiles', 'count text');
});

t('renderTabs adds close affordance only when >1', function(){
  reset();
  renderTabs();
  const bar1 = TESTSTATE.els['#proftabs'];
  eq(bar1.children.length, 1, 'one tab');
  eq(bar1.children[0].children.length, 1, 'label only, no close button');
  addProfile('B', 3, [mkpg('b', 1)]);
  renderTabs();
  eq(bar1.children.length, 2, 'two tabs after add');
  eq(bar1.children[0].children.length, 2, 'label + close button');
});
`;

eval(globalsSrc + '\n' + funcsSrc + '\n' + testCode);

console.log(LOG.join('\n'));
console.log((FAIL === 0 ? 'A2O EDITOR TESTS PASS' : 'A2O EDITOR TESTS FAIL') +
            ' (' + PASS + ' passed, ' + FAIL + ' failed)');
process.exit(FAIL === 0 ? 0 : 1);