# Safety Runtime Prototype

A Linux-based C++ runtime prototype for application supervision, health monitoring, and controlled fault handling in industrial embedded systems.

## Project Objectives

Design and implement a modular runtime platform providing:

- Linux process lifecycle management
- Interprocess communication (IPC)
- Application heartbeat monitoring
- Fault detection and defined recovery strategies
- Resource monitoring and isolation
- Automated testing and fault injection

## Technology Stack

- Linux (Ubuntu 22.04)
- C++17/20
- CMake / GNU Make
- GDB
- Git

## Development Status

**Phase 1 – Build Infrastructure: Completed**

- Modular C++ application
- Automated build configuration
- Incremental compilation and linking
- Debug build and debugging infrastructure

**Next: Phase 2 – Process Supervision**

Implementation of a Linux process supervisor.

See [ROADMAP.md](docs/ROADMAP.md) for the development plan.

## Functional Safety

The architecture considers principles of fault detection, controlled failure handling, and system-level supervision.

This project is an engineering prototype and does not claim certification or compliance with IEC 61508.