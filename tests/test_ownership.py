import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import ownership  # noqa: E402


def test_shifted_operands():
    assert ownership.shifted(0xE0843100, 3) == 12  # add r3, r4, r0, lsl #2
    assert ownership.shifted(0xE0443E20, 0x80050000) == 8  # sub r3, r4, r0, lsr #28
    assert ownership.shifted(0xE0445E40, 0x80050000) == 0xFFFFFFF8  # sub r5, r4, r0, asr #28
    assert ownership.shifted(0xE0843060, 1) is None  # add r3, r4, r0, rrx
