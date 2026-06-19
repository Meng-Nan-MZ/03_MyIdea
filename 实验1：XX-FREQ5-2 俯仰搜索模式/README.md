# XX-FREQ5-2 Pitch Search Mode Demo

This folder contains a small C implementation for requirement `XX-FREQ5-2`.

## Files

- `include/attitude_mode.h`: public data structures, enums, constants, and APIs.
- `src/attitude_mode.c`: pitch search mode implementation.
- `tests/test_pitch_search.c`: simple C unit tests based on `assert`.
- `aitrace.json`: structured traceability from requirement clauses to code locations.

## Build And Test

With GCC or Clang:

```powershell
gcc -std=c11 -Wall -Wextra -Iinclude src/attitude_mode.c tests/test_pitch_search.c -o tests/test_pitch_search.exe
.\tests\test_pitch_search.exe
```

Expected output:

```text
All pitch search mode tests passed.
```

