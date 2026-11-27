#!/usr/bin/env python3
# A small AVM2 (ABC) reader: the classes of a SWF's DoABC tags and a disassembly of chosen methods.
# usage: abcdump.py MOVIE.swf [--classes] [--class NAME ...] [--grep TEXT]
import sys, zlib, struct, argparse

def swf_tags(path):
    b = open(path, 'rb').read()
    body = zlib.decompress(b[8:]) if b[:3] == b'CWS' else b[8:]
    nbits = body[0] >> 3; pos = (5 + 4 * nbits + 7) // 8 + 4
    while pos + 2 <= len(body):
        h = struct.unpack('<H', body[pos:pos + 2])[0]; pos += 2
        code, l = h >> 6, h & 0x3f
        if l == 0x3f: l = struct.unpack('<I', body[pos:pos + 4])[0]; pos += 4
        yield code, body[pos:pos + l]
        pos += l
        if code == 0: break

class R:
    def __init__(s, d, p=0): s.d, s.p = d, p
    def u8(s): v = s.d[s.p]; s.p += 1; return v
    def u16(s): v = struct.unpack('<H', s.d[s.p:s.p + 2])[0]; s.p += 2; return v
    def s24(s): v = int.from_bytes(s.d[s.p:s.p + 3], 'little', signed=True); s.p += 3; return v
    def u30(s):
        r = 0; sh = 0
        for _ in range(5):
            b = s.u8(); r |= (b & 0x7f) << sh; sh += 7
            if not b & 0x80: break
        return r
    def s32(s):
        v = s.u30()
        return v - (1 << 32) if v & 0x80000000 else v
    def d64(s): v = struct.unpack('<d', s.d[s.p:s.p + 8])[0]; s.p += 8; return v

class ABC:
    def __init__(s, data):
        r = R(data); r.u16(); r.u16()
        n = r.u30(); s.ints = [0] + [r.s32() for _ in range(max(0, n - 1))]
        n = r.u30(); s.uints = [0] + [r.u30() for _ in range(max(0, n - 1))]
        n = r.u30(); s.dbls = [0.0] + [r.d64() for _ in range(max(0, n - 1))]
        n = r.u30(); s.strs = ['*']
        for _ in range(max(0, n - 1)):
            l = r.u30(); s.strs.append(data[r.p:r.p + l].decode('utf8', 'replace')); r.p += l
        n = r.u30(); s.ns = [('', '*')]
        for _ in range(max(0, n - 1)): k = r.u8(); s.ns.append((k, s.strs[r.u30()]))
        n = r.u30(); s.nss = [[]]
        for _ in range(max(0, n - 1)): c = r.u30(); s.nss.append([r.u30() for _ in range(c)])
        n = r.u30(); s.mn = [None]
        for _ in range(max(0, n - 1)):
            k = r.u8()
            if k in (0x07, 0x0D): ns = r.u30(); nm = r.u30(); s.mn.append(('Q', ns, nm))
            elif k in (0x0F, 0x10): s.mn.append(('RTQ', 0, r.u30()))
            elif k in (0x11, 0x12): s.mn.append(('RTQL', 0, 0))
            elif k in (0x09, 0x0E): nm = r.u30(); nss = r.u30(); s.mn.append(('M', nss, nm))
            elif k in (0x1B, 0x1C): s.mn.append(('ML', r.u30(), 0))
            elif k == 0x1D:
                base = r.u30(); c = r.u30(); ps = [r.u30() for _ in range(c)]; s.mn.append(('T', base, ps))
            else: raise ValueError('multiname kind %x' % k)
        n = r.u30(); s.methods = []
        for _ in range(n):
            pc = r.u30(); rt = r.u30(); pt = [r.u30() for _ in range(pc)]; nm = r.u30(); fl = r.u8()
            if fl & 0x08:
                oc = r.u30()
                for _ in range(oc): r.u30(); r.u8()
            if fl & 0x80: [r.u30() for _ in range(pc)]
            s.methods.append({'name': s.strs[nm], 'params': pt, 'ret': rt, 'body': None})
        n = r.u30()
        for _ in range(n):
            r.u30(); c = r.u30()
            for _ in range(c): r.u30(); r.u30()
        n = r.u30(); s.inst = []
        for _ in range(n):
            nm = r.u30(); sup = r.u30(); fl = r.u8()
            if fl & 0x08: r.u30()
            ic = r.u30(); [r.u30() for _ in range(ic)]
            ii = r.u30(); tr = s.traits(r)
            s.inst.append({'name': nm, 'super': sup, 'iinit': ii, 'traits': tr})
        s.cls = []
        for _ in range(n): ci = r.u30(); s.cls.append({'cinit': ci, 'traits': s.traits(r)})
        n = r.u30(); s.scripts = []
        for _ in range(n): si = r.u30(); s.scripts.append({'init': si, 'traits': s.traits(r)})
        n = r.u30()
        for _ in range(n):
            m = r.u30(); r.u30(); r.u30(); r.u30(); r.u30()
            cl = r.u30(); code = data[r.p:r.p + cl]; r.p += cl
            ec = r.u30(); ex = []
            for _ in range(ec): ex.append((r.u30(), r.u30(), r.u30(), r.u30(), r.u30()))
            tr = s.traits(r)
            s.methods[m]['body'] = code; s.methods[m]['ex'] = ex

    def traits(s, r):
        out = []
        for _ in range(r.u30()):
            nm = r.u30(); k = r.u8(); kind = k & 0x0f
            if kind in (0, 6): r.u30(); r.u30(); vi = r.u30(); (r.u8() if vi else None); out.append((nm, 'slot', None))
            elif kind in (1, 2, 3): r.u30(); m = r.u30(); out.append((nm, {1: 'method', 2: 'getter', 3: 'setter'}[kind], m))
            elif kind == 4: r.u30(); c = r.u30(); out.append((nm, 'class', c))
            elif kind == 5: r.u30(); m = r.u30(); out.append((nm, 'function', m))
            if k >> 4 & 0x04:
                for _ in range(r.u30()): r.u30()
        return out

    def name(s, i):
        if i == 0 or i >= len(s.mn) or s.mn[i] is None: return '*'
        k, a, b = s.mn[i]
        if k == 'Q': return (s.ns[a][1] + '::' if s.ns[a][1] else '') + s.strs[b]
        if k == 'M': return s.strs[b]
        if k == 'RTQ': return s.strs[b]
        if k == 'T': return s.name(a) + '.<' + ','.join(s.name(p) for p in b) + '>'
        return k

# opcode: (mnemonic, operands) with u = u30, b = byte, s = s24 branch, S = lookupswitch
OPS = {0x01: ('bkpt', ''), 0x02: ('nop', ''), 0x03: ('throw', ''), 0x04: ('getsuper', 'm'), 0x05: ('setsuper', 'm'),
 0x06: ('dxns', 'u'), 0x07: ('dxnslate', ''), 0x08: ('kill', 'u'), 0x09: ('label', ''), 0x0c: ('ifnlt', 's'),
 0x0d: ('ifnle', 's'), 0x0e: ('ifngt', 's'), 0x0f: ('ifnge', 's'), 0x10: ('jump', 's'), 0x11: ('iftrue', 's'),
 0x12: ('iffalse', 's'), 0x13: ('ifeq', 's'), 0x14: ('ifne', 's'), 0x15: ('iflt', 's'), 0x16: ('ifle', 's'),
 0x17: ('ifgt', 's'), 0x18: ('ifge', 's'), 0x19: ('ifstricteq', 's'), 0x1a: ('ifstrictne', 's'), 0x1b: ('lookupswitch', 'S'),
 0x1c: ('pushwith', ''), 0x1d: ('popscope', ''), 0x1e: ('nextname', ''), 0x1f: ('hasnext', ''), 0x20: ('pushnull', ''),
 0x21: ('pushundefined', ''), 0x23: ('nextvalue', ''), 0x24: ('pushbyte', 'b'), 0x25: ('pushshort', 'u'),
 0x26: ('pushtrue', ''), 0x27: ('pushfalse', ''), 0x28: ('pushnan', ''), 0x29: ('pop', ''), 0x2a: ('dup', ''),
 0x2b: ('swap', ''), 0x2c: ('pushstring', 'str'), 0x2d: ('pushint', 'int'), 0x2e: ('pushuint', 'u'), 0x2f: ('pushdouble', 'dbl'),
 0x30: ('pushscope', ''), 0x31: ('pushnamespace', 'u'), 0x32: ('hasnext2', 'uu'), 0x35: ('li8', ''), 0x40: ('newfunction', 'u'),
 0x41: ('call', 'u'), 0x42: ('construct', 'u'), 0x43: ('callmethod', 'uu'), 0x44: ('callstatic', 'uu'),
 0x45: ('callsuper', 'mu'), 0x46: ('callproperty', 'mu'), 0x47: ('returnvoid', ''), 0x48: ('returnvalue', ''),
 0x49: ('constructsuper', 'u'), 0x4a: ('constructprop', 'mu'), 0x4c: ('callproplex', 'mu'), 0x4e: ('callsupervoid', 'mu'),
 0x4f: ('callpropvoid', 'mu'), 0x53: ('applytype', 'u'), 0x55: ('newobject', 'u'), 0x56: ('newarray', 'u'),
 0x57: ('newactivation', ''), 0x58: ('newclass', 'u'), 0x59: ('getdescendants', 'm'), 0x5a: ('newcatch', 'u'),
 0x5d: ('findpropstrict', 'm'), 0x5e: ('findproperty', 'm'), 0x5f: ('finddef', 'm'), 0x60: ('getlex', 'm'),
 0x61: ('setproperty', 'm'), 0x62: ('getlocal', 'u'), 0x63: ('setlocal', 'u'), 0x64: ('getglobalscope', ''),
 0x65: ('getscopeobject', 'b'), 0x66: ('getproperty', 'm'), 0x68: ('initproperty', 'm'), 0x6a: ('deleteproperty', 'm'),
 0x6c: ('getslot', 'u'), 0x6d: ('setslot', 'u'), 0x6e: ('getglobalslot', 'u'), 0x6f: ('setglobalslot', 'u'),
 0x70: ('convert_s', ''), 0x71: ('esc_xelem', ''), 0x72: ('esc_xattr', ''), 0x73: ('convert_i', ''), 0x74: ('convert_u', ''),
 0x75: ('convert_d', ''), 0x76: ('convert_b', ''), 0x77: ('convert_o', ''), 0x78: ('checkfilter', ''), 0x80: ('coerce', 'm'),
 0x82: ('coerce_a', ''), 0x85: ('coerce_s', ''), 0x86: ('astype', 'm'), 0x87: ('astypelate', ''), 0x90: ('negate', ''),
 0x91: ('increment', ''), 0x92: ('inclocal', 'u'), 0x93: ('decrement', ''), 0x94: ('declocal', 'u'), 0x95: ('typeof', ''),
 0x96: ('not', ''), 0x97: ('bitnot', ''), 0xa0: ('add', ''), 0xa1: ('subtract', ''), 0xa2: ('multiply', ''), 0xa3: ('divide', ''),
 0xa4: ('modulo', ''), 0xa5: ('lshift', ''), 0xa6: ('rshift', ''), 0xa7: ('urshift', ''), 0xa8: ('bitand', ''), 0xa9: ('bitor', ''),
 0xaa: ('bitxor', ''), 0xab: ('equals', ''), 0xac: ('strictequals', ''), 0xad: ('lessthan', ''), 0xae: ('lessequals', ''),
 0xaf: ('greaterthan', ''), 0xb0: ('greaterequals', ''), 0xb1: ('instanceof', ''), 0xb2: ('istype', 'm'), 0xb3: ('istypelate', ''),
 0xb4: ('in', ''), 0xc0: ('increment_i', ''), 0xc1: ('decrement_i', ''), 0xc2: ('inclocal_i', 'u'), 0xc3: ('declocal_i', 'u'),
 0xc4: ('negate_i', ''), 0xc5: ('add_i', ''), 0xc6: ('subtract_i', ''), 0xc7: ('multiply_i', ''), 0xd0: ('getlocal_0', ''),
 0xd1: ('getlocal_1', ''), 0xd2: ('getlocal_2', ''), 0xd3: ('getlocal_3', ''), 0xd4: ('setlocal_0', ''), 0xd5: ('setlocal_1', ''),
 0xd6: ('setlocal_2', ''), 0xd7: ('setlocal_3', ''), 0xef: ('debug', 'bubu'), 0xf0: ('debugline', 'u'), 0xf1: ('debugfile', 'u')}

def dis(a, code):
    r = R(code); out = []
    while r.p < len(code):
        at = r.p; op = r.u8()
        if op not in OPS: out.append('%4d ?? %02x' % (at, op)); break
        nm, fmt = OPS[op]; args = []
        if fmt == 'S':
            base = at; d = r.s24(); c = r.u30(); cs = [r.s24() for _ in range(c + 1)]
            args = ['default %d' % (base + d)] + [str(base + x) for x in cs]
        else:
            i = 0
            while i < len(fmt):
                f = fmt[i]
                if fmt[i:i + 3] == 'str': args.append(repr(a.strs[r.u30()])[:120]); i += 3; continue
                if fmt[i:i + 3] == 'int': args.append(str(a.ints[r.u30()])); i += 3; continue
                if fmt[i:i + 3] == 'dbl': args.append(str(a.dbls[r.u30()])); i += 3; continue
                if f == 'm': args.append(a.name(r.u30()))
                elif f == 'u': args.append(str(r.u30()))
                elif f == 'b': args.append(str(r.u8()))
                elif f == 's': d = r.s24(); args.append('-> %d' % (r.p + d))
                i += 1
        out.append('%4d %s %s' % (at, nm, ' '.join(args)))
    return out

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('swf'); ap.add_argument('--classes', action='store_true')
    ap.add_argument('--class', dest='cls', action='append', default=[]); ap.add_argument('--grep')
    ap.add_argument('--symbols', action='store_true')
    o = ap.parse_args()
    abcs = []
    for code, d in swf_tags(o.swf):
        if code == 82:
            p = 4; e = d.index(b'\0', p); abcs.append((d[p:e].decode('latin1'), ABC(d[e + 1:])))
        elif code == 72: abcs.append(('', ABC(d)))
        elif code == 76 and o.symbols:
            r = R(d); n = r.u16()
            for _ in range(n):
                cid = r.u16(); e = d.index(b'\0', r.p); print('symbol', cid, d[r.p:e].decode('latin1')); r.p = e + 1
    for tag, a in abcs:
        for ci, ins in enumerate(a.inst):
            cname = a.name(ins['name'])
            if o.classes: print('%s class %s extends %s' % (tag, cname, a.name(ins['super'])))
            if o.cls and not any(c == cname or cname.endswith('::' + c) for c in o.cls): continue
            if not o.cls and not o.grep: continue
            members = [('<iinit>', ins['iinit'])] + [(a.name(n), m) for n, k, m in ins['traits'] if k in ('method', 'getter', 'setter')]
            members += [('<cinit>', a.cls[ci]['cinit'])] + [('static ' + a.name(n), m) for n, k, m in a.cls[ci]['traits'] if k in ('method', 'getter', 'setter')]
            for mname, mi in members:
                body = a.methods[mi]['body']
                if body is None: continue
                lines = dis(a, body)
                if o.grep and not any(o.grep in l for l in lines): continue
                print('==== %s.%s (method %d, %d bytes, %d handlers)' % (cname, mname, mi, len(body), len(a.methods[mi].get('ex', []))))
                print('\n'.join(lines))

main()
