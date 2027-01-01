#!/bin/sh
# Makes ../index.html of the files here, and says in it and in ../version.txt which commit they're from: the one given, or HEAD.
cd "$(dirname "$0")" || exit 1
SHA=$(git rev-parse "${1:-HEAD}") node -e '
const fs = require("fs"), sha = process.env.SHA, read = f => fs.readFileSync(f, "utf8");
const put = (s, mark, by) => { if (s.split(mark).length !== 2) throw Error(mark); return s.replace(mark, () => by); };
fs.writeFileSync("../index.html", put(put(read("page.html"), "/*QR*/", read("qr.js").replace(/^if \(typeof module.*\n/m, "")), "/*PAGE*/", put(read("page.js"), "/*COMMIT*/", sha)));
fs.writeFileSync("../version.txt", sha + "\n");'
