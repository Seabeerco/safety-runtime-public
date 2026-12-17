# Safety Runtime Prototype – Development Progress

This document records implemented functionality, technical milestones, and verified results. Planned capabilities are described separately in [ROADMAP.md](ROADMAP.md).

## Phase 1 – Build Infrastructure and Development Tools

**Status:** Completed on 2026-11-29

### 2026-11-22 – Application Structure and GNU Make

**Implemented**

- Created an initial C++ application that outputs ten heartbeats at one-second intervals.
- Separated application control (`src/app.cpp`) from heartbeat output (`src/heartbit.cpp` and `src/heartbit.h`).
- Created a Makefile with separate compilation and linking steps, explicit source/header dependencies, and a `clean` target.

**Verified**

- Successfully built and executed the application.
- Confirmed incremental build behavior for unchanged files and modified source/header files.
- Confirmed that both object files are linked into the executable.

### 2026-11-29 – CMake and GDB

**Implemented**

- Added `CMakeLists.txt` defining the `SafetyRuntime` C++17 project and the `app` executable.
- Configured an out-of-source build in `build/` using CMake 3.22.1 and the `Unix Makefiles` generator.
- Configured a `Debug` build for source-level debugging with GDB.

**Verified**

- Built the application using `cmake --build` and confirmed all ten heartbeat outputs.
- Confirmed that an unchanged project does not recompile unnecessarily.
- Confirmed that updating `src/heartbit.h` triggers recompilation of both source files.
- Inspected execution using GDB breakpoints (including conditional breakpoints), stepping, stack frames, variable inspection, and watchpoints.

### Phase 1 Result

The project has a modular two-source-file application, Make and CMake build configurations, and a working source-level debugging setup on Linux.

**Verification scope:** The checks above were performed manually. Automated tests and fault-injection tests have not yet been implemented.

## Phase 2 – Linux Process Management

**Status:** In progress

### 2026-12-09 – Process Inspection and Initial Supervisor

**Implemented**

- Added `src/supervisor.cpp` and a separate CMake executable target, `supervisor`.
- Used `fork()` to create a child process and `execl()` to replace its program image with `./build/app`.
- Used blocking `waitpid()` to reap the child and retrieve its termination status.
- Added status handling for normal termination (`WIFEXITED`, `WEXITSTATUS`) and signal termination (`WIFSIGNALED`, `WTERMSIG`).
- Included basic error checks for `fork()`, `waitpid()`, and failed `execl()`.

**Verified**

- Inspected PID, PPID and process states via `/proc`, including `R` and `S` while running the heartbeat application.
- Confirmed the Bash parent-child relationship and examined exit status, signals and zombie-process semantics.
- Successfully built both `app` and `supervisor` using CMake.
- Confirmed that the child PID from `fork()` matches the PID returned by `waitpid()`.
- Confirmed normal exit codes `0` and `7`, and signal termination with `SIGTERM` (signal 15).
- Ran the supervisor end-to-end: ten heartbeat outputs from `app`, followed by exit code `0`.

**Next (as of 2026-12-09)**

Extend supervision with more robust wait/error handling and controlled process termination. Multiple-process management and application-level heartbeat monitoring are not yet implemented.

### 2026-12-13 – Robust Error Handling and EINTR Verification

**Implemented**

- Updated the blocking `waitpid(pid, &status, 0)` loop to retry on `errno == EINTR`; non-recoverable wait errors are reported and make the supervisor exit with code `2`.
- Preserved termination-status handling for normal exits and signal termination, only after successful `waitpid()`.
- Added explicit supervisor error exit codes for failed `fork()` (`1`) and `sigaction()` registration (`3`); retained child `_exit(7)` for failed `execl()`.
- Installed a minimal `SIGUSR1` handler using `sigaction()` with `sa_flags = 0` (no `SA_RESTART`) to enable a controlled interruption test.
- Added temporary diagnostic output when the `waitpid()` retry path is taken.

**Design decisions**

- Keep single-child, blocking supervision for now. Handle interruptible waits by retrying `EINTR`, but do not spin indefinitely on unrelated errors.
- Treat program-start failures, supervisor errors, and signal-caused child termination as distinct conditions; use explicit process exit codes and `waitpid()` status macros.
- Use `SIGUSR1` strictly as a test stimulus; controlled shutdown via `SIGTERM` is deferred to the next session.

**Manual verification**

| Test | Stimulus | Observed result |
|---|---|---|
| Normal regression | Rebuild and run valid `./build/app` via the supervisor; inspect Bash exit status | User confirmed normal completion and success (`0`). |
| Invalid executable | Temporarily change `execl()` path to `./build/invalid_app` | `Exec failed: No such file or directory`; child PID `5189` reaped; `Exit code: 7`. **Passed.** |
| Interrupt blocked wait | Send `kill -USR1 6728` to the supervisor while its child is running | `waitpid interrupted (EINTR), retrying` appeared after `Heartbit 8`; child PID `6729` continued to `Heartbit 9`; final `Exit code: 0`. **Passed.** |

**Verification limits**

- The `fork()` failure, non-`EINTR` `waitpid()` failure, and `sigaction()` registration failure paths are implemented but **not yet fault-injection tested**.
- No test of supervisor-directed `SIGTERM`, child shutdown coordination, automatic restart, multi-child handling, IPC, or heartbeat-based health decisions has been performed.
- All verification remains manual; these tests do not establish functional-safety compliance.

**Next**

Implement controlled shutdown on `SIGTERM` directed at the supervisor: propagate termination to its child, collect the termination status, and exit predictably. Begin with a short review of earlier concepts.

## 2026-12-17 – Phase 2: Supervisor Signal Handling and Controlled Shutdown

**Session 2 – Completed**

### Implemented
- Added a `SIGCHLD` handler using `sigaction()`.
- Implemented signal masking with `sigprocmask()`.
- Blocked `SIGTERM` and `SIGCHLD` during supervisor state evaluation.
- Replaced blocking `waitpid()` with `waitpid(..., WNOHANG)`.
- Integrated `sigsuspend()` for event-driven waiting.
- Preserved the process states `RUNNING`, `S_DOWN_IN_PROGRESS`, and `FINISHED`.
- Added error handling for `sigprocmask()`.

### Verified
- **Normal termination:** Application completed all 10 heartbeats. Supervisor reported exit code `0`.
- **Controlled shutdown:** Supervisor received `SIGTERM`. Application terminated after heartbeat 6. Supervisor reported termination by signal `15`.
- **SIGUSR1 handling:** Confirmed that the supervisor continues execution without initiating shutdown.

### Design Decisions
- Signal handlers perform minimal operations.
- Signal masking and `sigsuspend()` prevent the race condition between state evaluation and blocking.
- Child termination is verified using `waitpid()`.
- Signals are blocked in the parent after `fork()` to avoid passing the modified signal mask to the application.

### Next
**Phase 2 – Session 3:** Failure scenarios, robustness improvements, and additional tests.