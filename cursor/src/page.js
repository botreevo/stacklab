'use strict';
const COMMIT = '/*COMMIT*/';
// The relay's address, "wss://…/", or nothing while there isn't one.
const RELAY = new URLSearchParams(location.search).get('relay') || '';
const STUN = 'stun:stun.l.google.com:19302';
const LATE = 50, WINDOW = 10000, GATHER = 4000;

const $ = id => document.getElementById(id);
const now = () => performance.now();
const wait = ms => new Promise(done => setTimeout(done, ms));
const ms = x => x == null || !isFinite(x) ? '–' : Math.round(x) + ' ms';
const hash = location.hash.slice(1);
const phone = /^[or]=/.test(hash);
const me = phone ? 'phone' : 'laptop', them = phone ? 'laptop' : 'phone';

// ---- The log: no address goes into it, only kinds.
const began = now(), startedAt = new Date().toISOString();
const events = [], theirEvents = [];
let told = 0;
function log(text) {
  events.push([Math.round(now() - began), text]);
  if (events.length > 600) { events.splice(60, 1); told = Math.max(0, told - 1); }
  $('events').textContent = events.slice(-80).map(([t, s]) => (t / 1000).toFixed(2).padStart(7) + '  ' + s).join('\n');
  $('events').scrollTop = 1e9;
}
addEventListener('error', e => log('page error: ' + e.message));
addEventListener('unhandledrejection', e => log('page error: ' + (e.reason?.message ?? e.reason)));

// ---- Addresses.
/** What a browser's `candidate:…` says. */
function candidate(line) {
  const w = line.replace(/^a=/, '').split(' ');
  return { by: w[2].toLowerCase(), priority: +w[3], address: w[4], port: +w[5], type: w[7] };
}
function kindOf(address, type) {
  if (!address) return type === 'host' ? 'hidden name' : 'unnamed';
  if (address.endsWith('.local')) return 'hidden name';
  const six = address.includes(':'), own = six ? /^(f[cd]|fe[89ab])/i.test(address) : /^(10|192\.168|172\.(1[6-9]|2\d|3[01])|169\.254|100\.(6[4-9]|[7-9]\d|1[01]\d|12[0-7]))\./.test(address);
  return (own ? 'private ' : 'public ') + (six ? 'IPv6' : 'IPv4') + (type === 'srflx' ? ' by STUN' : type === 'prflx' ? ' found on the way' : '');
}
const counted = list => { const n = {}; for (const c of list) { const k = kindOf(c.address, c.type); n[k] = (n[k] || 0) + 1; } return Object.entries(n).map(([k, c]) => c + ' ' + k).join(', ') || 'none'; };
const whole = six => { const [a, b] = six.split('::'); const l = a ? a.split(':') : [], r = b ? b.split(':') : []; return b === undefined ? l : [...l, ...Array(Math.max(0, 8 - l.length - r.length)).fill('0'), ...r]; };
const net = six => whole(six.toLowerCase()).slice(0, 4).map(x => parseInt(x || '0', 16)).join(':');
/** Whether the two seem to be at one place, by the public addresses they told each other. */
function sameplace() {
  const pub = (list, six) => list.filter(c => /^public/.test(kindOf(c.address, c.type)) && c.address.includes(':') === six).map(c => six ? net(c.address) : c.address);
  const say = (name, six) => { const a = pub(T.mine, six), b = pub(T.theirs, six); return !a.length || !b.length ? name + ' unknown' : a.some(x => b.includes(x)) ? name + ' the same' : name + ' different'; };
  return say('public IPv4 address', false) + ', ' + say('IPv6 network', true);
}

// ---- A description, packed small enough for a QR code, and made whole again.
const b64 = s => btoa(s).replace(/\+/g, '-').replace(/\//g, '_').replace(/=+$/, '');
const unb64 = s => atob(s.replace(/-/g, '+').replace(/_/g, '/'));
const unhex = h => h.match(/../g).map(x => String.fromCharCode(parseInt(x, 16))).join('');
const hex = s => [...s].map(c => c.charCodeAt(0).toString(16).padStart(2, '0')).join('');
const UUID = /^([0-9a-f]{8})-([0-9a-f]{4})-([0-9a-f]{4})-([0-9a-f]{4})-([0-9a-f]{12})\.local$/;
const field = (sdp, name) => sdp.match(new RegExp('^a=' + name + ':(.*?)\\r?$', 'm'))?.[1] ?? '';
function pack(sdp, list, id, stun) {
  const places = [...list].sort((a, b) => b.priority - a.priority).slice(0, 12).map(c => {
    const u = c.address.match(UUID);
    return (c.type === 'host' ? 'h' : 's') + (u ? '!' + b64(unhex(u.slice(1).join(''))) : c.address) + ',' + c.port;
  });
  return b64([id, stun ? 1 : 0, field(sdp, 'ice-ufrag'), field(sdp, 'ice-pwd'), b64(unhex(field(sdp, 'fingerprint').split(' ')[1].replace(/:/g, ''))), ...places].join('~'));
}
function unpack(text, type) {
  const [id, stun, ufrag, pwd, print, ...places] = unb64(text).split('~');
  if (!print || ![ufrag, pwd].every(x => /^[\w+/-]{4,256}$/.test(x))) throw Error('not whole');
  const list = places.map((p, i) => {
    const [where, port] = p.slice(1).split(',');
    let address = where;
    if (where[0] === '!') { const h = hex(unb64(where.slice(1))); address = [h.slice(0, 8), h.slice(8, 12), h.slice(12, 16), h.slice(16, 20), h.slice(20)].join('-') + '.local'; }
    if (!/^[\w.:-]+$/.test(address) || !/^\d+$/.test(port)) throw Error('not whole');
    const own = p[0] === 'h', priority = (own ? 126 : 100) * 2 ** 24 + (65535 - i) * 256 + 255;
    return { type: own ? 'host' : 'srflx', address, port: +port, priority, line: `candidate:${i + 1} 1 udp ${priority} ${address} ${port} typ ${own ? 'host' : 'srflx raddr 0.0.0.0 rport 0'}` };
  });
  const sdp = ['v=0', 'o=- 1 2 IN IP4 127.0.0.1', 's=-', 't=0 0', 'a=group:BUNDLE 0', 'm=application 9 UDP/DTLS/SCTP webrtc-datachannel', 'c=IN IP4 0.0.0.0',
    'a=ice-ufrag:' + ufrag, 'a=ice-pwd:' + pwd, 'a=ice-options:trickle', 'a=fingerprint:sha-256 ' + hex(unb64(print)).toUpperCase().match(/../g).join(':'),
    'a=setup:' + (type === 'offer' ? 'actpass' : 'active'), 'a=mid:0', 'a=sctp-port:5000', 'a=max-message-size:262144', ''].join('\r\n');
  return { id, stun: stun === '1', sdp, list };
}

// ---- The two ways from the phone to the laptop.
const line = name => ({ name, got: [], seen: new Set(), from: null, sent: 0, skipped: 0, rtts: [], numbers: null, last: null });
const ways = { straight: line('straight'), relay: line('relay') };
let sendBy = { straight: () => false, relay: () => false };
const say = (way, what) => sendBy[way](typeof what === 'string' ? what : JSON.stringify(what));
/** To the other page by whichever way is sure to get there. */
function tell(what) {
  const text = JSON.stringify(what);
  if (T?.notes?.readyState === 'open') T.notes.send(text); else say('relay', text);
}

// The other's clock less mine: from the quickest of the last 20 seconds' pings, over either way.
let pings = [], clock = null, clockRtt = null;
function pong(way, [, t, theirs]) {
  const at = now(), rtt = at - t;
  ways[way].rtts.push([at, rtt]);
  pings.push([at, rtt, theirs - (t + at) / 2]);
  pings = pings.filter(p => at - p[0] < 20000);
  const best = pings.reduce((a, b) => b[1] < a[1] ? b : a);
  clock = best[2]; clockRtt = best[1];
}
function heard(way, text) {
  const at = now(); let m;
  try { m = JSON.parse(text); } catch { return; }
  if (Array.isArray(m)) {
    if (m[0] === 'd') { dotCame(way, at, m); } else if (m[0] === 'p') { say(way, ['q', m[1], now()]); } else if (m[0] === 'q') { pong(way, m); }
  } else if (m?.k === 'report') { other = m; otherAt = at; } else if (m?.k === 'log') { theirEvents.push(...m.lines); } else if (way === 'relay') { arranged(m); }
}
/** A dot, as the phone sent it: its number, when by the phone's clock, and where. */
function dotCame(way, at, [, n, t, x, y, down]) {
  const w = ways[way];
  if (w.seen.has(n)) return;
  w.seen.add(n); w.from ??= n;
  w.got.push({ n, at, t, delay: clock === null ? null : at - (t - clock) });
  // One that was overtaken isn't drawn.
  if (!w.last || n > w.last.n) w.last = { n, x, y, down, at };
}
function measure(w) {
  const at = now();
  while (w.got.length && at - w.got[0].at > WINDOW) w.seen.delete(w.got.shift().n);
  const g = w.got, delays = g.map(d => d.delay).filter(d => d !== null).sort((a, b) => a - b);
  // In a lump: within 3 ms of the one before, though sent at least 8 ms after it.
  let lumps = 0, pause = 0;
  for (let i = 1; i < g.length; i++) {
    const apart = g[i].at - g[i - 1].at, sent = g[i].t - g[i - 1].t;
    if (apart < 3 && sent >= 8) lumps++;
    if (sent < 40) pause = Math.max(pause, apart);
  }
  // Lost: a number that never came, when one after it came over half a second ago.
  let lost = 0;
  const numbers = g.map(d => d.n).sort((a, b) => a - b), old = Math.max(-1, ...g.filter(d => at - d.at > 500).map(d => d.n));
  for (let i = 1; i < numbers.length && numbers[i] <= old; i++) lost += numbers[i] - numbers[i - 1] - 1;
  w.rtts = w.rtts.filter(r => at - r[0] < WINDOW);
  const r = w.rtts.map(x => x[1]).sort((a, b) => a - b);
  return { came: g.length, now: g.length && at - g[g.length - 1].at < 1000 ? g[g.length - 1].delay : null, middle: delays[delays.length >> 1] ?? null, worst: delays[delays.length - 1] ?? null,
    late: delays.filter(d => d > LATE).length, lost, lumps, pause, rtt: r[r.length >> 1] ?? null, rttWorst: r[r.length - 1] ?? null, clock: clockRtt === null ? null : clockRtt / 2 };
}

// ---- The phone's finger.
const touch = { n: 0, events: [], sends: [], x: .5, y: .5, down: false, last: null };
function sendDot(x, y, down) {
  touch.x = x; touch.y = y; touch.down = down;
  const n = ++touch.n, text = JSON.stringify(['d', n, Math.round(now() * 100) / 100, +x.toFixed(4), +y.toFixed(4), down ? 1 : 0]);
  let any = false;
  for (const way of ['straight', 'relay']) if (say(way, text)) { ways[way].sent++; any = true; }
  if (any) touch.sends.push(now());
}
function watchFinger() {
  const pad = $('finger');
  const on = e => {
    e.preventDefault();
    if (e.type === 'pointerdown') { pad.setPointerCapture(e.pointerId); $('auto').checked = false; }
    if (e.type === 'pointermove' && !touch.down) return;
    const at = now(), box = pad.getBoundingClientRect(), down = e.type !== 'pointerup' && e.type !== 'pointercancel';
    const x = Math.min(1, Math.max(0, (e.clientX - box.left) / box.width)), y = Math.min(1, Math.max(0, (e.clientY - box.top) / box.height));
    const far = touch.last ? Math.hypot(e.clientX - touch.last.x, e.clientY - touch.last.y) : 0;
    touch.events.push({ at, gap: e.type === 'pointermove' && touch.last && far >= 2 ? at - touch.last.at : null, lag: at - e.timeStamp, held: e.getCoalescedEvents?.().length || 1 });
    touch.last = down ? { at, x: e.clientX, y: e.clientY } : null;
    sendDot(x, y, down);
  };
  for (const t of ['pointerdown', 'pointermove', 'pointerup', 'pointercancel']) pad.addEventListener(t, on);
  for (const t of ['touchstart', 'touchmove']) pad.addEventListener(t, e => e.preventDefault(), { passive: false });
}
function measureTouch() {
  const at = now();
  touch.events = touch.events.filter(e => at - e.at < WINDOW); touch.sends = touch.sends.filter(t => at - t < WINDOW);
  const gaps = touch.events.map(e => e.gap).filter(g => g !== null).sort((a, b) => a - b), lags = touch.events.map(e => e.lag).filter(l => l >= 0 && l < 5000).sort((a, b) => a - b);
  return { events: touch.events.length, sends: touch.sends.length, gap: gaps[gaps.length >> 1] ?? null, gapWorst: gaps[gaps.length - 1] ?? null, lag: lags[lags.length >> 1] ?? null, lagWorst: lags[lags.length - 1] ?? null,
    held: touch.events.reduce((n, e) => n + e.held, 0), auto: $('auto').checked };
}

// ---- Frames: how often each screen is drawn.
let frames = [];
function measureFrames() { const gaps = frames.slice(1).map((t, i) => t - frames[i]); const span = frames.length > 1 ? frames[frames.length - 1] - frames[0] : 0; return { rate: span ? Math.round((frames.length - 1) / span * 1000) : 0, worst: gaps.length ? Math.max(...gaps) : null }; }

// ---- Trying a straight line.
let T = null, tries = 0;
const useStun = () => $('stun').checked;
function start(stun) {
  if (T) { T.over = true; T.pc.close(); }
  pings = []; clock = clockRtt = null; ways.straight = line('straight');
  const t = T = { n: ++tries, at: now(), stun, mine: [], theirs: [], pc: null, pairs: [], stunSaid: stun ? 'no answer yet' : 'not asked', won: null, took: null, ice: 'new', whole: 'new', told: false };
  const pc = t.pc = new RTCPeerConnection({ iceServers: stun ? [{ urls: STUN }] : [] });
  log(`try ${t.n}, STUN ${stun ? 'on' : 'off'}`);
  t.gathered = new Promise(done => {
    pc.addEventListener('icecandidate', e => {
      if (t.over) return;
      if (!e.candidate?.candidate) { if (!e.candidate) done(); return; }
      const c = candidate(e.candidate.candidate);
      if (c.by !== 'udp') return;
      c.line = e.candidate.candidate; c.mid = e.candidate.sdpMid;
      t.mine.push(c);
      if (c.type === 'srflx' && !/^answered/.test(t.stunSaid)) t.stunSaid = `answered in ${ms(now() - t.at)}`;
      log(`found my ${kindOf(c.address, c.type)}${t.told ? ', too late for the code' : ''}`);
      t.found?.(c);
    });
    setTimeout(done, GATHER);
  });
  pc.addEventListener('icecandidateerror', e => {
    if (t.over) return;
    if (!/^answered/.test(t.stunSaid)) t.stunSaid = `error ${e.errorCode}${e.errorText ? ': ' + e.errorText.replace(/[\d.]{7,}(:\d+)?|[0-9a-f:]{8,}/gi, '(address)') : ''}`;
    log('STUN ' + t.stunSaid);
  });
  pc.addEventListener('icegatheringstatechange', () => t.over || log('gathering: ' + pc.iceGatheringState));
  pc.addEventListener('iceconnectionstatechange', () => { if (!t.over) { t.ice = pc.iceConnectionState; log('ICE: ' + t.ice); } });
  pc.addEventListener('connectionstatechange', () => { if (!t.over) { t.whole = pc.connectionState; log('connection: ' + t.whole); } });
  t.dot = pc.createDataChannel('dot', { negotiated: true, id: 0, ordered: false, maxRetransmits: 0 });
  t.notes = pc.createDataChannel('notes', { negotiated: true, id: 1 });
  sendBy.straight = text => { if (t.dot.readyState !== 'open') return false; if (t.dot.bufferedAmount > 20000) { ways.straight.skipped++; return false; } t.dot.send(text); return true; };
  t.dot.addEventListener('open', () => { if (t.over) return; t.took = now() - (t.going ?? t.at); log(`straight line open, ${ms(t.took)} after the addresses were swapped`); told = 0; for (let i = 0; i < 10; i++) setTimeout(() => say('straight', ['p', now()]), i * 40); show(); });
  t.dot.addEventListener('close', () => t.over || log('straight line closed'));
  t.dot.addEventListener('message', e => t.over || heard('straight', e.data));
  t.notes.addEventListener('message', e => t.over || heard('straight', e.data));
  return t;
}
/** The other's addresses, told again every few seconds until there's a line: a browser gives up on one that stays silent, and here the other end stays silent until somebody has pasted something. */
async function reach(t, list) {
  t.theirs = list; t.going = now();
  log(`the ${them} offers ${counted(list)}`); log(sameplace());
  while (!t.over && t.dot.readyState !== 'open') {
    for (const c of list) t.pc.addIceCandidate({ candidate: c.line, sdpMid: '0', sdpMLineIndex: 0 }).catch(e => log('address refused: ' + e.name));
    await wait(5000);
  }
}
const address = mark => location.origin + location.pathname + '?v=' + COMMIT.slice(0, 7) + (RELAY ? '&relay=' + encodeURIComponent(RELAY) : '') + '#' + mark;

async function offer() {
  const t = start(useStun());
  $('join').hidden = false; $('code').style.opacity = .15;
  $('steps').textContent = 'Finding this device’s addresses…';
  await t.pc.setLocalDescription(await t.pc.createOffer());
  await t.gathered;
  if (t.over) return;
  if (t.stunSaid === 'no answer yet') { t.stunSaid = `no answer in ${ms(now() - t.at)}`; log('STUN: ' + t.stunSaid); }
  t.told = true; t.id = Math.random().toString(36).slice(2, 6).padEnd(4, '0');
  const link = address('o=' + pack(t.pc.localDescription.sdp, t.mine, t.id, t.stun));
  log(`code ready with ${counted(t.mine)}`);
  drawCode(link);
  $('steps').innerHTML = '<ol><li>Scan the code with your phone’s camera, and open the link.</li><li>The phone makes an answer. Copy it there.</li><li>Get it to this laptop and paste it anywhere on this page. Between an iPhone and a Mac on one Apple account, what’s copied on one can be pasted on the other.</li></ol><div class="row"><button class="main" id="paste">Paste the answer</button></div><p id="pasted" role="status"></p><textarea id="typed" rows="2" placeholder="Or paste it here" aria-label="The phone’s answer"></textarea>';
  $('paste').onclick = async () => { try { answered(await navigator.clipboard.readText()); } catch { $('pasted').textContent = 'This browser won’t let the button read what you copied. Paste with the keyboard instead.'; } };
  $('typed').oninput = () => answered($('typed').value);
}
async function answered(text) {
  const t = T, code = text.match(/#a=([\w-]+)/)?.[1] ?? text.trim(), note = s => { const p = $('pasted'); if (p) p.textContent = s; };
  let a;
  try { a = unpack(code, 'answer'); } catch { note('That isn’t a whole answer. Copy it again on the phone.'); return false; }
  if (a.id !== t.id) { note('That answers an earlier code. Scan the one on the screen now.'); log('an answer to an earlier code'); return false; }
  if (t.pc.signalingState !== 'have-local-offer') { note('There’s an answer already. To start over, press Try again.'); return false; }
  log('answer pasted');
  await t.pc.setRemoteDescription({ type: 'answer', sdp: a.sdp });
  $('join').hidden = true;
  reach(t, a.list); show();
  return true;
}
async function answer(code) {
  let o;
  try { o = unpack(code, 'offer'); } catch { stop('The code in this address isn’t whole. Scan it again.'); return; }
  $('stun').checked = o.stun;
  const t = start(o.stun);
  await t.pc.setRemoteDescription({ type: 'offer', sdp: o.sdp });
  await t.pc.setLocalDescription(await t.pc.createAnswer());
  await t.gathered;
  if (t.over) return;
  if (t.stunSaid === 'no answer yet') { t.stunSaid = `no answer in ${ms(now() - t.at)}`; log('STUN: ' + t.stunSaid); }
  t.told = true;
  const link = address('a=' + pack(t.pc.localDescription.sdp, t.mine, o.id, o.stun));
  log(`answer ready with ${counted(t.mine)}`);
  $('answer').hidden = false; $('answertext').value = link;
  $('copyanswer').onclick = async () => { try { await navigator.clipboard.writeText(link); $('copyanswer').textContent = 'Copied'; } catch { $('answertext').select(); document.execCommand('copy'); } };
  $('share').hidden = !navigator.share; $('share').onclick = () => navigator.share({ url: link }).catch(() => {});
  reach(t, o.list);
}
let stopped = '';
function stop(why) { stopped = why; log(why); show(); }

// ---- By the relay: the same, without any copying.
let socket = null, room = '', alone = true;
function joinRelay() {
  const s = socket = new WebSocket(RELAY + room), at = now();
  s.onopen = () => log(`relay open in ${ms(now() - at)}`);
  s.onclose = e => { sendBy.relay = () => false; log(`relay closed (${e.code})`); alone = true; if (e.code !== 4001) setTimeout(joinRelay, 2000); else stop('Two devices have this code open already.'); };
  s.onmessage = e => heard('relay', e.data);
  sendBy.relay = text => { if (s.readyState !== 1 || alone) return false; if (s.bufferedAmount > 20000) { ways.relay.skipped++; return false; } s.send(text); return true; };
}
async function arranged(m) {
  if (m.relay) {
    alone = m.relay === 'left' || m.relay === 'here' && !m.others;
    log(alone ? `the ${them} isn’t at the relay` : `the ${them} is at the relay`);
    if (!alone) { told = 0; $('join').hidden = true; if (!phone) call(); }
  } else if (m.k === 'again' && !phone) { $('stun').checked = m.stun; call(); }
  else if (m.k === 'offer' && phone) {
    $('stun').checked = m.stun;
    const t = start(m.stun); t.id = m.id; t.going = now(); t.found = c => say('relay', { k: 'ice', id: m.id, line: c.line });
    const early = []; t.early = early;
    await t.pc.setRemoteDescription({ type: 'offer', sdp: m.sdp });
    await t.pc.setLocalDescription(await t.pc.createAnswer());
    say('relay', { k: 'answer', id: m.id, sdp: t.pc.localDescription.sdp.replace(/^a=candidate.*\r?\n/gm, '') });
    t.early = null; for (const l of early) found(t, l);
  } else if (m.k === 'answer' && !phone && m.id === T?.id) {
    const t = T; await t.pc.setRemoteDescription({ type: 'answer', sdp: m.sdp });
    const early = t.early; t.early = null; for (const l of early) found(t, l);
  } else if (m.k === 'ice' && m.id === T?.id) { if (T.early) T.early.push(m.line); else found(T, m.line); }
}
function found(t, l) { const c = candidate(l); t.theirs.push(c); log(`the ${them} offers ${kindOf(c.address, c.type)}`); t.pc.addIceCandidate({ candidate: l, sdpMid: '0', sdpMLineIndex: 0 }).catch(e => log('address refused: ' + e.name)); }
async function call() {
  const t = start(useStun()); t.id = Math.random().toString(36).slice(2, 8); t.early = []; t.going = now();
  const held = []; t.found = c => held.push(c);
  await t.pc.setLocalDescription(await t.pc.createOffer());
  say('relay', { k: 'offer', id: t.id, stun: t.stun, sdp: t.pc.localDescription.sdp.replace(/^a=candidate.*\r?\n/gm, '') });
  t.found = c => say('relay', { k: 'ice', id: t.id, line: c.line }); held.forEach(t.found);
}

// ---- What the browser says of each pair of addresses it tried.
async function look() {
  const t = T; if (!t || t.pc.connectionState === 'closed') return;
  const all = new Map(); (await t.pc.getStats()).forEach(r => all.set(r.id, r));
  const place = id => { const c = all.get(id); return c ? kindOf(c.address ?? c.ip, c.candidateType) : '?'; };
  let won = null;
  for (const r of all.values()) if (r.type === 'transport' && r.selectedCandidatePairId) won = all.get(r.selectedCandidatePairId);
  for (const r of all.values()) if (r.type === 'candidate-pair' && !won && (r.selected || r.nominated && r.state === 'succeeded')) won = r;
  t.pairs = [...all.values()].filter(r => r.type === 'candidate-pair').map(r => ({ mine: place(r.localCandidateId), theirs: place(r.remoteCandidateId), state: r.state, asked: r.requestsSent ?? null, got: r.responsesReceived ?? null, came: r.requestsReceived ?? null, won: r === won }));
  const w = won && t.dot.readyState === 'open' ? `${place(won.localCandidateId)} to ${place(won.remoteCandidateId)}` : null;
  if (w && w !== t.won) log(`line goes from my ${w}`);
  t.won = w;
  const sum = t.pairs.map(p => `${p.mine} to ${p.theirs}: ${p.state}`).sort().join('; ');
  if (sum !== t.sum) { t.sum = sum; if (sum) log('pairs: ' + sum); }
}
/** Where it has got to, in a line for people, and why. */
function verdict() {
  const t = T;
  if (stopped) return ['bad', stopped, ''];
  if (!t) return ['', RELAY ? `Waiting for the ${them}` : 'Starting', ''];
  if (t.dot.readyState === 'open' && t.ice !== 'disconnected' && t.ice !== 'failed') return ['good', phone && !RELAY ? 'WebRTC connected' : `WebRTC connected in ${ms(t.took)}`, (t.won ? `By my ${t.won}.` : '')];
  if (t.took !== null) return ['bad', 'WebRTC was connected, and lost', `ICE is ${t.ice}.`];
  if (t.going === undefined) return ['', t.told ? 'Waiting for the phone’s answer' : 'Finding this device’s addresses', ''];
  const for_ = now() - t.going, tried = t.pairs.reduce((n, p) => n + (p.asked || 0), 0), got = t.pairs.reduce((n, p) => n + (p.got || 0), 0), came = t.pairs.reduce((n, p) => n + (p.came || 0), 0);
  const slow = for_ > 8000;
  let why;
  if (!t.pairs.length) why = t.theirs.every(c => kindOf(c.address, c.type) === 'hidden name') && t.theirs.length ? `No pair of addresses to try: the ${them} offers only a hidden name, and this device can’t look it up on the network.` : 'No pair of addresses to try yet.';
  else if (got) why = `The addresses work (${got} answers), but the line over them isn’t open yet. Connection: ${t.whole}.`;
  else why = `${t.pairs.length} pairs of addresses. Asked ${tried} times, no answer. ${came ? `The ${them} asked here ${came} times.` : `Nothing has come from the ${them}.`}`;
  if (phone && !RELAY) return ['', `Waiting for the laptop (${Math.round(for_ / 1000)} s)`, 'Paste the answer there, and come back to this page.\n' + why];
  if (slow) why += '\nThings that do this: a browser not allowed on the local network (on a Mac: System Settings, Privacy & Security, Local Network), a VPN, or Wi-Fi that keeps devices apart.';
  return [slow ? 'bad' : '', slow ? `WebRTC hasn’t connected in ${Math.round(for_ / 1000)} s` : 'Connecting', why];
}

// ---- Showing it.
let other = null, otherAt = 0;
const report = () => ({ k: 'report', sha: COMMIT, touch: phone ? measureTouch() : null, sent: { straight: ways.straight.sent, relay: ways.relay.sent, skipped: [ways.straight.skipped, ways.relay.skipped] }, ways: phone ? null : { straight: measure(ways.straight), relay: measure(ways.relay) }, frames: measureFrames(),
  rtc: T && { ice: T.ice, whole: T.whole, stun: T.stunSaid, offers: counted(T.mine), won: T.won, pairs: T.pairs, place: sameplace() } });
function rows(table, list) { table.replaceChildren(...list.map(([a, b]) => { const r = document.createElement('tr'), h = document.createElement('th'), d = document.createElement('td'); h.textContent = a; d.textContent = b; r.append(h, d); return r; })); }
const fresh = () => other && now() - otherAt < 3000;
function show() {
  const [look_, head, why] = verdict();
  if ($('state').textContent !== head) $('state').textContent = head;
  $('state').className = look_; $('why').textContent = why;
  if (T?.dot.readyState === 'open') { $('answer').hidden = true; $('join').hidden = true; }
  const mine = report(), its = other ?? {}, by = phone ? its.ways : mine.ways, t = phone ? mine.touch : its.touch;
  $('other').textContent = other ? `the ${them} has ${(its.sha || '?').slice(0, 7)}${its.sha !== COMMIT ? ', a different one' : ''}${fresh() ? '' : `, last heard ${Math.round((now() - otherAt) / 1000)} s ago`}` : '';
  for (const way of ['straight', 'relay']) {
    const w = by?.[way];
    $('now-' + way).textContent = ms(w?.now ?? w?.middle);
    rows($('table-' + way), [['Middle, last 10 s', ms(w?.middle)], ['Worst, last 10 s', ms(w?.worst)], ['Came', w?.came ?? '–'], [`Late, over ${LATE} ms`, w?.late ?? '–'], ['Lost', w?.lost ?? '–'], ['Came in a lump', w?.lumps ?? '–'], ['Longest pause', ms(w?.pause || null)], ['There and back, middle and worst', `${ms(w?.rtt)}, ${ms(w?.rttWorst)}`]]);
  }
  const f = phone ? [mine.frames, its.frames] : [its.frames, mine.frames];
  const frame = x => x ? `${x.rate} a second, longest ${ms(x.worst)}` : '–';
  rows($('touches'), [['Touch events, last 10 s', t ? t.events : '–'], ['Dots sent, last 10 s', t ? t.sends + (t.auto ? ' (by itself)' : '') : '–'], ['Between touches while moving, middle and worst', t ? `${ms(t.gap)}, ${ms(t.gapWorst)}` : '–'], ['From touch to page, middle and worst', t ? `${ms(t.lag)}, ${ms(t.lagWorst)}` : '–'], ['Positions in those events', t ? t.held : '–'], ['Phone’s screen', frame(f[0])], ['Laptop’s screen', frame(f[1])]]);
  const r = mine.rtc, o = its.rtc;
  rows($('line'), [[`This ${me} offers`, r?.offers ?? '–'], [`The ${them} offers`, T?.theirs.length ? counted(T.theirs) : o?.offers ?? '–'], ['STUN here', r?.stun ?? '–'], [`STUN at the ${them}`, o?.stun ?? '–'], ['ICE here', r?.ice ?? '–'], ['The two', T ? sameplace() : '–'], ['Clocks matched to within', ms(by?.straight?.clock ?? null)],
    ...(T?.pairs ?? []).map(p => [`${p.won ? 'Used: ' : ''}my ${p.mine} to ${p.theirs}`, `${p.state}${p.asked === null ? '' : `, asked ${p.asked}, answered ${p.got ?? '?'}`}`])]);
}
const flat = (o, by = '') => Object.entries(o ?? {}).map(([k, v]) => v && typeof v === 'object' && !Array.isArray(v) ? flat(v, by + k + '.') : `${by}${k}: ${Array.isArray(v) ? JSON.stringify(v) : typeof v === 'number' ? Math.round(v * 10) / 10 : v}`).join('\n');
function wholeLog() {
  const lines = list => list.map(([t, s]) => (t / 1000).toFixed(2) + '  ' + s).join('\n'), [, head, why] = verdict();
  return [`Cursor test, ${me}'s log, commit ${COMMIT}, ${startedAt}, ${Math.round((now() - began) / 1000)} s open`, navigator.userAgent, head, why, '', `== This ${me} (last 10 s)`, flat(report()), '', `== The ${them}, as last heard`, other ? flat(other) : 'never heard from', '', `== What happened here`, lines(events), '', `== What happened at the ${them}`, lines(theirEvents) || 'not known here: copy its log too'].join('\n');
}
$('copy').onclick = async () => {
  const text = wholeLog(), b = $('copy'), done = s => { b.textContent = s; setTimeout(() => { b.textContent = 'Copy the log'; }, 2000); };
  try { await navigator.clipboard.writeText(text); done('Copied'); } catch { const a = document.createElement('textarea'); a.value = text; document.body.append(a); a.select(); done(document.execCommand('copy') ? 'Copied' : 'Couldn’t copy'); a.remove(); }
};
function drawCode(text) {
  const m = qr(text), n = m.length + 8, c = $('code'), g = c.getContext('2d');
  c.width = c.height = n * 4; c.style.opacity = 1; c.dataset.link = text;
  g.fillStyle = '#fff'; g.fillRect(0, 0, c.width, c.height); g.fillStyle = '#000';
  m.forEach((r, y) => r.forEach((d, x) => d && g.fillRect((x + 4) * 4, (y + 4) * 4, 4, 4)));
}
const styles = getComputedStyle(document.documentElement);
function drawDot(c, colour, d, old) {
  const s = devicePixelRatio || 1, w = Math.round(c.clientWidth * s), h = Math.round(c.clientHeight * s), g = c.getContext('2d');
  if (c.width !== w || c.height !== h) { c.width = w; c.height = h; }
  g.clearRect(0, 0, w, h);
  if (!d) return;
  g.globalAlpha = old ? .35 : 1; g.fillStyle = styles.getPropertyValue(colour); g.beginPath(); g.arc(d.x * w, d.y * h, (d.down ? 16 : 11) * s, 0, 7); g.fill(); g.globalAlpha = 1;
}
function frame(t) {
  frames.push(t); while (t - frames[0] > WINDOW) frames.shift();
  if (phone) {
    if ($('auto').checked) { const a = t / 1000 * 2.4; sendDot(.5 + .38 * Math.cos(a), .5 + .38 * Math.sin(a * 2) * .8, true); }
    drawDot($('finger'), '--ink', touch);
  } else for (const way of ['straight', 'relay']) drawDot($('pad-' + way), '--' + way, ways[way].last, ways[way].last && now() - ways[way].last.at > 1000);
  requestAnimationFrame(frame);
}

// ---- Beginning.
async function newer() {
  try {
    const v = (await (await fetch('version.txt?' + Date.now(), { cache: 'no-store' })).text()).trim();
    if (!/^[0-9a-f]{40}$/.test(v) || v === COMMIT) return;
    const to = new URL(location.href); to.searchParams.set('v', v.slice(0, 7));
    // By itself only on a fresh laptop page, and once: a phone's code is good for one visit.
    if (!phone && now() < 3000 && new URLSearchParams(location.search).get('v') !== v.slice(0, 7)) { location.replace(to); return; }
    const a = document.createElement('a'); a.href = to; a.textContent = 'Load it'; $('newer').replaceChildren(`There’s a newer version, ${v.slice(0, 7)}. `, a); $('newer').hidden = false;
    a.onclick = e => { e.preventDefault(); location.replace(to); if (to.hash) location.reload(); };
  } catch { /* Then it's this one. */ }
}
for (const way of ['straight', 'relay']) {
  const s = document.createElement('section'); s.className = 'card ' + way;
  s.innerHTML = `<h2>${way === 'straight' ? 'Straight, by WebRTC' : RELAY ? 'Through the relay' : 'Through a relay: not there yet'}</h2>${phone ? '' : `<canvas class="pad" id="pad-${way}"></canvas>`}<div class="now"><span id="now-${way}">–</span> <small>from phone to laptop</small></div><table id="table-${way}"></table>`;
  $('pads').append(s);
}
$('sha').textContent = COMMIT.slice(0, 7); $('sha').href = 'https://github.com/botreevo/stacklab/commit/' + COMMIT;
$('who').textContent = phone ? 'Cursor test: phone' : 'Cursor test: laptop'; document.body.className = me;
const handing = hash.startsWith('a=');
if (handing) {
  // An answer opened as a link, in a tab of its own: handed to the one that waits for it.
  const c = new BroadcastChannel('cursor'); let taken = false;
  c.onmessage = e => { if (e.data.taken) { taken = true; stop('Answer handed over. You can close this tab.'); } };
  c.postMessage({ answer: hash.slice(2) });
  setTimeout(() => taken || stop('No page in this browser is waiting for this answer. Paste it into the one with the code.'), 1500);
} else {
  if (!phone) {
    const c = new BroadcastChannel('cursor');
    c.onmessage = async e => { if (e.data.answer && !RELAY && T && await answered(e.data.answer)) c.postMessage({ taken: true }); };
    addEventListener('paste', e => { if (e.target.id === 'typed' || $('join').hidden) return; answered(e.clipboardData.getData('text')); });
  } else { $('touch').hidden = false; watchFinger(); }
  $('again').onclick = () => { stopped = ''; if (RELAY && !alone) { if (phone) say('relay', { k: 'again', stun: useStun() }); else call(); } else if (!phone) offer(); else if (!RELAY) answer(hash.slice(2)); };
  $('stun').onchange = $('again').onclick;
  // Without a relay the laptop's code says whether to ask STUN.
  if (phone && !RELAY) $('stun').disabled = true;
  if (RELAY) {
    room = phone ? hash.slice(2).replace(/[^\w]/g, '') : [...crypto.getRandomValues(new Uint8Array(16))].map(b => 'abcdefghijklmnopqrstuvwxyz234567'[b & 31]).join('');
    if (!phone) { $('join').hidden = false; $('steps').textContent = 'Scan the code with your phone’s camera, and open the link.'; drawCode(address('r=' + room)); }
    joinRelay();
  } else if (phone) answer(hash.slice(2)); else offer();
}
document.addEventListener('visibilitychange', () => log('page ' + document.visibilityState));
newer();
setInterval(() => { for (const way of ['straight', 'relay']) say(way, ['p', now()]); }, 250);
setInterval(async () => {
  await look().catch(() => {}); show();
  if (T?.notes?.readyState === 'open' || !alone) { tell(report()); if (told < events.length) { tell({ k: 'log', lines: events.slice(told) }); told = events.length; } }
}, 500);
requestAnimationFrame(frame);
