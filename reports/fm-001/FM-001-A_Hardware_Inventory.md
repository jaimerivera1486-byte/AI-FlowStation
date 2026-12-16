# FM-001-A: Verified Hardware Inventory

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-A — Verified Hardware Inventory  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  
**Target Device**: Motorola Moto G Stylus 5G (2024) — Android + Termux + Debian PRoot  

---

## 1. EXECUTIVE SUMMARY

The target device is a Motorola Moto G Stylus 5G (2024) running Android with Termux + Debian PRoot (Linux 6.17.0-PRoot-Distro, aarch64). The device has 8GB total RAM with ~2.8GB available at idle, 8 ARM64 CPU cores (big.LITTLE: 4x Cortex-A55 efficiency + 4x Cortex-A78 performance), 110GB storage with 52GB available, and 5.7GB swap. No Android SDK, Rust, Go, Neovim, Helix, Zellij, or SQLite3 are installed.

---

## 2. CPU INVENTORY

### 2.1 Core Topology

| Cluster | Cores | Model | Arch | Variant | Max MHz | Min MHz | Role |
|---------|-------|-------|------|---------|---------|---------|------|
| Efficiency | 0-3 | Cortex-A55 | ARMv8.2 | r2p0 | 1804.8 | 691.2 | Background, idle, low-priority |
| Performance | 4-7 | Cortex-A78 | ARMv8.2 | r1p2 | 2208.0 | 691.2 | Foreground, compute-intensive, UI |

**Total**: 8 cores, 1 socket, 1 thread per core, little-endian

### 2.2 CPU Features

| Feature | Present | Notes |
|---------|---------|-------|
| FP (floating point) | Yes | Standard |
| ASIMD (Advanced SIMD) | Yes | NEON vector ops |
| AES | Yes | Hardware AES |
| PMULL | Yes | Polynomial multiply |
| SHA1/SHA2 | Yes | Hardware SHA |
| CRC32 | Yes | Hardware CRC |
| Atomics | Yes | Hardware atomics |
| CPUID | Yes | Runtime detection |
| ASIMDHP | Yes | Half-precision |
| ASIMDRDM | Yes | Rounding double multiply |
| LRCPC | Yes | Release-consistent |
| DCCPOP | Yes | Data cache clean/pop |
| ASIMDDP | Yes | Double-precision |

**No SVE, no SVE2, no BF16, no I8MM** — no machine learning acceleration instructions.

### 2.3 CPU Scaling

| Metric | Value |
|--------|-------|
| Current scaling (efficiency) | 78% |
| Current scaling (performance) | 100% |
| Online CPUs | 0-7 |
| Vulnerabilities | All mitigated or not affected (Spectre v1, v2, Store Bypass, etc.) |

---

## 3. MEMORY INVENTORY

### 3.1 RAM

| Metric | Value | Percentage |
|--------|-------|------------|
| MemTotal | 7,640,824 kB | ~7.29 GB |
| MemFree | 327,208 kB | ~4.3% |
| MemAvailable | 2,819,228 kB | ~36.9% |
| Buffers | 5,212 kB | — |
| Cached | 2,699,004 kB | — |
| Active | 1,658,748 kB | — |
| Inactive | 2,946,092 kB | — |
| Unevictable | 190,016 kB | — |
| Mlocked | 189,880 kB | — |
| SwapTotal | 5,730,612 kB | ~5.46 GB |
| SwapFree | 3,339,660 kB | ~58% free |
| CommitLimit | 9,551,024 kB | ~9.1 GB |
| Committed_AS | 180,207,368 kB | ~172 GB (overcommitted) |
| VmallocTotal | 263,061,440 kB | ~251 GB |
| Shmem | 14,996 kB | — |
| PageTables | 192,292 kB | — |
| KernelStack | 98,096 kB | — |
| CmaTotal | 282,624 kB | — |
| CmaFree | 0 kB | — |

**Available at idle**: ~2.8 GB (36.9% of total). This is the critical constraint — only ~2.8GB is actually available for new applications after the Android/Termux/Debian base system.

### 3.2 Memory Zones

| Zone | Status |
|------|--------|
| DMA | Not reported separately |
| DMA32 | Not reported separately |
| Normal | Main memory zone |
| CMA (Contiguous Memory Allocator) | 282MB total, 0 free — exhausted |

---

## 4. STORAGE INVENTORY

### 4.1 Filesystems

| Mount | Size | Used | Avail | Use% | Type |
|-------|------|------|-------|------|------|
| / (dm-53) | 110G | 58G | 52G | 54% | ext4 (overlay) |
| /dev | 3.7G | 4.5M | 3.7G | 1% | devtmpfs |
| /vendor | 941M | 941M | 0 | 100% | (read-only) |
| /system_ext | 725M | 725M | 0 | 100% | (read-only) |
| /odm | 695M | 695M | 0 | 100% | (read-only) |
| /product | 4.6G | 4.6G | 0 | 100% | (read-only) |
| /apex | 3.7G | 40K | 3.7G | 1% | (mostly empty) |
| /storage/emulated/0 (/sdcard) | 110G | 58G | 52G | 54% | shared with root |

**Available for Flow-Mission**: ~52GB on the main filesystem, shared with /sdcard.

### 4.2 Swap

| Metric | Value |
|--------|-------|
| SwapTotal | 5,730,612 kB (~5.46 GB) |
| SwapFree | 3,339,660 kB (~3.19 GB) |
| SwapCached | 8,588 kB |

Swap is available but on the same physical storage as the root filesystem — I/O contention expected under memory pressure.

---

## 5. TOOLCHAIN INVENTORY

### 4.1 Installed Development Tools

| Tool | Path | Version | Notes |
|------|------|---------|-------|
| gcc | /usr/bin/gcc | — | C compiler |
| g++ | /usr/bin/g++ | — | C++ compiler |
| cmake | /usr/bin/cmake | — | Build system |
| make | /usr/bin/make | — | Build tool |
| python3 | /usr/bin/python3 | — | Python interpreter |
| node | /opt/node-current/bin/node | — | Node.js runtime |
| tmux | /usr/bin/tmux | — | Terminal multiplexer |
| gcc (C++) | /usr/bin/g++ | — | C++ compiler |

### 4.2 NOT Installed (needed for Architecture B/C)

| Tool | Status | Impact |
|------|--------|--------|
| rustc | NOT INSTALLED | No Rust toolchain |
| go | NOT INSTALLED | No Go toolchain |
| cargo | NOT INSTALLED | No Rust package manager |
| nvim | NOT INSTALLED | No Neovim |
| helix | NOT INSTALLED | No Helix editor |
| micro | NOT INSTALLED | No Micro editor |
| kakoune | NOT INSTALLED | No Kakoune editor |
| zellij | NOT INSTALLED | No Zellij multiplexer |
| zsh | NOT INSTALLED | No Zsh shell |
| fish | NOT INSTALLED | No Fish shell |
| sqlite3 | NOT INSTALLED | No SQLite CLI |
| adb | NOT INSTALLED | No Android Debug Bridge |
| aapt | NOT INSTALLED | No Android Asset Packaging Tool |
| ninja | NOT INSTALLED | No Ninja build system |
| valgrind | NOT INSTALLED | No memory profiler |
| perf | NOT INSTALLED | No CPU profiler |
| gdb | NOT INSTALLED | No debugger |

### 4.3 Available Runtimes

| Runtime | Path | Notes |
|---------|------|-------|
| Node.js | /opt/node-current/bin/node | Available for JS/TS tooling |
| Python3 | /usr/bin/python3 | Available for scripting |
| Bash | /usr/bin/bash | Default shell |
| BusyBox | Unknown | May be available via Android |

---

## 6. ANDROID ENVIRONMENT

| Property | Value |
|----------|-------|
| Kernel | Linux 6.17.0-PRoot-Distro #1 SMP PREEMPT_DYNAMIC |
| Architecture | aarch64 (ARM64) |
| Byte Order | Little Endian |
| Environment | Termux → Debian PRoot → OpenCode |
| Android SDK | NOT installed (no adb, no aapt) |
| Termux:API | Unknown (not checked) |
| Termux:GUI | Unknown (not checked) |
| Root access | Unknown (not checked) |
| SELinux | Unknown (not checked) |
| Battery/Optimization | Unknown (not checked) |

---

## 7. MEMORY BUDGET (PRELIMINARY — 8GB TOTAL)

| Category | Allocation | Rationale |
|----------|-----------|-----------|
| Android system + Termux + Debian base | ~4.8GB | Running at idle (MemTotal - MemAvailable = 4.82GB) |
| **Available for Flow-Mission** | **~2.8GB** | MemAvailable at idle |
| Swap (emergency only) | ~3.2GB free | On same storage — I/O contention |
| **Recommended app budget** | **1.5-2.0GB** | Leave headroom for Android OOM killer |

**Critical constraint**: Only ~2.8GB is actually available. Any architecture must fit within ~1.5-2.0GB to avoid triggering the Android low-memory killer.

---

## 8. SOURCE EVIDENCE INDEX

| Ref | Command | Output File |
|-----|---------|-------------|
| R-01 | `cat /proc/cpuinfo` | CPU topology, features, scaling |
| R-02 | `cat /proc/meminfo` | Memory totals, availability, swap |
| R-03 | `uname -a` | Kernel version, architecture |
| R-04 | `df -h` | Filesystem sizes, usage |
| R-05 | `which gcc g++ cmake make python3 node tmux` | Available toolchain |
| R-06 | `lscpu` | CPU topology, scaling, vulnerabilities |
| R-07 | `getprop` | Android properties (limited output) |
| R-08 | `nproc` | CPU count (8) |
| R-09 | `cat /sys/class/thermal/thermal_zone*/temp` | Thermal (not accessible) |

---

## 9. KEY CONSTRAINTS FOR ARCHITECTURE SELECTION

| Constraint | Value | Implication |
|------------|-------|-------------|
| Available RAM | ~2.8GB at idle | Must target 1.5-2.0GB max app footprint |
| CPU | 4x A55 + 4x A78 @ 2.2GHz | Big.LITTLE — thread affinity matters |
| Storage | 52GB available | Plenty for code, logs, caches |
| No Rust/Go toolchain | rustc/go NOT installed | Architecture A (pure Termux) limited to C++/Python/Node |
| No Neovim/Helix/Zellij | Not installed | Must install or use tmux + vim/nano |
| No Android SDK | No adb/aapt | Cannot build Android APKs directly |
| PRoot environment | Debian PRoot | Some syscalls may be restricted |
| Swap on same storage | 5.7GB swap | I/O contention under memory pressure |

---

**End of Report FM-001-A — Verified Hardware Inventory**

**8 ARM64 cores (4x A55 + 4x A78), ~7.3GB total RAM, ~2.8GB available, 52GB storage, C++/Python/Node available, no Rust/Go/Neovim/Helix/Zellij, Debian PRoot on Android.**

**Next: FM-001-B — Technology Research and Comparison Matrix**