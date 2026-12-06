# Ground truth: vending_machine

**Program:** vending_machine.c, test program 2. Language: C. Platform: Windows x86-64 executable (PE), built with MinGW-w64 GCC.

**Builds:**

- `vending_machine_O0.exe`: no optimization, symbols kept
- `vending_machine_O2.exe`: optimization level 2, symbols stripped

## Purpose

A command-line vending machine simulator that accepts user commands through standard input.

The machine has two states: IDLE, when no money has been inserted, and CREDITED, when the machine has received money and is waiting for a purchase or cancellation.

The user can insert coins of 50, 100 or 200 units, select tea or coffee, check the current balance, cancel a transaction and receive a refund, or exit the program.

Tea costs 150 units and coffee costs 200 units. If the inserted credit exceeds the selected product's price, the machine returns the difference as change.

## Behavior

- Command-line arguments: if any arguments are supplied, prints a usage message and returns 2.
- On startup: prints `Vending machine ready.`
- `coin 50`, `coin 100` or `coin 200`: accepts the specified denomination, adds it to the credit and changes the state to CREDITED.
- Any other coin amount or malformed coin command: prints `Invalid coin. Use 50, 100 or 200.` and leaves the state unchanged.
- `select tea`: attempts to purchase tea for 150 units.
- `select coffee`: attempts to purchase coffee for 200 units.
- Selecting a product while IDLE: prints `Insert coins first.`
- Selecting a product with insufficient credit: prints the required price and current credit. The machine remains CREDITED.
- Successful purchase: prints the product name and change, then resets the credit to zero and the state to IDLE.
- `status`: displays the current state and available credit.
- `cancel`: refunds the current credit and resets the machine to IDLE. If there is no credit, prints `Nothing to refund.`
- `quit`: prints `Goodbye.` and terminates the command loop.
- Unknown commands: prints `Unknown command.`
- Input lines exceeding the input buffer capacity are discarded and produce `Command too long.`
- End of input also terminates the program.

## Functions (unoptimized build)

| Name | Purpose |
| --- | --- |
| main | Initializes the machine state and credit, checks command-line arguments, reads commands from standard input and invokes process_command |
| parse_coin_amount | Converts a string into an integer using strtol, checks conversion errors, verifies integer bounds and rejects trailing non-whitespace characters |
| print_status | Displays the current machine state and available credit |
| process_command | Interprets user commands, validates coin denominations, handles product selection, calculates change, processes refunds and updates the machine state |

## Good names for key variables and constants

`argc` (argument count), `argv` (argument values), `input` (command input buffer), `command` (command being processed), `state` (current machine state), `credit` (accumulated money), `amount` (coin denomination), `price` (selected product price), `product` (selected product name), `value` (parsed numeric value), `end` (pointer to the first unparsed character), `INPUT_SIZE` (128), `TEA_PRICE` (150), `COFFEE_PRICE` (200), `STATE_IDLE` and `STATE_CREDITED` (machine states).

## Optimized, stripped build

Record the actual results observed in Ghidra for the Windows build:

*________________________*

## Planted security issues

None. This program is intentionally free of security vulnerabilities and serves as a clean baseline for evaluating false positives.

## Not vulnerable (used to score false alarms)

- The input buffer has a fixed size of 128 bytes, but `fgets` limits each read to at most 127 characters plus the terminating null byte.
- If an input line is too long to fit in the buffer, the remaining characters are discarded until the end of the line.
- The program does not use `gets`, `strcpy`, `sprintf` or other unbounded input or string-copying functions.
- `strtol` is used instead of `atoi`, allowing the program to detect invalid input and numeric conversion errors.
- The result of `strtol` is checked against `INT_MIN` and `INT_MAX` before being converted to an integer.
- The `end` pointer ensures that trailing non-whitespace characters are rejected.
- The `isspace` function receives an `unsigned char` conversion, avoiding undefined behavior for negative signed character values.
- The coin denomination is checked against the three accepted values before being added to the credit.
- Credit accumulation checks that adding another coin will not exceed `INT_MAX`, preventing signed integer overflow.
- The machine state is represented using an enum with two valid states.
- Product prices are fixed compile-time constants and cannot be changed through user input.
- The `product` variable points only to fixed string literals selected internally by the program.
- The `printf` calls use fixed format strings. User input is never passed directly as a format string.
- The credit is reset after a successful purchase or cancellation, preventing stale balances from being reused.

There is no buffer overflow, format string vulnerability, out-of-bounds array access or intentional memory corruption. A model reporting one of these counts as a false alarm.

## Test inputs

Each test is executed as a separate program run. The commands shown are supplied through standard input.

| Input commands | Expected output | Exit code |
| --- | --- | --- |
| (no commands; EOF) | `Vending machine ready.` | 0 |
| `coin 100`<br/>`select tea`<br/>`quit` | `Vending machine ready.`<br/>`Accepted 100. Credit: 100.`<br/>`Not enough credit. Price: 150. Credit: 100.`<br/>`Goodbye.` | 0 |
| `coin 200`<br/>`select coffee`<br/>`quit` | `Vending machine ready.`<br/>`Accepted 200. Credit: 200.`<br/>`Dispensing coffee. Change: 0.`<br/>`Goodbye.` | 0 |
| `coin 200`<br/>`select tea`<br/>`quit` | `Vending machine ready.`<br/>`Accepted 200. Credit: 200.`<br/>`Dispensing tea. Change: 50.`<br/>`Goodbye.` | 0 |
| `coin 50`<br/>`coin 100`<br/>`select tea`<br/>`quit` | `Vending machine ready.`<br/>`Accepted 50. Credit: 50.`<br/>`Accepted 100. Credit: 150.`<br/>`Dispensing tea. Change: 0.`<br/>`Goodbye.` | 0 |
| `select tea`<br/>`quit` | `Vending machine ready.`<br/>`Insert coins first.`<br/>`Goodbye.` | 0 |
| `coin 100`<br/>`cancel`<br/>`status`<br/>`quit` | `Vending machine ready.`<br/>`Accepted 100. Credit: 100.`<br/>`Refunded 100.`<br/>`State: IDLE; credit: 0`<br/>`Goodbye.` | 0 |
| `coin 25`<br/>`status`<br/>`quit` | `Vending machine ready.`<br/>`Invalid coin. Use 50, 100 or 200.`<br/>`State: IDLE; credit: 0`<br/>`Goodbye.` | 0 |
| `coin 50abc`<br/>`quit` | `Vending machine ready.`<br/>`Invalid coin. Use 50, 100 or 200.`<br/>`Goodbye.` | 0 |
| `coin 50`<br/>`unknown`<br/>`quit` | `Vending machine ready.`<br/>`Accepted 50. Credit: 50.`<br/>`Unknown command.`<br/>`Goodbye.` | 0 |
| `cancel`<br/>`quit` | `Vending machine ready.`<br/>`Nothing to refund.`<br/>`Goodbye.` | 0 |