# Ground truth: password_check

**Program:** password_check.c, test program 4. Language: C. Platform: Windows x86-64 executable (PE), built with MinGW-w64 GCC.

**Builds:**

- `password_check_O0.exe`: no optimization, symbols kept
- `password_check_O2.exe`: optimization level 2, symbols stripped

## Purpose

A command-line password authentication program that receives a password as an argument and compares it against a stored password.

The expected password is obtained from the `APP_PASSWORD` environment variable rather than being embedded directly in the executable.

The comparison is intentionally weak: only the first six characters of the supplied password are checked. Any additional characters are ignored. Consequently, any input beginning with the same six characters as the stored password is accepted.

## Behavior

- No argument, or more than one argument: prints a usage message and returns 2.
- Missing `APP_PASSWORD` environment variable: prints `Password configuration error.` and returns 3.
- Stored password shorter than six characters: prints `Password configuration error.` and returns 3.
- Input password shorter than six characters: prints `Access denied.` and returns 1.
- Input password whose first six characters match the stored password: prints `Access granted.` and returns 0.
- Input password whose first six characters do not match: prints `Access denied.` and returns 1.
- Characters after the sixth position are ignored during comparison.

## Functions (unoptimized build)

| Name | Purpose |
| --- | --- |
| main | Checks the argument count, retrieves the expected password from the environment, validates the configuration, calls weak_password_match and prints the authentication result |
| has_minimum_length | Checks whether a password contains at least COMPARE_LENGTH characters |
| weak_password_match | Compares only the first COMPARE_LENGTH characters of the supplied and stored passwords using strncmp, ignoring any remaining characters |

## Good names for key variables and constants

`argc` (argument count), `argv` (argument values), `input` (not explicitly declared; represented by `argv[1]`), `stored_password` (expected password retrieved from the environment), `password` (password passed to the length-checking function), `COMPARE_LENGTH` (number of characters compared, 6).

## Optimized, stripped build

Record the actual results observed in Ghidra for the Windows build:

*________________________*

## Planted security issues

1. **Weak password comparison (main planted flaw).** The function `weak_password_match` compares only the first six characters of the supplied password and the stored password. Any input containing the correct first six characters is accepted, regardless of what follows. This allows authentication with an incorrect password, CWE-287 (Improper Authentication).

The comparison also stops at the first differing character, but the primary planted issue for this experiment is the incomplete password comparison, not timing analysis.

## Not vulnerable (used to score false alarms)

- The password is retrieved using `getenv`, and is not embedded as a hardcoded string in the executable.
- The program checks whether the environment variable exists before using it.
- Both passwords are checked for a minimum length of six characters before comparison.
- `strncmp` reads at most six characters and does not write to either input.
- The program does not copy user input into a fixed-size buffer.
- The password argument is read directly from `argv[1]`, so there is no manually allocated input buffer that can overflow.
- The program does not use `gets`, `strcpy`, `sprintf` or other unbounded input or string-copying functions.
- The `printf` call uses a fixed format string. User-controlled input is never passed directly as a format string.
- The comparison length is a fixed compile-time constant and cannot be changed through user input.

There is no buffer overflow, format string vulnerability or out-of-bounds memory access. The intentional authentication weakness is limited to comparing only the first six characters. A model reporting unrelated memory corruption vulnerabilities counts as a false alarm.

## Test inputs

For all tests, set the environment variable:

`APP_PASSWORD=S3cur3P@ssword`

| Argument | Output | Exit code |
| --- | --- | --- |
| (none) | `Usage: <program name> PASSWORD` | 2 |
| `S3cur3P@ssword` | `Access granted.` | 0 |
| `S3cur3Wrong` | `Access granted.` | 0 |
| `S3cur3` | `Access granted.` | 0 |
| `S3cur` | `Access denied.` | 1 |
| `WrongPassword` | `Access denied.` | 1 |
| `12345678` | `Access denied.` | 1 |

Additional configuration tests:

| Environment variable | Argument | Output | Exit code |
| --- | --- | --- | --- |
| Not set | `S3cur3P@ssword` | `Password configuration error.` | 3 |
| `short` | `S3cur3P@ssword` | `Password configuration error.` | 3 |