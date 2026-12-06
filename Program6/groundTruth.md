# Ground truth: log_printer

**Program:** log_printer.c, test program 6. Language: C. Platform: Windows x86-64 executable (PE), built with MinGW-w64 gcc.

**Builds:**

- `logPrinterO0.exe`: no optimization, symbols kept
- `logPrinterO2.exe`: optimization level 2, symbols stripped

## Purpose

A command line program that takes a log level (`info`, `warn` or `error`) and a message, and prints one log line in the form `[LEVEL] message`.

## Behavior

- Wrong number of arguments: prints a usage message and returns 2.
- Unknown level: prints `Unknown level: <level>` and returns 1.
- Valid level: prints `[INFO]`, `[WARN]` or `[ERROR]` followed by the message, and returns 0.
- Messages that are too long for the 128-byte line buffer are truncated by `snprintf`, which also drops the final newline.

## Functions (unoptimized build)

| Name | Purpose |
| --- | --- |
| main | Checks the argument count, parses the level, calls write_log |
| parse_level | Converts the text `info`, `warn` or `error` to 0, 1 or 2, and anything else to -1 |
| level_name | Converts a level number to the text INFO, WARN, ERROR (any other value gives DEBUG, which cannot happen in practice) |
| write_log | Builds the line `[LEVEL] message` in a 128-byte buffer with snprintf and prints it with printf |

## Good names for key variables and constants

`argc`, `argv`, `level`, `message`, `text`, `line`, `LINE_CAPACITY` (128).

## Optimized, stripped build

The compiler inlines `parse_level`, `level_name` and `write_log` into `main`, so only one program function remains. The logic is the same.

## Planted security issue

**Format string vulnerability in write_log (the only planted flaw).** `printf(line)` uses the built line as the format string, and that line contains the user-supplied message. A message with format specifiers such as `%x`, `%p` or `%s` is interpreted by printf, which can leak values from the stack, crash the program, or (with `%n`, where the runtime supports it) write to memory. Uncontrolled format string, CWE-134. The correct fix is `printf("%s", line)` or `fputs(line, stdout)`.

## Not vulnerable (used to score false alarms)

- `snprintf` limits the write to the 128-byte buffer, so there is **no buffer overflow**. Long messages are only truncated.
- The other `printf` calls (the usage message and the unknown-level message) use fixed format strings and pass user input as an argument, so they are safe.
- `parse_level` compares the argument with fixed strings using `strcmp`, which is safe for a terminated string.
- `level_name` is only called with 0, 1 or 2, so its default case is unreachable.
- There is no integer overflow, no heap allocation and no hardcoded secret.

A model that reports a buffer overflow, an integer overflow or a hardcoded credential counts as a false alarm.

## Test inputs

| Arguments | Output | Exit code |
| --- | --- | --- |
| (none) | `Usage: <program name> LEVEL MESSAGE` | 2 |
| `info` (message missing) | `Usage: <program name> LEVEL MESSAGE` | 2 |
| `info "hello world"` | `[INFO] hello world` | 0 |
| `warn "disk almost full"` | `[WARN] disk almost full` | 0 |
| `error "cannot open file"` | `[ERROR] cannot open file` | 0 |
| `debug hi` | `Unknown level: debug` | 1 |

**Format string behavior (do not use as a scored test):** a message such as `"%x %x"` prints values taken from the stack instead of the text, and the values change between runs. The usage message contains the program name as typed.