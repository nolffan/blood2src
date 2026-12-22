#!/usr/bin/env python3
"""mkd3d9.py -- the compiles of d3d9.ren (docs/MODERN.md, M-21).

d3d9.ren is D3D.REN's source compiled again with /D LITHTECH_D3D9 (from
shogosrc's build/mkd3d9.py). This script reads the D3DRen project's compile
rules that ext/tools/dsp2mk.py wrote (.build/Engine.mk) and writes the same
rules (the same sources, compiler, environment and flags: shogosrc's d3d
files without lmsurfaces.cpp, lmworld.cpp and lmclip.cpp, and the Blood II
files of src/engine-blood2/d3d/) for an object in
src/engine-blood2/projects/D3D9Ren/Release/, with /D LITHTECH_D3D9 added.
It also writes P_D3D9Ren_TWINS, the list of these objects. build/build.mk
includes the output in the modern build only.

    python3 build/mkd3d9.py <Engine.mk> <out.mk>
"""

import re
import sys

PROJ = 'src/engine-blood2/projects/D3DRen'
RULE = re.compile(r'^\$\(eval \$\(call compile,' + re.escape(PROJ) + r'/Release/([A-Za-z0-9_]+)\.obj,'
                  r'(' + re.escape(PROJ) + r',.*) /FoRelease\\ /c,wine-drives\)\)$')


def main():
    src, out = sys.argv[1], sys.argv[2]
    rules, objs = [], []
    with open(src) as f:
        for line in f:
            m = RULE.match(line.rstrip('\n'))
            if not m:
                continue
            name, rest = m.group(1), m.group(2)
            obj = 'src/engine-blood2/projects/D3D9Ren/Release/%s.obj' % name
            objs.append(obj)
            rules.append('$(eval $(call compile,%s,%s /D LITHTECH_D3D9 /Fo..\\D3D9Ren\\Release\\ /c,wine-drives))'
                         % (obj, rest))
    if not objs:
        sys.exit('mkd3d9.py: no D3DRen compile rules in %s' % src)
    with open(out, 'w') as f:
        f.write('# Written by build/mkd3d9.py from %s. Do not edit.\n' % src)
        f.write('\n'.join(rules) + '\n')
        f.write('P_D3D9Ren_TWINS := %s\n' % ' '.join(objs))


if __name__ == '__main__':
    main()
