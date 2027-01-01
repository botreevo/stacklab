// node test.cjs [SHOTS_DIR] : a laptop and a phone in two browsers, joined by pasting as a person would. Needs Playwright. SLOW=75 waits that many seconds before pasting.
const http = require('http'), fs = require('fs'), path = require('path'), { chromium, devices } = require('playwright');
const root = path.join(__dirname, '../..'), shots = process.argv[2], types = { html: 'text/html', css: 'text/css', svg: 'image/svg+xml', txt: 'text/plain' };
const server = http.createServer((q, a) => { let f = path.join(root, decodeURIComponent(new URL(q.url, 'http://x').pathname)); if (f.endsWith('/')) f += 'index.html'; fs.readFile(f, (e, b) => { a.writeHead(e ? 404 : 200, { 'content-type': types[f.split('.').pop()] || 'application/octet-stream' }); a.end(b); }); });
const wait = ms => new Promise(r => setTimeout(r, ms));
let bad = 0; const ok = (is, what) => { console.log((is ? 'ok   ' : 'FAIL ') + what); if (!is) bad++; };
(async () => {
  await new Promise(r => server.listen(0, r));
  const base = `http://localhost:${server.address().port}/cursor/`;
  const one = await chromium.launch(), two = await chromium.launch();
  const laptop = await (await one.newContext({ viewport: { width: 1280, height: 900 }, deviceScaleFactor: 2 })).newPage();
  const phone = await (await two.newContext(devices['iPhone 14'])).newPage();
  for (const [n, p] of [['laptop', laptop], ['phone', phone]]) p.on('pageerror', e => ok(false, `${n}: ${e.message}`));
  await laptop.goto(base);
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
  const up = p => p.waitForFunction(() => /^WebRTC connected/.test(document.getElementById('state').textContent), null, { timeout: 30000 }).then(() => true, () => false);
  ok(await up(laptop), 'laptop: ' + await laptop.textContent('#state')); ok(await up(phone), 'phone: ' + await phone.textContent('#state'));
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
  ok(await up(laptop), 'again, by a link opened beside it: ' + await laptop.textContent('#state')); ok(/handed over/.test(await tab.textContent('#state')), 'the tab says so');
  await one.close(); await two.close(); server.close(); console.log(bad ? bad + ' failed' : 'all passed'); process.exitCode = bad ? 1 : 0;
})();
