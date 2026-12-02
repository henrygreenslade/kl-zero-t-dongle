#pragma once
// Web page served at "/". Talks to /status, /live, /list, /notes, /download, /delete, /upload, /log, /reboot.

static const char INDEX_HTML[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>KLDongle</title>
<style>
  :root {
    --accent: #e3681b; --accent-dk: #c4550f; --ink: #1d1d1f; --muted: #6e6e73; --line: #e6e6e9;
    --soft: #f5f5f7; --panel: #fff; --bg: #111; --ok: #2e9d4f; --warn: #e3681b; --bad: #d33; --red: #c62828;
  }
  * { box-sizing: border-box; }
  body { margin: 0; padding: 24px 16px; background: var(--bg); color: var(--ink);
         font: 14px/1.45 -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Arial, sans-serif; }
  .wrap { max-width: 880px; margin: 0 auto; background: var(--panel); border-radius: 10px; overflow: hidden; }

  header { display: flex; flex-wrap: wrap; gap: 4px 16px; align-items: baseline; justify-content: space-between;
           padding: 14px 20px; border-bottom: 3px solid var(--accent); }
  header h1 { margin: 0; font-size: 18px; font-weight: 650; }
  header .net { color: var(--muted); font-size: 13px; font-variant-numeric: tabular-nums; }

  .status { display: grid; grid-template-columns: repeat(4, 1fr); border-bottom: 1px solid var(--line); }
  .stat { padding: 10px 20px; border-right: 1px solid var(--line); min-width: 0; }
  .stat:last-child { border-right: 0; }
  .stat .k { font-size: 11px; color: var(--muted); text-transform: uppercase; letter-spacing: .05em; }
  .stat .v { font-weight: 600; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
  .stat .s { font-size: 12px; color: var(--muted); white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
  .dot { display: inline-block; width: 8px; height: 8px; border-radius: 50%; margin-right: 6px; vertical-align: 1px; background: #c7c7cc; }
  .dot.on { background: var(--ok); } .dot.warn { background: var(--warn); } .dot.bad { background: var(--bad); }
  .dot.roast { animation: breathe 4s ease-in-out infinite; }
  @keyframes breathe { 0%, 100% { background: #e01b1b; } 50% { background: #f08a1c; } }

  .live { padding: 14px 20px 16px; border-bottom: 1px solid var(--line); background: #fff8f2; }
  .live.cooling { background: #f1f6fd; }
  .live.done { background: #f0f8f2; }
  .live .top { display: flex; flex-wrap: wrap; gap: 2px 10px; align-items: baseline; }
  .live .phase { font-size: 11px; font-weight: 700; text-transform: uppercase; letter-spacing: .06em; color: var(--accent); }
  .live.cooling .phase { color: #2a6fdb; }
  .live.done .phase { color: var(--ok); }
  .live .what { font-weight: 600; min-width: 0; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
  .live .lvl { color: var(--muted); font-size: 13px; }
  .live .nums { display: flex; flex-wrap: wrap; gap: 6px 28px; margin-top: 8px; font-variant-numeric: tabular-nums; }
  .live .num .k { font-size: 11px; color: var(--muted); text-transform: uppercase; letter-spacing: .05em; }
  .live .num .v { font-size: 22px; font-weight: 650; line-height: 1.2; }
  .live .num .v small { font-size: 13px; font-weight: 500; color: var(--muted); margin-left: 2px; }
  .live .num.eta .v { color: var(--accent); }
  .live.cooling .num.eta .v { color: #2a6fdb; }
  .live .bar { height: 6px; border-radius: 3px; background: rgba(0,0,0,.08); margin-top: 12px; overflow: hidden; }
  .live .bar span { display: block; height: 100%; width: 0; background: var(--accent); transition: width 1s linear; }
  .live.cooling .bar span { background: #2a6fdb; }
  .live.done .bar { display: none; }
  .tabs { display: flex; gap: 4px; padding: 10px 20px 0; border-bottom: 1px solid var(--line); overflow-x: auto; }
  .tab { font: inherit; font-weight: 600; background: none; border: 0; border-bottom: 2px solid transparent;
         margin-bottom: -1px; padding: 8px 12px; color: var(--muted); cursor: pointer; white-space: nowrap; }
  .tab:hover { color: var(--ink); }
  .tab.on { color: var(--ink); border-bottom-color: var(--accent); }
  .toolbar { display: flex; flex-wrap: wrap; gap: 8px; align-items: center; padding: 12px 20px; }
  .crumbs { flex: 1 1 auto; min-width: 0; font-weight: 600; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
  .crumbs a { color: var(--accent); text-decoration: none; }
  .crumbs a:hover { text-decoration: underline; }
  .crumbs .sep { color: var(--muted); margin: 0 4px; font-weight: 400; }
  .btn { font: inherit; font-size: 13px; font-weight: 600; border: 1px solid transparent; border-radius: 6px;
         padding: 5px 12px; cursor: pointer; background: var(--accent); color: #fff; }
  .btn:hover { background: var(--accent-dk); }
  .btn.ghost { background: var(--panel); color: var(--ink); border-color: var(--line); }
  .btn.ghost:hover { background: var(--soft); }
  .btn:disabled { opacity: .5; cursor: default; }

  #msg { display: none; margin: 0 20px 10px; padding: 8px 12px; border-radius: 6px; font-size: 13px; }
  #msg.err { display: block; background: #fdecea; color: var(--red); }
  #msg.info { display: block; background: var(--soft); color: var(--muted); }

  table { width: 100%; border-collapse: collapse; }
  th { text-align: left; font-size: 11px; font-weight: 600; color: var(--muted); text-transform: uppercase;
       letter-spacing: .05em; padding: 6px 8px; border-bottom: 1px solid var(--line); }
  td { padding: 7px 8px; border-bottom: 1px solid var(--line); vertical-align: middle; }
  th:first-child, td:first-child { padding-left: 20px; }
  th:last-child, td:last-child { padding-right: 20px; }
  tbody tr:hover { background: #fafafa; }
  td.name { width: 100%; word-break: break-word; }
  td.name .ico { display: inline-block; width: 1.4em; color: var(--muted); }
  td.name a { color: var(--ink); text-decoration: none; font-weight: 600; cursor: pointer; }
  td.name a:hover { color: var(--accent); }
  td.name .title { font-weight: 600; }
  td.name .sub { padding-left: 1.4em; font-size: 12px; color: var(--muted); font-variant-numeric: tabular-nums; }
  td.name .sub .ago { display: none; }
  td.name .sub .live { color: var(--accent); font-weight: 600; }
  td.name .note { padding-left: 1.4em; font-size: 12px; color: var(--ink); font-style: italic; cursor: pointer;
                  white-space: pre-wrap; overflow-wrap: anywhere; }
  td.name .note:hover { color: var(--accent); }
  td.num, th.num { text-align: right; white-space: nowrap; color: var(--muted); font-variant-numeric: tabular-nums; }
  td.when { white-space: nowrap; color: var(--muted); font-variant-numeric: tabular-nums; }
  td.act { white-space: nowrap; text-align: right; }
  .link { font: inherit; font-size: 13px; background: none; border: 0; padding: 2px 6px; cursor: pointer; color: var(--accent); }
  .link:hover { text-decoration: underline; }
  .link.del { color: var(--muted); }
  .link.del:hover { color: var(--red); }
  .empty { padding: 18px 20px; color: var(--muted); }

  footer { display: flex; flex-wrap: wrap; gap: 4px 16px; justify-content: space-between; padding: 12px 20px;
           color: var(--muted); font-size: 12px; background: var(--soft); }
  footer a { color: var(--muted); }
  footer a:hover { color: var(--accent); }

  @media (max-width: 640px) {
    body { padding: 0; }
    .wrap { border-radius: 0; }
    .status { grid-template-columns: 1fr 1fr; }
    .stat:nth-child(2) { border-right: 0; }
    .stat:nth-child(-n+2) { border-bottom: 1px solid var(--line); }
    .col-when { display: none; }
    td.name .sub .ago { display: inline; }
  }
</style>
</head>
<body>
<div class="wrap">
  <header>
    <h1>Kaffelogic Dongle</h1>
    <span class="net" id="net">&nbsp;</span>
  </header>

  <div class="status">
    <div class="stat"><div class="k">Roaster</div><div class="v" id="sRoaster">&ndash;</div><div class="s" id="sRoaster2">&nbsp;</div></div>
    <div class="stat"><div class="k">Stick</div><div class="v" id="sStick">&ndash;</div><div class="s" id="sStick2">&nbsp;</div></div>
    <div class="stat"><div class="k">Studio</div><div class="v" id="sStudio">&ndash;</div><div class="s" id="sStudio2">&nbsp;</div></div>
    <div class="stat"><div class="k">Storage</div><div class="v" id="sCard">&ndash;</div><div class="s" id="sCard2">&nbsp;</div></div>
  </div>

  <section class="live" id="live" hidden>
    <div class="top"><span class="phase" id="lvPhase"></span><span class="what" id="lvWhat"></span><span class="lvl" id="lvLvl"></span></div>
    <div class="nums" id="lvNums"></div>
    <div class="bar"><span id="lvBar"></span></div>
  </section>

  <nav class="tabs">
    <button class="tab" data-view="logs">Roast logs</button>
    <button class="tab" data-view="profiles">Profiles</button>
    <button class="tab" data-view="files">All files</button>
  </nav>

  <div class="toolbar">
    <div class="crumbs" id="crumbs"></div>
    <input type="file" id="fileInput" hidden>
    <button class="btn" id="uploadBtn" title="Writing briefly unplugs the stick from the roaster. Not possible while roasting.">Upload</button>
    <button class="btn ghost" id="refreshBtn">Refresh</button>
  </div>
  <div id="msg"></div>

  <table>
    <thead><tr><th>Name</th><th class="num">Size</th><th class="col-when">Date</th><th></th></tr></thead>
    <tbody id="files"></tbody>
  </table>
  <div class="empty" id="empty" hidden>No files</div>

  <footer>
    <span>Uploading or deleting briefly unplugs the stick from the roaster; not possible while roasting.</span>
    <span><span id="ver"></span> &middot; <a href="/log" target="_blank">Log</a> &middot; <a href="#" id="rebootLink">Reboot</a></span>
  </footer>
</div>

<script>
// Each tab is a folder on the stick; the page's address (#logs, #profiles, #files:/some/folder) says which
const VIEWS = {
  logs: { root: '/kaffelogic/roast-logs', label: 'Roast logs', upload: false },
  profiles: { root: '/kaffelogic/roast-profiles', label: 'Profiles', upload: true },
  files: { root: '/', label: 'Stick', upload: true },
};
let view = 'logs';
let currentPath = VIEWS.logs.root;
let pendingTimer, listSeq = 0, listing = false;
const $ = id => document.getElementById(id);

function el(tag, cls, text) {
  const e = document.createElement(tag);
  if (cls) e.className = cls;
  if (text !== undefined) e.textContent = text;
  return e;
}
function formatBytes(b) {
  if (b < 1024) return b + ' B';
  if (b < 1048576) return (b / 1024).toFixed(1) + ' KB';
  if (b < 1073741824) return (b / 1048576).toFixed(1) + ' MB';
  return (b / 1073741824).toFixed(1) + ' GB';
}
function fmtDate(t) {
  return new Date(t * 1000).toLocaleString(undefined, { year: 'numeric', month: 'short', day: 'numeric', hour: '2-digit', minute: '2-digit' });
}
// "just now", "12m ago", "8h ago", "3d ago"; older than 30 days: the date
function fmtAgo(t) {
  const s = Date.now() / 1000 - t;
  if (s < 0 || s >= 30 * 86400) return new Date(t * 1000).toLocaleDateString(undefined, { year: 'numeric', month: 'short', day: 'numeric' });
  if (s < 60) return 'just now';
  if (s < 3600) return Math.floor(s / 60) + 'm ago';
  if (s < 86400) return Math.floor(s / 3600) + 'h ago';
  return Math.floor(s / 86400) + 'd ago';
}
function fmtMinSec(s) { s = Math.round(s); return Math.floor(s / 60) + ':' + String(s % 60).padStart(2, '0'); }
// "log0065 · Level 3 · 9:39 roast · FC 8:15"
function logDetails(f) {
  const parts = [f.name.replace(/\.klog$/i, '')];
  if (f.level) { const l = parseFloat(f.level); parts.push('Level ' + (isNaN(l) ? f.level : l)); }
  if (f.roastEnd > 0) parts.push(fmtMinSec(f.roastEnd) + ' roast');
  if (f.firstCrack > 0) parts.push('FC ' + fmtMinSec(f.firstCrack));
  return parts.join(' · ');
}
// Studio's tasting notes: line breaks are stored as "\v". The list has the start; tap for the whole note.
function noteText(t, oneLine) { return t.replace(/\\v/g, oneLine ? ' · ' : '\n').replace(/\\$/, '').trim(); }
function noteEl(f) {
  const n = el('div', 'note', noteText(f.notes, true) + (f.notesMore ? '…' : ''));
  n.title = f.notesMore ? 'Tap to show the whole note' : '';
  let full = !f.notesMore;
  n.onclick = () => {
    if (full) { n.textContent = noteText(f.notes, true) + (f.notesMore ? '…' : ''); full = !f.notesMore; return; }
    fetch('/notes?file=' + encodeURIComponent(f.path)).then(r => r.ok ? r.text() : Promise.reject())
      .then(t => { n.textContent = noteText(t, false); full = true; }).catch(() => {});
  };
  return n;
}

// ---- live roast card: the dongle follows the roast; between polls the clock runs on here
let live = { phase: 'idle' }, liveAt = 0, livePhase = 'idle';
function liveNum(k, v, unit, cls) {
  const d = el('div', 'num' + (cls ? ' ' + cls : ''));
  const vv = el('div', 'v', v);
  if (unit) vv.appendChild(el('small', '', unit));
  d.append(el('div', 'k', k), vv);
  return d;
}
function drawLive() {
  const L = live, box = $('live');
  box.hidden = L.phase === 'idle';
  if (box.hidden) return;
  box.className = 'live ' + L.phase;
  const run = L.phase !== 'done' && L.age >= 0 ? Math.min((Date.now() - liveAt) / 1000 + L.age, 15) : 0;
  const t = Math.max(0, (L.t || 0) + run);
  const lvl = parseFloat(L.level);
  $('lvWhat').textContent = L.profile || L.name;
  $('lvLvl').textContent = isNaN(lvl) ? '' : 'Level ' + lvl;
  const nums = [];
  let frac = 0;
  if (L.phase === 'roasting') {
    $('lvPhase').textContent = 'Roasting';
    nums.push(liveNum('Time', fmtMinSec(t)));
    if (L.temp != null) nums.push(liveNum('Temp', L.temp.toFixed(1), '°C'));
    if (L.ror != null) nums.push(liveNum('Rate of rise', L.ror.toFixed(1), '°C/min'));
    if (L.firstCrack > 0) nums.push(liveNum('First crack', fmtMinSec(L.firstCrack)));
    if (L.endTime > 0) {
      const left = L.endTime - t;
      nums.push(liveNum('Ends in', left > 0 ? fmtMinSec(left) : 'any moment', '', 'eta'));
      frac = t / L.endTime;
    }
  } else if (L.phase === 'cooling') {
    $('lvPhase').textContent = 'Cooling';
    const c = t - L.roastEnd, left = L.coolTypical - c;
    nums.push(liveNum('Roast', fmtMinSec(L.roastEnd)));
    if (L.temp != null) nums.push(liveNum('Temp', L.temp.toFixed(0), '°C'));
    nums.push(liveNum('Cooling', fmtMinSec(c)));
    nums.push(liveNum('Done in', left > 30 ? 'about ' + Math.ceil(left / 60) + ' min' : 'any moment', '', 'eta'));
    frac = c / L.coolTypical;
  } else {
    $('lvPhase').textContent = 'Roast done';
    if (L.roastEnd > 0) nums.push(liveNum('Roast', fmtMinSec(L.roastEnd)));
    if (L.firstCrack > 0) nums.push(liveNum('First crack', fmtMinSec(L.firstCrack)));
    nums.push(liveNum('Finished', L.doneAgo < 60 ? 'just now' : Math.floor(L.doneAgo / 60) + ' min ago'));
  }
  $('lvNums').replaceChildren(...nums);
  $('lvBar').style.width = Math.max(0, Math.min(1, frac)) * 100 + '%';
}
function refreshLive() {
  fetch('/live').then(r => r.json()).then(L => {
    live = L; liveAt = Date.now();
    if (L.phase !== livePhase) {                                  // roast started / ended: the list changes too
      livePhase = L.phase;
      if (view === 'logs') refreshFiles(true);
    }
    drawLive();
  }).catch(() => {}).finally(() => setTimeout(refreshLive, live.phase === 'idle' ? 5000 : 2000));
}

function msg(text, kind) { const m = $('msg'); m.textContent = text || ''; m.className = text ? kind || 'err' : ''; }
function setStat(id, text, sub, dot) {
  const v = $(id);
  v.replaceChildren();
  if (dot !== undefined) v.appendChild(el('span', 'dot ' + dot));
  v.appendChild(document.createTextNode(text));
  v.title = text;
  $(id + '2').textContent = sub || ' ';
}

let lastStatus = {};
function refreshStatus() {
  fetch('/status').then(r => r.json()).then(s => {
    lastStatus = s;
    $('ver').textContent = 'KLDongle ' + s.version;
    $('net').textContent = s.ip + ' · ' + s.hostname + ' · ' + s.rssi + ' dBm';
    if (s.live) setStat('sRoaster', 'Roasting', s.live, 'roast');
    else setStat('sRoaster', 'Idle', s.roasterActive ? 'USB host is writing' : '', 'on');
    if (s.writeWindow) setStat('sStick', 'Away (writing)', 'back in a moment', 'warn');
    else setStat('sStick', s.usbAttached ? 'With the roaster' : 'Detached', s.allowWrite ? 'Writes allowed' : 'Read-only (ALLOW_WRITE=0)', s.usbAttached ? 'on' : 'bad');
    setStat('sStudio', s.studio ? 'Connected' : 'Not connected', s.studio ? s.studioPeer : '', s.studio ? 'on' : '');
    if (s.size) setStat('sCard', formatBytes(s.size - s.used) + ' free', s.storage + ' \u00b7 ' + formatBytes(s.used) + ' of ' + formatBytes(s.size) + ' used');
  }).catch(() => {});
}

function updateCrumbs() {
  const c = $('crumbs');
  c.replaceChildren();
  const add = (label, path, last) => {
    if (last) { c.appendChild(el('span', '', label)); return; }
    const a = el('a', '', label); a.href = '#'; a.onclick = () => { navigateTo(path); return false; };
    c.appendChild(a);
  };
  const root = VIEWS[view].root;
  const parts = currentPath.slice(root.length).split('/').filter(x => x);
  add(VIEWS[view].label, root, parts.length === 0);
  let p = root === '/' ? '' : root;
  parts.forEach((part, i) => {
    p += '/' + part;
    c.appendChild(el('span', 'sep', '/'));
    add(part, p, i === parts.length - 1);
  });
}

function hashFor(v, path) { return '#' + v + (path === VIEWS[v].root ? '' : ':' + encodeURIComponent(path)); }
function go(v, path) {
  const h = hashFor(v, path || VIEWS[v].root);
  if (location.hash === h) render(); else location.hash = h;     // render() runs on hashchange
}
function navigateTo(path) { go(view, path || VIEWS[view].root); }
function render() {
  const h = location.hash.slice(1), k = h.indexOf(':');
  const v = VIEWS[k < 0 ? h : h.slice(0, k)] ? (k < 0 ? h : h.slice(0, k)) : 'logs';
  let path = VIEWS[v].root;
  if (k >= 0) { try { path = decodeURIComponent(h.slice(k + 1)); } catch (e) {} }
  if (!path.startsWith(VIEWS[v].root)) path = VIEWS[v].root;
  view = v;
  currentPath = path;
  document.querySelectorAll('.tab').forEach(t => t.classList.toggle('on', t.dataset.view === v));
  $('uploadBtn').hidden = !VIEWS[v].upload;
  msg('');
  $('files').replaceChildren();
  $('empty').hidden = true;
  updateCrumbs();
  refreshFiles();
}

// background = a timed refresh: skipped while a listing is still on its way, and a failure keeps the list shown
function refreshFiles(background) {
  if (background && listing) return;
  const seq = ++listSeq, path = currentPath;
  listing = true;
  clearTimeout(pendingTimer);
  fetch('/list?path=' + encodeURIComponent(path)).then(r => r.json()).then(data => {
    if (seq !== listSeq) return;                                  // the user has moved on
    msg('');
    const body = $('files');
    body.replaceChildren();
    if (currentPath !== VIEWS[view].root) {
      const tr = el('tr'), td = el('td', 'name');
      const a = el('a', '', '..'); a.onclick = () => { const p = currentPath.split('/').filter(x => x); p.pop(); navigateTo('/' + p.join('/')); };
      td.append(el('span', 'ico', '↰'), a);
      tr.append(td, el('td', 'num'), el('td', 'when col-when'), el('td'));
      body.appendChild(tr);
    }
    // Roast logs: newest first
    const isLogs = data.some(f => f.log);
    data.sort((a, b) => (b.dir - a.dir) || (isLogs ? -1 : 1) * a.name.localeCompare(b.name, undefined, { numeric: true }));
    data.forEach(f => {
      const tr = el('tr');
      const name = el('td', 'name');
      const whenTd = el('td', 'when col-when');
      if (f.dir) {
        const a = el('a', '', f.name); a.onclick = () => navigateTo(f.path);
        name.append(el('span', 'ico', '\u{1F4C1}'), a);
      } else if (f.log) {
        const sub = el('div', 'sub', logDetails(f));
        if (f.live) {
          sub.append(' · ', el('span', 'live', 'Roasting now'));
          whenTd.textContent = 'Roasting now';
        } else if (f.pending) {
          sub.append(' · reading…');
        }
        if (!f.live && f.roasted) {
          sub.append(el('span', 'ago', ' · ' + fmtAgo(f.roasted)));
          whenTd.textContent = fmtAgo(f.roasted);
          whenTd.title = 'Roasted ' + fmtDate(f.roasted);
        }
        name.append(el('span', 'ico', '\u{1F4C4}'), el('span', 'title', f.profile || f.name), sub);
        if (f.notes) name.appendChild(noteEl(f));
      } else {
        name.append(el('span', 'ico', '\u{1F4C4}'), document.createTextNode(f.name));
        if (f.mtime > 1000000000 && !f.name.toLowerCase().endsWith('.klog')) whenTd.textContent = fmtDate(f.mtime);
      }
      const act = el('td', 'act');
      if (!f.dir) {
        const d = el('button', 'link', 'Download');
        d.onclick = () => { window.location.href = '/download?file=' + encodeURIComponent(f.path); };
        const x = el('button', 'link del', 'Delete');
        x.onclick = () => deleteFile(f.path);
        act.append(d, x);
      }
      tr.append(name, el('td', 'num', f.dir ? '' : formatBytes(f.size)), whenTd, act);
      body.appendChild(tr);
    });
    $('empty').hidden = data.length > 0;
    // The dongle reads the logs in the background: ask again until all are in
    if (data.some(f => f.pending)) pendingTimer = setTimeout(() => refreshFiles(true), 3000);
  }).catch(() => {
    if (seq !== listSeq) return;
    if (!background) msg('Could not read this folder. Trying again…');
    pendingTimer = setTimeout(() => refreshFiles(true), 3000);
  }).finally(() => { if (seq === listSeq) listing = false; });
}

function deleteFile(path) {
  const note = lastStatus.storage === 'internal flash' ? 'This cannot be undone.' : 'Files are moved to /kl-trash; deleting inside /kl-trash is final.';
  if (!confirm('Delete ' + path + '?\n\n' + note)) return;
  fetch('/delete?file=' + encodeURIComponent(path), { method: 'DELETE' })
    .then(r => r.text().then(t => { msg(r.ok ? '' : t); refreshFiles(); refreshStatus(); }));
}

$('uploadBtn').onclick = () => $('fileInput').click();
$('fileInput').onchange = () => {
  const f = $('fileInput').files[0];
  if (!f) return;
  const fd = new FormData();
  fd.append('file', f, f.name);
  $('uploadBtn').disabled = true;
  msg('Uploading ' + f.name + '…', 'info');
  fetch('/upload?path=' + encodeURIComponent(currentPath), { method: 'POST', body: fd })
    .then(r => r.text().then(t => { msg(r.ok ? '' : t); }))
    .catch(() => msg('Upload failed'))
    .finally(() => { $('uploadBtn').disabled = false; $('fileInput').value = ''; refreshFiles(); refreshStatus(); });
};
$('refreshBtn').onclick = () => { refreshFiles(); refreshStatus(); };
document.querySelectorAll('.tab').forEach(t => { t.onclick = () => go(t.dataset.view); });
window.addEventListener('hashchange', render);
$('rebootLink').onclick = () => {
  if (confirm('Reboot the dongle? The roaster loses the stick for a few seconds.')) fetch('/reboot', { method: 'POST' });
  return false;
};

render();
refreshStatus();
refreshLive();
setInterval(drawLive, 1000);
setInterval(refreshStatus, 3000);
setInterval(() => refreshFiles(true), 30000);
</script>
</body>
</html>
)HTML";
