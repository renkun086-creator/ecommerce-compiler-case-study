#!/usr/bin/env bash
set -euo pipefail

BIN="${1:-./build/ecommerce}"
PASS=0
FAIL=0

run_case() {
    local name="$1"
    local input="$2"
    local expected="$3"
    local output

    output="$(printf "%b" "$input" | "$BIN")"
    if grep -Fq "$expected" <<< "$output"; then
        echo "[PASS] $name"
        PASS=$((PASS + 1))
    else
        echo "[FAIL] $name"
        echo "  Expected substring: $expected"
        echo "  Actual output:"
        echo "$output"
        FAIL=$((FAIL + 1))
    fi
}

# TC-01: Add valid product
run_case "TC-01 Add valid product" "1\n101\n6\n" "Product added successfully!"

# TC-02: Register valid customer
run_case "TC-02 Register valid customer" "2\n501\n6\n" "Customer registered!"

# TC-03: Order invalid product
run_case "TC-03 Order invalid product" "2\n501\n3\n999\n501\n6\n" "Invalid ID or product unavailable!"

# TC-04: Cancel non-ordered product
run_case "TC-04 Cancel non-ordered product" "4\n999\n6\n" "Order not found!"

# TC-05: Valid discount entry
run_case "TC-05 Valid discount entry" "5\n50\n6\n" "Discount = Rs.50"

# TC-06: Negative discount entry
run_case "TC-06 Negative discount entry" "5\n-10\n6\n" "Invalid discount amount!"

# TC-07: Invalid menu option
run_case "TC-07 Invalid menu option" "9\n6\n" "Invalid choice!"

# TC-08: Program termination
run_case "TC-08 Clean exit" "6\n" "Exiting..."

# TC-09: Order first of two products; second remains available (verifies productIndex fix)
TC09_OUT="$(printf "1\n101\n1\n102\n2\n501\n3\n101\n501\n3\n102\n501\n6\n" | "$BIN")"
TC09_COUNT="$(grep -Fc "Order placed successfully!" <<< "$TC09_OUT")"
if [[ "$TC09_COUNT" -eq 2 ]]; then
    echo "[PASS] TC-09 Order first of two products, second stays available"
    PASS=$((PASS + 1))
else
    echo "[FAIL] TC-09 Expected 2 successful orders, got $TC09_COUNT"
    echo "$TC09_OUT"
    FAIL=$((FAIL + 1))
fi

# TC-10: Empty array order check (no negative index access)
run_case "TC-10 Empty array order check" "3\n101\n501\n6\n" "Invalid ID or product unavailable!"

# Extra: Ordering an already-ordered product fails
TC11_OUT="$(printf "1\n101\n2\n501\n3\n101\n501\n3\n101\n501\n6\n" | "$BIN")"
if grep -Fq "Order placed successfully!" <<< "$TC11_OUT" && grep -Fq "Invalid ID or product unavailable!" <<< "$TC11_OUT"; then
    echo "[PASS] Extra: Reject duplicate order of already-ordered product"
    PASS=$((PASS + 1))
else
    echo "[FAIL] Extra: Reject duplicate order"
    FAIL=$((FAIL + 1))
fi

# Extra: Cancel ordered product then re-order
TC12_OUT="$(printf "1\n101\n2\n501\n3\n101\n501\n4\n101\n3\n101\n501\n6\n" | "$BIN")"
if grep -Fq "Order cancelled successfully!" <<< "$TC12_OUT" && [[ "$(grep -Fc "Order placed successfully!" <<< "$TC12_OUT")" -eq 2 ]]; then
    echo "[PASS] Extra: Cancel and re-order product"
    PASS=$((PASS + 1))
else
    echo "[FAIL] Extra: Cancel and re-order product"
    FAIL=$((FAIL + 1))
fi

# Extra: Duplicate product and customer IDs rejected
run_case "Extra: Duplicate product ID rejected" "1\n101\n1\n101\n6\n" "Product ID already exists!"
run_case "Extra: Duplicate customer ID rejected" "2\n501\n2\n501\n6\n" "Customer ID already exists!"

# Extra: Non-numeric input recovery
run_case "Extra: Non-numeric menu input handled" "abc\n6\n" "Invalid input! Please enter a number."

echo ""
echo "Summary: $PASS passed, $FAIL failed."
exit "$FAIL"
