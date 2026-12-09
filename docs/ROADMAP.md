# Safety Runtime Prototype – Roadmap

**Status:** Phase 1 completed (29 November 2026) · Phase 2 in progress

## 1. Project scope

Develop a modular Linux-based C++ runtime prototype for supervising application processes, monitoring their health, and responding to detected failures according to defined policies.

The focus is on Linux process management, interprocess communication (IPC), health monitoring, fault handling, resource isolation, and testability.

> **Scope limitation:** This is an engineering prototype, not an IEC 61508-certified safety platform. No safety integrity level, real-time guarantees, or diagnostic coverage is claimed without supporting evidence.

## 2. Technical platform

- **Development environment:** Ubuntu 22.04, GCC/G++, C++17, Git, VS Code
- **Build and debugging:** CMake, GNU Make, GDB
- **Initial execution target:** Linux PC or virtual machine
- **Optional future target:** AMD/Xilinx Kria KV260, including FPGA-connected application monitoring

## 3. Development phases

| Phase | Focus | Intended outcome | Status |
|:-----:|---|---|---|
| 1 | Build infrastructure and development tools | Reproducible build and basic debugging | **Completed (29 Nov 2026)** |
| 2 | Linux process management | Supervisor starts, observes, and terminates an application process | **In progress** |
| 3 | Interprocess communication | Structured communication between supervisor and application | Planned |
| 4 | Heartbeat monitoring | Supervisor detects missing heartbeats within a defined interval | Planned |
| 5 | Fault detection and response | Defined responses to crashes, timeouts, and communication failures | Planned |
| 6 | Resource management and isolation | Observe and constrain process resource usage | Planned |
| 7 | Safety-oriented architecture | Document assumptions, failure models, system boundaries, and design decisions | Planned |
| 8 | Automated tests and fault injection | Reproducibly exercise faults and verify observed responses | Planned |

The phases guide incremental development rather than prescribe a fixed schedule. Robust error handling, clear interfaces, and testability apply throughout the project.

## 4. Target demonstration scenarios

### A. Industrial application supervision

A supervisor starts a simulated control application. Following an intentionally triggered process crash, it detects the termination, records the event, and applies a configured response, such as a limited restart policy.

### B. Multi-process health monitoring

Multiple independent application processes report heartbeats over IPC. The supervisor detects missing heartbeats or lost communication, identifies the affected process, and records the resulting action.

### C. Optional Kria KV260 integration

A Linux application interacts with an FPGA module. The runtime supervises that application and, where appropriate, observes hardware-related status. Injected faults demonstrate detection and response behavior.

This is an optional extension, not a requirement for completing the core roadmap.

## 5. Engineering principles

- Develop functionality incrementally with well-defined component responsibilities.
- Favor explicit error handling, resource ownership, maintainable interfaces, and testable behavior.
- Record significant architectural decisions and assumptions.
- Treat functional safety, cybersecurity, and real-time properties as distinct engineering concerns.
- Do not use proprietary implementations or confidential employer information.
- Do not claim safety compliance or guarantees without verification evidence.

## 6. Public documentation

- **`README.md`** – project overview and current capabilities
- **`docs/ROADMAP.md`** – technical direction and development phases
- **`docs/PROGRESS.md`** – implemented milestones, verification results, and next tasks
