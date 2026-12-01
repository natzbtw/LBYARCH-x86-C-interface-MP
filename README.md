# LBYARCH Machine Project — C and x86-64 Assembly

**Section S30D**

- Espineli, Jose Gabriel G.
- Pacomio, Leelancze Naethan N.

## Overview

This Windows x64 program calculates acceleration for a matrix of input rows. Each row contains an initial velocity and a final velocity in km/h, followed by elapsed time in seconds. The program returns one integer acceleration in m/s² per row.

`acceleration = ((final_velocity - initial_velocity) * 1000 / 3600) / elapsed_time`

For the input `0,72,5`, the velocity changes by 20 m/s in 5 seconds, giving an acceleration of 4 m/s².

## Implementation

- **C** handles input, allocates the input and output arrays, calls the assembly function once for the entire matrix, and prints the results. [accelIO.c](x86-C-interface-MP/accelIO.c)
- **x86-64 assembly** receives the row count in `RCX`, the input address in `RDX`, and the output address in `R8`. It uses an indexed `LOOP` to calculate acceleration with scalar single-precision SSE instructions in `XMM0`. `CVTSS2SI` rounds to the nearest integer, with ties going to even under the default rounding mode. [accelFunc.asm](x86-C-interface-MP/accelFunc.asm)
- **Test program** calls the same assembly function to check known answers and measure execution time. [accelTests.c](x86-C-interface-MP/accelTests.c)

## Build and run

Use Windows x64 and NASM. For Visual Studio Community 2026, install the **Desktop development with C++** workload with the x64 MSVC tools and a Windows SDK. For command-line builds, the MSVC Build Tools with a Windows SDK also work. The project looks for NASM at `C:\NASM\nasm.exe` or on `PATH`.

### Visual Studio 2026

Open [x86-C-interface-MP.slnx](x86-C-interface-MP.slnx), select **Release | x64**, and choose **Build → Rebuild Solution**. In **View → Terminal**, select PowerShell and run the calculator from the repository root.

```powershell
.\x64\Release\x86-C-interface-MP.exe
```

### Build from the command line

From the repository root in an **x64 Developer Command Prompt**, build the project directly.

```bat
msbuild x86-C-interface-MP\x86-C-interface-MP.vcxproj /p:Configuration=Release /p:Platform=x64
```

The project defaults to MSVC toolset `v145`. For Visual Studio 2022 Build Tools, add `/p:PlatformToolset=v143` to the build command.

The direct project build places the calculator under the project subfolder. Run it from the same prompt.

```bat
x86-C-interface-MP\x64\Release\x86-C-interface-MP.exe
```

In interactive mode, enter the row count, then enter each row as three comma-separated values. Use a positive elapsed time.

```text
Matrix row count: 3
Row 1: 0,72,5
Row 2: 36,72,2
Row 3: 72,0,4

Output:
4
5
-5
```

### Build and run the tests

From the repository root in an **x64 Developer Command Prompt** with NASM on `PATH`, build the separate test executable.

```bat
if not exist x86-C-interface-MP\x64\Release mkdir x86-C-interface-MP\x64\Release
pushd x86-C-interface-MP\x64\Release
nasm -f win64 ..\..\accelFunc.asm -o accelFunc-tests.obj
cl /nologo /O2 ..\..\accelTests.c accelFunc-tests.obj /Fe:accelTests.exe
accelTests.exe --check
accelTests.exe --benchmark
popd
```

After building, you can also run both tests from Visual Studio's PowerShell terminal at the repository root.

```powershell
.\x86-C-interface-MP\x64\Release\accelTests.exe --check
.\x86-C-interface-MP\x64\Release\accelTests.exe --benchmark
```

## Correctness check

The `--check` mode compares assembly output against eight hand-calculated cases covering positive, negative, zero, and half-integer results. It also places a guard value after the last output and checks that assembly preserves it.

```text
Correctness check (acceleration in m/s^2)
Row Initial km/h   Final km/h   Seconds Expected      ASM  Result
  1          0.0         72.0       5.0        4        4  PASS
  2         36.0         72.0       2.0        5        5  PASS
  3         72.0          0.0       4.0       -5       -5  PASS
  4         36.0         36.0       5.0        0        0  PASS
  5          0.0          9.0       1.0        2        2  PASS
  6          0.0         27.0       5.0        2        2  PASS
  7          9.0          0.0       1.0       -2       -2  PASS
  8         18.0          0.0      10.0        0        0  PASS

8/8 cases matched | Output buffer boundary: FAIL
```

The current x64 Release check exits with code 1. The eight values match, but the assembly writes eight bytes per four-byte C result slot and overwrites the guard after the last result. A passing screenshot for this revision is pending.

## Performance

The `--benchmark` mode generates input with seed `304` and runs 30 trials for each row count. Each trial places `QueryPerformanceCounter` immediately before and after a single call to `accelFunc`. Input generation, result checking against the C reference, and printing take place outside the timed interval.

The table records a previous run on the now-reverted commit `6039329`, with the test executable built for x64 using Visual Studio Community 2026, MSVC with `/O2`, and NASM 2.16.03. The machine used an AMD Ryzen 5 7535HS with 16 GiB RAM and Windows 11 (build 26200).

| Input rows (Y) | Runs | Mean time (µs per call) | Mismatches |
| ---: | ---: | ---: | ---: |
| 10 | 30 | 0.040 | 0 |
| 100 | 30 | 0.160 | 0 |
| 1,000 | 30 | 1.377 | 0 |
| 10,000 | 30 | 13.947 | 0 |

In that previous run, all 333,300 outputs matched the C reference across 120 calls. From 1,000 to 10,000 rows, the mean time increased by about 10.1× for 10× as many rows. This is consistent with the assembly loop doing a fixed amount of work per row. At the smallest size, the fixed cost of timing and calling the function can account for a larger share of the measurement.

Benchmark results for the current revision are pending a passing buffer boundary check.

## Video demonstration

The 5–10 minute video will cover the C and assembly source, the build, and the correctness and benchmark runs. The video link is pending.
