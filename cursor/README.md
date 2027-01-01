# Cursor test

A finger on a phone moves a dot on a laptop, by WebRTC, with everything that can be measured about it on both screens. It's for finding out why such a line is slow or never opens. Open https://botreevo.github.io/stacklab/cursor/ on the laptop and scan the code with the phone.

The two are brought together by a small relay, which passes on what each says and keeps nothing. A switch on either device sets for both whether the dot goes by WebRTC only, by the server only, or by both, side by side. Nothing falls back by itself. If the relay can't be reached there's no server at all: the code holds the laptop's half of the set-up, and the phone's half goes back by copy and paste. `?relay=off` does that at once.

Unlike the other pages here it does ask another site something: Google's STUN server, for each device's public address, unless that's switched off. The log that the page copies says what kinds of address there are, and never the addresses. The code and the answer do have them in.

The page is one file, made of `src` by `sh cursor/src/build.sh`, which writes into it the commit that `src` is from. So a change is two commits: one of `src`, then one of what was built from it. `node cursor/src/test.cjs` plays both ends in Chromium. It needs Playwright, and for the switch a relay on localhost (`RELAY`).
