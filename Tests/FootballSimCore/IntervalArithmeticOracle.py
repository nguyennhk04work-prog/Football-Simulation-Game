#!/usr/bin/env python3
"""Exact-rational oracle for the represented binary long-double test values."""

from fractions import Fraction
import subprocess
import sys


def decode_exact_binary(encoded: str) -> Fraction:
    sign, bits, exponent_text = encoded.split(",")
    significand = int(bits, 2) if bits else 0
    exponent = int(exponent_text)
    value = Fraction(significand)
    if exponent >= 0:
        value *= 1 << exponent
    else:
        value /= 1 << (-exponent)
    return -value if sign == "-" else value


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: IntervalArithmeticOracle.py <oracle-dump-executable>",
              file=sys.stderr)
        return 2

    completed = subprocess.run(
        [sys.argv[1]], check=False, capture_output=True, text=True
    )
    if completed.returncode == 77:
        print("SKIP: interval arithmetic environment is unsupported")
        return 77
    if completed.returncode != 0:
        print(completed.stderr, file=sys.stderr)
        return completed.returncode

    records = {}
    for line in completed.stdout.splitlines():
        fields = line.split("|")
        require(len(fields) > 1 and fields[1] != "INVALID",
                f"oracle fixture unexpectedly produced an invalid interval: {line}")
        records[fields[0]] = [decode_exact_binary(field) for field in fields[1:]]

    for operation in ("add", "subtract", "multiply_mixed", "divide",
                      "square", "sqrt", "add_narrow", "add_wide"):
        require(operation in records, f"missing oracle record: {operation}")

    def check_binary(name: str, exact_lower: Fraction,
                     exact_upper: Fraction) -> None:
        values = records[name]
        require(len(values) == 6, f"{name}: malformed record")
        actual_lower, actual_upper = values[4], values[5]
        require(actual_lower <= exact_lower,
                f"{name}: lower endpoint does not enclose exact result")
        require(actual_upper >= exact_upper,
                f"{name}: upper endpoint does not enclose exact result")

    a_lo, a_hi, b_lo, b_hi, _, _ = records["add"]
    check_binary("add", a_lo + b_lo, a_hi + b_hi)

    a_lo, a_hi, b_lo, b_hi, _, _ = records["subtract"]
    check_binary("subtract", a_lo - b_hi, a_hi - b_lo)

    for name in ("multiply_mixed", "divide"):
        a_lo, a_hi, b_lo, b_hi, _, _ = records[name]
        if name == "divide":
            require(not (b_lo <= 0 <= b_hi),
                    "division fixture denominator unexpectedly contains zero")
            candidates = (a_lo / b_lo, a_lo / b_hi,
                          a_hi / b_lo, a_hi / b_hi)
        else:
            candidates = (a_lo * b_lo, a_lo * b_hi,
                          a_hi * b_lo, a_hi * b_hi)
        check_binary(name, min(candidates), max(candidates))

    lo, hi, result_lo, result_hi = records["square"]
    exact_square_lower = Fraction(0) if lo <= 0 <= hi else min(lo * lo, hi * hi)
    exact_square_upper = max(lo * lo, hi * hi)
    require(result_lo <= exact_square_lower and result_hi >= exact_square_upper,
            "square: interval does not enclose exact square range")

    lo, hi, result_lo, result_hi = records["sqrt"]
    require(lo >= 0, "sqrt fixture unexpectedly has a negative lower endpoint")
    require(result_lo >= 0 and result_lo * result_lo <= lo,
            "sqrt: lower endpoint is not a conservative square-root bound")
    require(result_hi >= 0 and result_hi * result_hi >= hi,
            "sqrt: upper endpoint is not a conservative square-root bound")

    for name in ("subnormal_product", "underflow_product"):
        if name in records:
            a_lo, a_hi, b_lo, b_hi, result_lo, result_hi = records[name]
            exact_products = (a_lo * b_lo, a_lo * b_hi,
                              a_hi * b_lo, a_hi * b_hi)
            require(result_lo <= min(exact_products) and
                    result_hi >= max(exact_products),
                    f"{name}: exact subnormal result is not enclosed")

    narrow = records["add_narrow"]
    wide = records["add_wide"]
    require(narrow[4] >= wide[4] and narrow[5] <= wide[5],
            "addition endpoint monotonicity failed for nested input intervals")

    print(f"PASS: exact Fraction oracle validated {len(records)} interval records")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except AssertionError as error:
        print(f"FAIL: {error}", file=sys.stderr)
        raise SystemExit(1)
