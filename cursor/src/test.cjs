// node test.cjs [SHOTS_DIR] : a laptop and a phone in two browsers, joined by pasting as a person would. Needs Playwright. SLOW=75 waits that many seconds before pasting. RELAY=ws://localhost:8080/cursor-demo/ tries the modes too, with a relay there that lets in http://localhost:8123.
const http = require('http'), fs = require('fs'), path = require('path'), { chromium, devices } = require('playwright');
const root = path.join(__dirname, '../..'), shots = process.argv[2], types = { html: 'text/html', css: 'text/css', svg: 'image/svg+xml', txt: 'text/plain' };
const server = http.createServer((q, a) => { let f = path.join(root, decodeURIComponent(new URL(q.url, 'http://x').pathname)); if (f.endsWith('/')) f += 'index.html'; fs.readFile(f, (e, b) => { a.writeHead(e ? 404 : 200, { 'content-type': types[f.split('.').pop()] || 'application/octet-stream' }); a.end(b); }); });
const wait = ms => new Promise(r => setTimeout(r, ms));
let bad = 0; const ok = (is, what) => { console.log((is ? 'ok   ' : 'FAIL ') + what); if (!is) bad++; };
async function modes(one, two, base) {
  const laptop = await (await one.newContext({ viewport: { width: 1280, height: 900 }, deviceScaleFactor: 2 })).newPage(), ctx = await two.newContext(devices['iPhone 14']);
  let phone = await ctx.newPage();
  laptop.on('pageerror', e => ok(false, 'laptop: ' + e.message)); phone.on('pageerror', e => ok(false, 'phone: ' + e.message));
  await laptop.goto(base + '?relay=' + encodeURIComponent(process.env.RELAY)); await laptop.waitForSelector('#code[data-link]');
  const link = await laptop.getAttribute('#code', 'data-link'); ok(/#r=/.test(link), 'the code is for the relay');
  await phone.goto(link);
  const until = (p, f, a) => p.waitForFunction(f, a, { timeout: 15000 }).then(() => true, () => false), isMode = (p, m) => until(p, m => document.querySelector('[aria-pressed=true]').dataset.mode === m, m);
  const both = () => until(laptop, () => T?.dot.readyState === 'open' && T.pc.connectionState === 'connected' && canRelay());
  ok(await both(), 'both ways are open with no pasting');
  await phone.check('#auto'); await wait(1500);
  const came = async ms => { const f = () => ({ straight: ways.straight.got.length ? ways.straight.last.n : 0, relay: ways.relay.got.length ? ways.relay.last.n : 0 }); const a = await laptop.evaluate(f); await wait(ms); const b = await laptop.evaluate(f); return [b.straight - a.straight, b.relay - a.relay]; };
  let [s, r] = await came(1000); ok(s > 30 && r > 30, `both: ${s} and ${r} dots in a second`);
  if (shots) { await laptop.screenshot({ path: shots + '/both.png', fullPage: true }); await phone.screenshot({ path: shots + '/phone-both.png', fullPage: true }); }
  // Nothing of the dot by the other way: counted where it's sent.
  const spy = () => { window.out = { straight: 0, relay: 0 }; for (const w of ['straight', 'relay']) { const f = sendBy[w]; sendBy[w] = x => { if (/^\["[dpq]"/.test(x)) out[w]++; return f(x); }; } };
  await laptop.click('[data-mode=server]'); ok(await isMode(phone, 'server'), 'set on the laptop, the phone has it: server only'); await wait(200);
  await phone.evaluate(spy); [s, r] = await came(1500); let out = await phone.evaluate(() => out); ok(r > 45 && out.straight === 0, `server only: ${r} dots, ${out.straight} things sent by WebRTC`);
  await phone.click('[data-mode=webrtc]'); ok(await isMode(laptop, 'webrtc'), 'set on the phone, the laptop has it: WebRTC only'); await wait(200);
  await phone.evaluate(() => { out = { straight: 0, relay: 0 }; }); [s, r] = await came(1500); out = await phone.evaluate(() => out); ok(s > 45 && out.relay === 0, `WebRTC only: ${s} dots, ${out.relay} things sent by the server`);
  ok(await until(laptop, () => Object.keys(totals()).length === 3), 'figures for three modes'); await wait(600);
  // The line cut: the dot stops and stays stopped, and the page says so.
  await phone.evaluate(() => T.pc.close()); await until(laptop, () => T.dot.readyState !== 'open' || T.ice !== 'connected'); await wait(800);
  [s, r] = await came(1500); ok(s <= 0 && r === 0 && await laptop.textContent('#off-straight') !== '', 'cut, in WebRTC only: no dot by either way, and why: ' + (await laptop.textContent('#off-straight')).replace(/\n/g, ' '));
  if (shots) await laptop.screenshot({ path: shots + '/cut.png', fullPage: true });
  await laptop.click('[data-mode=both]'); await phone.click('#again'); ok(await both(), 'Try again on the phone: back'); ok(await until(laptop, () => uses('relay') && ways.straight.got.length > 20 && ways.relay.got.length > 20), 'and both dots are');
  // The phone's page loaded anew, and its socket lost.
  await phone.reload(); ok(await until(phone, () => T?.dot.readyState === 'open') && await both(), 'the phone’s page loaded anew: back');
  const n = await laptop.evaluate(() => T.n); await phone.evaluate(() => socket.close()); await wait(600); ok(await until(laptop, () => canRelay()) && await laptop.evaluate(() => T.n) === n, 'the phone’s server line lost and back, without a new try at WebRTC');
  await laptop.uncheck('#stun'); ok(await until(phone, () => !document.getElementById('stun').checked) && await both(), 'STUN off, for both');
  const log = await laptop.evaluate(() => wholeLog()); fs.writeFileSync((shots || '/tmp') + '/log-modes.txt', log);
  ok(/Mode: Both/.test(log) && /totals\.server\.relay\.came: \d\d/.test(log) && /totals\.webrtc\.straight\.came: \d\d/.test(log), 'the log has the mode, and the figures of each');
  ok(!/\.local|\b(10|172|192|127)\.\d+\.\d+\.\d+\b/.test(log.split('\n').slice(2).join('\n')) && !log.includes(link.split('#r=')[1]), 'no address and no code in it');
}
(async () => {
  await new Promise(r => server.listen(process.env.RELAY ? 8123 : 0, r));
  const base = `http://localhost:${server.address().port}/cursor/`;
  const one = await chromium.launch(), two = await chromium.launch();
  const laptop = await (await one.newContext({ viewport: { width: 1280, height: 900 }, deviceScaleFactor: 2 })).newPage();
  const phone = await (await two.newContext(devices['iPhone 14'])).newPage();
  for (const [n, p] of [['laptop', laptop], ['phone', phone]]) p.on('pageerror', e => ok(false, `${n}: ${e.message}`));
  await laptop.goto(base + '?relay=off');
  await laptop.waitForSelector('#code[data-link]', { timeout: 15000 });
  const link = await laptop.getAttribute('#code', 'data-link');
  ok(link.length < 700, `the code holds ${link.length} letters`);
  if (shots) await laptop.screenshot({ path: shots + '/laptop-code.png', fullPage: true });
  await phone.goto(link);
  await phone.waitForSelector('#answertext:visible', { timeout: 15000 });
  const answer = await phone.inputValue('#answertext');
  if (shots) await phone.screenshot({ path: shots + '/phone-answer.png', fullPage: true });
  await wait((process.env.SLOW || 0) * 1000);
  await laptop.fill('#typed', answer.slice(0, -30)); ok(await laptop.isVisible('#join'), 'half an answer does nothing');
  await laptop.fill('#typed', answer);
  const up = p => p.waitForFunction(() => /^WebRTC connected/.test(document.querySelector('#lines .state')?.textContent), null, { timeout: 30000 }).then(() => true, () => false);
  ok(await up(laptop), 'laptop: ' + await laptop.textContent('#lines .state')); ok(await up(phone), 'phone: ' + await phone.textContent('#lines .state'));
  const box = await phone.locator('#finger').boundingBox();
  await phone.mouse.move(box.x + 50, box.y + 50); await phone.mouse.down();
  for (let i = 0; i < 120; i++) { await phone.mouse.move(box.x + 50 + i * 2, box.y + 50 + i); await wait(8); }
  await wait(700);
  const at = await laptop.evaluate(() => ways.straight.last), sent = await phone.evaluate(() => touch);
  ok(at && Math.abs(at.x - sent.x) < .001 && Math.abs(at.y - sent.y) < .001, 'the dot is where the finger is');
  const m = await laptop.evaluate(() => measure(ways.straight)); ok(m.came > 100 && m.lost === 0 && m.middle !== null && Math.abs(m.middle) < 30, `came ${m.came}, lost ${m.lost}, middle ${m.middle?.toFixed(1)} ms, worst ${m.worst?.toFixed(1)}`);
  await phone.mouse.up(); await phone.check('#auto'); await wait(3000);
  if (shots) { await laptop.screenshot({ path: shots + '/laptop.png', fullPage: true }); await phone.screenshot({ path: shots + '/phone.png', fullPage: true }); }
  const log = await laptop.evaluate(() => wholeLog()); fs.writeFileSync((shots || '/tmp') + '/log.txt', log);
  ok(!/\.local|\b\d+\.\d+\.\d+\.\d+:|\b(10|172|192|127)\.\d+\.\d+\.\d+\b/.test(log.split('\n').slice(2).join('\n')), 'no address in the log');
  ok(/What happened at the phone\n.*try 1/.test(log), 'the laptop’s log has the phone’s in it');
  // Again, answered by opening the link in a tab beside it.
  await laptop.click('#again'); await laptop.waitForFunction(l => document.getElementById('code').dataset.link !== l, link, { timeout: 15000 });
  await laptop.fill('#typed', answer); ok(/earlier code/.test(await laptop.textContent('#pasted')), 'an old answer is told as one');
  const phone2 = await (await two.newContext(devices['iPhone 14'])).newPage(); await phone2.goto(await laptop.getAttribute('#code', 'data-link'));
  await phone2.waitForSelector('#answertext:visible', { timeout: 15000 });
  const tab = await laptop.context().newPage(); await tab.goto(await phone2.inputValue('#answertext'));
  ok(await up(laptop), 'again, by a link opened beside it: ' + await laptop.textContent('#lines .state')); ok(/handed over/.test(await tab.textContent('#lines .state')), 'the tab says so');
  if (process.env.RELAY) await modes(one, two, base);
  await one.close(); await two.close(); server.close(); console.log(bad ? bad + ' failed' : 'all passed'); process.exitCode = bad ? 1 : 0;
})();
