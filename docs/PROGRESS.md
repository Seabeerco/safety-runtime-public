Safety Runtime Prototype – Development Progress
This document records implemented functionality, technical milestones, and verified results. Planned capabilities are described separately in [ROADMAP.md](ROADMAP.md).
Phase 1 – Build Infrastructure and Development Tools
Status: Completed on 2026-11-29
2026-11-22 – Application Structure and GNU Make
Implemented
- Created an initial C++ application that outputs ten heartbeats at one-second intervals.
- Separated application control (src/app.cpp) from heartbeat output (src/heartbit.cpp and src/heartbit.h).
- Created a Makefile with separate compilation and linking steps, explicit source/header dependencies, and a clean target.
Verified
- Successfully built and executed the application.
- Confirmed incremental build behavior for unchanged files and modified source/header files.
- Confirmed that both object files are linked into the executable.
2026-11-29 – CMake and GDB
Implemented
- Added CMakeLists.txt defining the SafetyRuntime C++17 project and the app executable.
- Configured an out-of-source build in build/ using CMake 3.22.1 and the Unix Makefiles generator.
- Configured a Debug build for source-level debugging with GDB.
Verified
- Built the application using cmake --build and confirmed all ten heartbeat outputs.
- Confirmed that an unchanged project does not recompile unnecessarily.
- Confirmed that updating src/heartbit.h triggers recompilation of both source files.
- Inspected execution using GDB breakpoints (including conditional breakpoints), stepping, stack frames, variable inspection, and watchpoints.
Phase 1 Result
The project has a modular two-source-file application, Make and CMake build configurations, and a working source-level debugging setup on Linux.

Verification scope: The checks above were performed manually. Automated tests and fault-injection tests have not yet been implemented.
Next Milestone – Phase 2: Linux Process Supervision
Develop an initial supervisor that starts a separate application process, observes its lifecycle, and detects its termination. Build and debugging workflows from Phase 1 will be reused.

**Completed: Linux process fundamentals**

- Started and inspected Linux processes.
- Examined PID, PPID and process states (`R`, `S`) using `/proc`.
- Verified the parent-child relationship between Bash and the application.
- Understood zombie processes and the need to reap terminated children.
- Examined process exit status using Bash `wait` and `$?`.
- Terminated a process using `SIGTERM` and verified exit status `143`.

**Next:** Implement a basic supervisor using `fork()`, `exec()` and `waitpid()`.

Phase 2 – Linux Process Management
Status: In progress
2026-12-09 – Process Inspection and Initial Supervisor
Implemented
- Added src/supervisor.cpp and a separate CMake executable target, supervisor.
- Used fork() to create a child process and execl() to replace its program image with ./build/app.
- Used blocking waitpid() to reap the child and retrieve its termination status.
- Added status handling for normal termination (WIFEXITED, WEXITSTATUS) and signal termination (WIFSIGNALED, WTERMSIG).
- Included basic error checks for fork(), waitpid(), and failed execl().
Verified
- Inspected PID, PPID and process states via /proc, including R and S while running the heartbeat application.
- Confirmed the Bash parent-child relationship and examined exit status, signals and zombie-process semantics.
- Successfully built both app and supervisor using CMake.
- Confirmed that the child PID from fork() matches the PID returned by waitpid().
- Confirmed normal exit codes 0 and 7, and signal termination with SIGTERM (signal 15).
- Ran the supervisor end-to-end: ten heartbeat outputs from app, followed by exit code 0.
Next

Extend supervision with more robust wait/error handling and controlled process termination. Multiple-process management and application-level heartbeat monitoring are not yet implemented.