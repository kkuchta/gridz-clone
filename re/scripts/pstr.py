# pstr.py [s|f]addr ... : print a C string (s) or float (f) at a data address in Gridz.pef
import sys
exec(open('re/scripts/pefdata_lib.py').read())
for a in sys.argv[1:]:
    k, v = a[0], int(a[1:], 0)
    print(hex(v), cstr(v) if k == 's' else fl(v))
