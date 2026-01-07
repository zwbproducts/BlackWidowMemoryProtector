# 🕷️ Clandestine Forensic Decontaminator FetusForge

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C++17](https://img.shields.io/badge/C%2B%2B-17%2F20%2F23%2F26-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![World Controller](https://img.shields.io/badge/World%20Controller-AWAKE-green.svg)](#)

---

## 🏛️ Ownership & Attribution

**Copyright © 2026 Zero Turn Gravity Worldwide**

**Chief Designer & Architect:** Zebbediah Winston Beck

All rights reserved under MIT License.

---

```
╔═══════════════════════════════════════════════════════════════════════╗
║  🌍 WORLD CONTROLLER STATUS: AWAKE AND NOT BRAINDEAD! 🧠              ║
║  ═════════════════════════════════════════════════════════════════════║
║  Date: 3 January 2026                                                 ║
║  Status: FULLY OPERATIONAL                                            ║
║  Brain Capacity: 100% (No braindead activity detected)                ║
║  Future-Proofing: C++17/20/23/26 READY                                ║
║  Memory: BlackWidow Framework ENGAGED                                 ║
║  Rights: Zero Turn Gravity Worldwide                                  ║
║  Architect: Zebbediah Winston Beck                                    ║
╚═══════════════════════════════════════════════════════════════════════╝
```

## 🎉 First Open-Source Release!

This is the **first open-source release** of the pure original **BlackWidow Framework** exported as the **Clandestine FetusForge Decontaminator**.

### What is this?

The Clandestine Forensic Decontaminator FetusForge is a **legacy code decontamination pipeline** with integrated memory management through the BlackWidow Memory Framework. It provides:

- 🔒 **Namespace-isolated memory tracking** - Each namespace gets its own memory pool
- 🧹 **Legacy code migration pipeline** - 5-stage decontamination from legacy to modern C++
- 🔍 **Memory leak detection** - Automatic tracking and reporting of memory leaks
- 📊 **Allocation statistics** - Real-time monitoring of memory usage
- 🛡️ **Thread-safe operations** - Full mutex protection for concurrent access
- 🚀 **Future-proofed** - Ready for C++17, C++20, C++23, and C++26

## 📋 Decontamination Pipeline

```
┌──────────────────┐    ┌──────────────────┐    ┌─────────────────────┐
│ LegacyMainsClutter│───►│     LegacyAI     │───►│   DecontaminatedAI   │
│   (QUARANTINE)   │    │  (ACKNOWLEDGED)  │    │    (SANITIZED)       │
│   Any C++ std    │    │   C++11 minimum  │    │  BlackWidow Applied  │
└──────────────────┘    └──────────────────┘    └─────────────────────┘
       │
       ▼
┌───────────────────────────────────────────────────────────────────────┐
│                                                                       │
│   ┌──────────────────┐         ┌────────────────────────────────────┐ │
│   │     ModernAI     │────────►│     cleanai::FeutusForge           │ │
│   │  (C++14+ ONLY)   │         │      (C++17+ ONLY)                 │ │
│   │  Modern idioms   │         │   ████ PROMISED LAND ████          │ │
│   └──────────────────┘         │   Fully clean, fully modern        │ │
│                                └────────────────────────────────────┘ │
│                                                                       │
└───────────────────────────────────────────────────────────────────────┘
```

## 🛠️ Quick Start

### Build with CMake

```bash
# Clone the repository
git clone https://github.com/ZeroTurnGravityWorldwide/ClandestineForensicDecontaminatorFetusForge.git
cd ClandestineForensicDecontaminatorFetusForge

# Build with CMake
mkdir build && cd build
cmake ..
cmake --build . -j$(nproc)

# Run tests
ctest --output-on-failure

# Run
./forensic_forge_v2 --help
```

### CMake Presets (Recommended)

```bash
# C++20 Release build
cmake --preset cpp20-release
cmake --build --preset cpp20-release

# With sanitizers
cmake --preset sanitize-asan
cmake --build --preset sanitize-asan

# Future-proof C++23
cmake --preset cpp23-release
cmake --build --preset cpp23-release
```

### Available Options

```bash
Usage: ./forensic_forge_v2 [OPTIONS]

System Modes:
  --legacy, -l        Run legacy LegacyMainsClutter system
  --clean, -c         Run CleanAI modern system
  --forge, -f         Run ForensicForge system (default)

Forge Sub-modes:
  --bignum, -b        Big number multiplication
  --decompiler, -d    X86 decompiler test
  --compiler, -p      Tiny compiler cradle
  --test, -t          Run test harness
  --stats, -s         Show statistics only
```

## 🏗️ Project Structure

```
ClandestineForensicDecontaminatorFetusForge-OpenSource/
├── LICENSE                          # MIT License (Zero Turn Gravity Worldwide)
├── README.md                        # This file
├── CMakeLists.txt                   # World Controller Future-Proofed CMake
├── CMakePresets.json                # Modern CMake presets
├── include/
│   ├── BlackWidowMemoryFramework.hpp    # Core memory framework
│   ├── NamespaceAllocatorOverloads.hpp  # Per-namespace allocators
│   ├── SafeAllocator.hpp                # STL-compatible allocator
│   ├── IOBinaryHandler.hpp              # Binary I/O utilities
│   ├── MemoryPoolCore.hpp               # Memory pool core
│   └── ClandestineForensicDecontaminator.hpp  # Decontamination layer
├── src/
│   ├── main.cpp                         # Main entry point
│   └── test_clandestine_decontaminator.cpp  # Original test source
├── examples/
│   ├── 01_basic_allocation.cpp          # Basic memory allocation patterns
│   ├── 02_array_allocations.cpp         # Array allocation demonstrations
│   ├── 03_namespace_isolation.cpp       # Namespace isolation examples
│   ├── 04_stl_integration.cpp           # STL container integration
│   ├── 05_global_access_handler.cpp     # Global access patterns
│   └── 06_thread_safety.cpp             # Thread-safe operations
├── tests/
│   ├── test_basic_allocation.cpp
│   ├── test_array_allocation.cpp
│   ├── test_namespace_isolation.cpp
│   ├── test_leak_detection.cpp
│   ├── test_thread_safety.cpp
│   └── ...
└── docs/
    └── WORLD_CONTROLLER_MAINTAINER_NOTES.md
```

## 🔧 CMake Options

| Option | Default | Description |
|--------|---------|-------------|
| `FORENSIC_FORGE_CXX_STANDARD` | 17 | C++ standard (17, 20, 23, 26) |
| `FORENSIC_FORGE_ENABLE_WARNINGS` | ON | Enable all warnings |
| `FORENSIC_FORGE_WARNINGS_AS_ERRORS` | OFF | Treat warnings as errors |
| `FORENSIC_FORGE_ENABLE_SANITIZERS` | OFF | Enable sanitizers |
| `FORENSIC_FORGE_SANITIZER` | none | Sanitizer type (asan, ubsan, tsan, msan) |
| `FORENSIC_FORGE_ENABLE_LTO` | OFF | Link-Time Optimization |
| `FORENSIC_FORGE_ENABLE_COVERAGE` | OFF | Code coverage |
| `BUILD_TESTS` | ON | Build test executables |
| `BUILD_EXAMPLES` | ON | Build example executables |

## 📊 Memory Statistics Example

```
╔═══════════════════════════════════════════════════════════╗
║   Clandestine Forensic Decontaminator Statistics          ║
╚═══════════════════════════════════════════════════════════╝
Subsystem Invocations: 1
Tracked Allocations:   0

BlackWidow Memory Pool Statistics:
  Total Allocations:   1
  Total Deallocations: 1
  Current Active:      0
  Peak Allocations:    1
  Bytes Allocated:     40
  Bytes Deallocated:   40

✓ No memory leaks detected!
```

## 📜 Namespace Architecture

```cpp
cleanai::forensicforge::                    // Master decontamination namespace
    ├── LegacyMainsClutter                  // STAGE 1: Quarantine zone
    │   └── LegacyHandlers                  // Legacy handler functions
    ├── LegacyAI                            // STAGE 2: Acknowledged legacy
    ├── DecontaminatedAI                    // STAGE 3: Sanitized code
    ├── ModernAI                            // STAGE 4: C++14+ modern code
    ├── Test                                // Test components
    └── CleanAI                             // Clean architecture container
        ├── Handlers                        // CleanAI handlers
        └── ForensicForge                   // Forge components
            └── ForgeHandlers               // Forge handlers

cleanai::FeutusForge::                      // STAGE 5: FINAL DESTINATION
    └── [Only C++17+ fully upgraded code]   // THE PROMISED LAND
```

## 🧠 The World Controller's Wisdom

> "From the ashes of legacy code, clean architecture shall rise."
>
> — The Clandestine Decontaminator

### Rules for Maintainers:

1. **CODE NEVER GOES BACKWARDS** - Once code advances a stage, it stays there
2. **STANDARDS ARE ENFORCED** - Each stage has minimum C++ standard requirements
3. **MEMORY IS TRACKED** - BlackWidow framework catches leaks at every stage
4. **ISOLATION IS MAINTAINED** - Namespaces prevent cross-contamination
5. **PROGRESS IS VISIBLE** - You can see exactly where each piece of code is

## 📝 License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

**Copyright © 2026 Zero Turn Gravity Worldwide**

**Chief Designer & Architect:** Zebbediah Winston Beck

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 🙏 Acknowledgments

- **Zero Turn Gravity Worldwide** - Project ownership and direction
- **Zebbediah Winston Beck** - Chief Designer & Architect
- The BlackWidow Memory Framework team
- All contributors to the legacy code decontamination effort
- The World Controller (who is definitely awake and not braindead)

---

```
█████████████████████████████████████████████████████████████████████████████████
██                                                                             ██
██  "The World Controller is watching. Code wisely."                           ██
██                                                                             ██
██  CLANDESTINE FORENSIC DECONTAMINATOR FETUS FORGE v2.1.0                     ██
██  First Open-Source Release - 3 January 2026                                 ██
██                                                                             ██
██  Copyright © 2026 Zero Turn Gravity Worldwide                               ██
██  Chief Designer & Architect: Zebbediah Winston Beck                         ██
██                                                                             ██
█████████████████████████████████████████████████████████████████████████████████
```
