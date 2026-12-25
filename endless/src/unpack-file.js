// node unpack-file.js IN OUT: a packed file of weights back to the plain floats that native and check.js read.
const fs=require('fs'),b=fs.readFileSync(process.argv[2]);fs.writeFileSync(process.argv[3],Buffer.from(require('../unpack.js')(b.buffer.slice(b.byteOffset,b.byteOffset+b.length)).buffer));
