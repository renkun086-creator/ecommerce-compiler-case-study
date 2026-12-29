# E-Commerce Order & Cart Management System (Compiler Case Study)

A menu-driven C application demonstrating **Lexical Analysis and Symbol Table Management in Compilers**, based on the case study report. The original C source code from the report has been completed, corrected, and verified with automated tests.

## Bugs Fixed from the Original Report

1. **Out-of-bounds / wrong-product indexing in `case 3` (Place Order):**
   - *Original:* `if (foundProduct && foundCustomer && !ordered[i-1])` — after the search loop finished, `i` equaled `p`, checking the wrong product or reading `ordered[-1]` when `p == 0`.
   - *Fixed:* Tracks `productIndex = -1` inside the search loop, breaks on match, and relies on short-circuit evaluation in `if (foundProduct && foundCustomer && !ordered[productIndex])`.
2. **Incomplete source listing (`Appendix A`):**
   - Restored the missing `case 4` (Cancel Order), `case 5` (Apply Discount), `case 6` (Exit), and `default` branches.
3. **Array bounds / capacity validation:**
   - Added `MAX_ITEMS` (100) checks before inserting into `product[]` or `customer[]`.
4. **Duplicate ID validation:**
   - Prevents registering the same product ID or customer ID twice.
5. **Input validation & EOF handling (`scanf`):**
   - Added a `read_int()` helper to check `scanf` return values, clear invalid non-numeric input from `stdin`, and exit cleanly on EOF instead of looping infinitely.

## Project Structure

```text
.
├── Makefile
├── README.md
├── src/
│   └── ecommerce.c
└── tests/
    └── test_ecommerce.sh
```

## Build, Run & Test

Requires `gcc` (C11) and `make`.

```bash
# Compile with -std=c11 -Wall -Wextra -Werror -O2
make

# Run interactively
make run

# Run automated tests (TC-01 through TC-10 + edge cases)
make test

# Remove build artifacts
make clean
```

## Menu Operations

1. **Add Product** — Register a unique product ID (up to 100 products).
2. **Register Customer** — Register a unique customer ID (up to 100 customers).
3. **Place Order** — Verify product and customer IDs, ensure availability, and mark ordered.
4. **Cancel Order** — Reset order status to available for a matching ordered product.
5. **Apply Discount** — Validate and display a non-negative discount amount.
6. **Exit** — Terminate cleanly with exit code `0`.

## Test Coverage

All 10 test cases from Section 13.1 of the report are verified in `tests/test_ecommerce.sh`:

| ID | Scenario | Status |
|---|---|---|
| TC-01 | Add valid product | Covered |
| TC-02 | Register valid customer | Covered |
| TC-03 | Order invalid product | Covered |
| TC-04 | Cancel non-ordered product | Covered |
| TC-05 | Valid discount entry | Covered |
| TC-06 | Negative discount entry | Covered |
| TC-07 | Invalid menu option | Covered |
| TC-08 | Program termination | Covered |
| TC-09 | Order first of two products; second remains available | Covered |
| TC-10 | Empty array order check (no negative index access) | Covered |
| Extra | Reject duplicate orders, cancel & re-order, duplicate IDs, non-numeric input | Covered |
