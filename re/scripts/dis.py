# Disassemble PowerPC code straight from the PEF, without Ghidra.
# Usage: python3 re/scripts/dis.py re/bin/Gridz.pef <start-hex> <end-hex>   (Ghidra addresses, no 0x)
# Words capstone can't decode (fcmpo, some float ops, data) print as .word and the listing goes on.
import sys, struct, capstone
d = open(sys.argv[1], 'rb').read()
s, e = int(sys.argv[2], 16), int(sys.argv[3], 16)
md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN)
for a in range(s, e, 4):
    off = 0x1c40 + (a - 0x10000000)        # section 0 starts at file offset 0x1c40, loaded at 0x10000000
    w = d[off:off + 4]
    ins = list(md.disasm(w, a))
    print('%x  %s' % (a, '%s %s' % (ins[0].mnemonic, ins[0].op_str) if ins else '.word 0x%08x' % struct.unpack('>I', w)[0]))
