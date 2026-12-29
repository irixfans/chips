"""generated from devices/router_sn1/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 8fff081a5929348a3241d9f5d52dfbe7b6e26d4eef01273a6b75c10ffe717bc4
SN1 network router: port block, local routing table and remote reset mask (public header positions)"""

UNIT = 'router_sn1'
REGISTERS = {'port_parms': {'offset': 0, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'channel_test': {'offset': 16, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'reset_mask': {'offset': 24, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'local_table': {'offset': 512, 'access': 'rw', 'width': 64, 'count': 128, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'port_parms': {'mip_reset_enable': (29, 29), 'barrier_enable': (28, 28), 'deadlock_timeout': (27, 24), 'port_mate': (23, 21), 'hist_enable': (20, 20), 'hist_select': (19, 18), 'damq_vc_select': (17, 16), 'null_timeout': (15, 10), 'max_burst': (9, 0)}, 'channel_test': {'err_capture': (54, 54), 'clear': (53, 53), 'flit': (52, 50), 'cb_err': (49, 49), 'valid': (48, 48), 'data': (47, 28), 'mask': (27, 20), 'seed': (19, 0)}, 'reset_mask': {}, 'local_table': {'link8': (30, 28), 'link7': (26, 24), 'link6': (22, 20), 'link5': (18, 16), 'link4': (14, 12), 'link3': (10, 8), 'link2': (6, 4), 'link1': (2, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'LOCAL_ENTRIES': {'value': 128, 'count': 1, 'stride': 1}, 'MAX_PORTS': {'value': 8, 'count': 1, 'stride': 1}, 'META_ENTRIES': {'value': 16, 'count': 1, 'stride': 1}, 'RTABLE_FIELD_BITS': {'value': 3, 'count': 1, 'stride': 1}, 'RTABLE_FIELD_STRIDE_BITS': {'value': 4, 'count': 1, 'stride': 1}}
TESTS = []


def decode(name, value):
    """Field name -> value for a register or word."""
    return {f: (value >> lo) & ((1 << (hi - lo + 1)) - 1) for f, (hi, lo) in FIELDS[name].items()}


def encode(name, **fields):
    v = 0
    for f, x in fields.items():
        hi, lo = FIELDS[name][f]
        if x >> (hi - lo + 1):
            raise ValueError('%s.%s: %d does not fit' % (name, f, x))
        v |= x << lo
    return v


def describe(name, value):
    """decode, with enum labels where the field has an enum."""
    out = {}
    for f, x in decode(name, value).items():
        e = ENUMS.get(FIELD_ENUM.get('%s.%s' % (name, f)))
        out[f] = e.get(x, x) if e else x
    return out


def selftest():
    for name, value, expect in TESTS:
        got = decode(name, value)
        for f, want in expect.items():
            assert got[f] == want, (name, hex(value), f, got[f], want)
    return len(TESTS)


if __name__ == '__main__':
    print('%s: %d vectors ok' % (UNIT, selftest()))
