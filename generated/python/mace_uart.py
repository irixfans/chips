"""generated from devices/mace_uart/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 1076fde432b9bfabf396c6c66d485fb601d8978845eaac8ab6f687d7d4d4668e
O2 MACE external 16550-compatible serial port (TI TL16PIR552 UART)"""

UNIT = 'mace_uart'
REGISTERS = {'data': {'offset': 0, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ier': {'offset': 256, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 0, 'grade': 'established'}, 'iir': {'offset': 512, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 1, 'grade': 'established'}, 'lcr': {'offset': 768, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 0, 'grade': 'established'}, 'mcr': {'offset': 1024, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 0, 'grade': 'established'}, 'lsr': {'offset': 1280, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 96, 'grade': 'established'}, 'msr': {'offset': 1536, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'scratch': {'offset': 1792, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'dll': {'offset': 0, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'dlab', 'reset': 'unknown', 'grade': 'established'}, 'dlm': {'offset': 256, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'dlab', 'reset': 'unknown', 'grade': 'established'}, 'prescaler': {'offset': 1792, 'access': 'unknown', 'width': 8, 'count': 1, 'stride': 1, 'space': 'dlab', 'reset': 'unknown', 'grade': 'established'}, 'fcr': {'offset': 512, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'fcr', 'reset': 0, 'grade': 'established'}}
WORDS = {}
FIELDS = {'data': {}, 'ier': {'modem_status': (3, 3), 'line_status': (2, 2), 'tx_empty': (1, 1), 'rx_data': (0, 0)}, 'iir': {'fifos_enabled': (7, 6), 'id': (3, 1), 'no_interrupt': (0, 0)}, 'lcr': {'dlab': (7, 7), 'set_break': (6, 6), 'stick_parity': (5, 5), 'even_parity': (4, 4), 'parity_enable': (3, 3), 'stop_bits': (2, 2), 'word_length': (1, 0)}, 'mcr': {'autoflow': (5, 5), 'loopback': (4, 4), 'ext_int_enable': (3, 3), 'out1': (2, 2), 'rts': (1, 1), 'dtr': (0, 0)}, 'lsr': {'fifo_error': (7, 7), 'tx_empty': (6, 6), 'tx_holding_empty': (5, 5), 'break_received': (4, 4), 'framing_error': (3, 3), 'parity_error': (2, 2), 'overrun': (1, 1), 'data_ready': (0, 0)}, 'msr': {'dcd': (7, 7), 'ri': (6, 6), 'dsr': (5, 5), 'cts': (4, 4), 'delta_dcd': (3, 3), 'ring_trailing_edge': (2, 2), 'delta_dsr': (1, 1), 'delta_cts': (0, 0)}, 'scratch': {}, 'dll': {}, 'dlm': {}, 'prescaler': {'divide': (5, 0)}, 'fcr': {'rx_trigger': (7, 6), 'dma_mode': (3, 3), 'tx_reset': (2, 2), 'rx_reset': (1, 1), 'enable': (0, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'FIFO_DEPTH': {'value': 16, 'count': 1, 'stride': 1}, 'REG_STRIDE': {'value': 256, 'count': 1, 'stride': 1}, 'SERIAL_A_BASE': {'value': 523829248, 'count': 1, 'stride': 1}, 'SERIAL_B_BASE': {'value': 523862016, 'count': 1, 'stride': 1}}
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
