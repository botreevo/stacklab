"""Give a saved training state different random numbers from here on: the pieces dealt to each board, the order of
fitting and the boards copied after a top-out. Networks, optimiser, boards and clocks stay. For a second, independent
continuation of one run.

usage: new_pieces.py IN/state.bin OUT/state.bin SEED        (64 boards; no AVERAGE, SYM=4, SYM=5 or MIRROR states)
"""
import struct,sys
raw=bytearray(open(sys.argv[1],'rb').read());seed=int(sys.argv[3]);n=64
tail=4*n+4+4+4*n+4+4;a=len(raw)-tail                       # streams, shuffle, donors, clocks, cursor, updates
assert (a-100*n)%16==0,'unexpected size'
clocks=struct.unpack_from(f'<{n}i',raw,a+4*n+8);cursor,=struct.unpack_from('<i',raw,len(raw)-8)
assert all(0<c<=10000 for c in clocks) and len(set(clocks))==n and 0<=cursor<n,'not a state of this layout'
u=lambda x:x&0xffffffff
struct.pack_into(f'<{n}I',raw,a,*[u(seed+11111111*(i+1)) for i in range(n)])
struct.pack_into('<2I',raw,a+4*n,u(seed^0xd7b82ae1),u(seed^0xa3cf7125));open(sys.argv[2],'wb').write(raw)
