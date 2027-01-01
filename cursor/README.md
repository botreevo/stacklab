# Cursor test

A finger on a phone moves a dot on a laptop, by WebRTC, with everything that can be measured about it on both screens. It's for finding out why such a line is slow or never opens. Open https://botreevo.github.io/stacklab/cursor/ on the laptop and scan the code with the phone.

There's no server: the code holds the laptop's half of the set-up, and the phone's half goes back by copy and paste. With `?relay=wss://…/` both go through a relay instead, and a second dot with them, to compare. Unlike the other pages here it does ask another site something: Google's STUN server, for each device's public address, unless that's switched off. The log that the page copies says what kinds of address there are, and never the addresses. The code and the answer do have them in.

The page is one file, made of `src` by `sh cursor/src/build.sh`, which writes into it the commit that `src` is from. So a change is two commits: one of `src`, then one of what was built from it. `node cursor/src/test.cjs` plays both ends in Chromium. It needs Playwright.
