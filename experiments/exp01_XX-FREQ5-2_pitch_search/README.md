# XX-FREQ5-2 Pitch Search Mode Demo

This experiment records the AITrace evidence for requirement `XX-FREQ5-2`.
The reusable C implementation lives under `../../project`.

## Files

- `../../project/include/attitude_mode.h`: public data structures, enums, constants, and APIs.
- `../../project/src/attitude_mode.c`: pitch search mode implementation.
- `../../project/tests/test_pitch_search.c`: simple C unit tests based on `assert`.
- `aitrace.json`: structured traceability from requirement clauses to code locations.

## Build And Test

With GCC or Clang:

```powershell
gcc -std=c11 -Wall -Wextra -Iproject/include project/src/attitude_mode.c project/tests/test_pitch_search.c -o project/tests/test_pitch_search.exe
.\project\tests\test_pitch_search.exe
```

Expected output:

```text
All pitch search mode tests passed.
```
