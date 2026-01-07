// ============================================================================
// Copyright (c) 2026 Zero Turn Gravity Worldwide
// All Rights Reserved.
//
// Chief Designer & Architect: Zebbediah Winston Beck
//
// This file is part of the Clandestine Forensic Decontaminator FetusForge
// Framework - BlackWidow Memory Management System
//
// Licensed under the MIT License. See LICENSE file in the project root.
// ============================================================================

#ifndef BLACKWIDOW_MEMORY_FRAMEWORK_HPP
#define BLACKWIDOW_MEMORY_FRAMEWORK_HPP

/**
 * @file BlackWidowMemoryFramework.hpp
 * @brief Master include file for the BlackWidow Memory Management Framework
 * 
 * This framework provides a sophisticated multi-layered memory management system
 * with the following key features:
 * 
 * 1. Atomic Memory Pool with GC/JIT tracking
 * 2. Namespace-isolated allocation with operator overloading
 * 3. Protected friend-pattern allocation management
 * 4. Global I/O binary handler for controlled access
 * 5. STL-compatible allocator interface
 * 6. Comprehensive stdout logging of all allocation types
 * 
 * @version 1.0.0
 * @date 2025-12-19
 */

// Core Components (in dependency order)
#include "MemoryPoolCore.hpp"              // Layer 1: Atomic memory pool base
#include "SafeAllocator.hpp"               // Layer 2: Protected allocation manager
#include "IOBinaryHandler.hpp"             // Layer 3: Global I/O access handler
#include "NamespaceAllocatorOverloads.hpp" // Layer 4: Namespace isolation framework

/**
 * @namespace BlackWidow
 * @brief Root namespace for the entire framework
 */
namespace BlackWidow {

    /**
     * @namespace BlackWidow::Core
     * @brief Core atomic memory pool implementation
     */
    namespace Core {
        /**
         * @namespace BlackWidow::Core::Allocator
         * @brief Outermost allocator with atomic operations, GC, and JIT tracking
         * 
         * Provides:
         * - Thread-safe allocation statistics using atomics
         * - Global memory pool shared across all allocators
         * - Support for 11 different allocation types
         * - Real-time stdout logging
         */
    }

    /**
     * @namespace BlackWidow::Safe
     * @brief Protected allocation layer
     */
    namespace Safe {
        /**
         * @namespace BlackWidow::Safe::Allocation
         * @brief Friend-protected allocation manager
         * 
         * Provides:
         * - Private allocation manager (friend-only access)
         * - Type-safe managed allocator template
         * - STL-compatible allocator interface
         * - Per-type allocator instances
         */
    }

    /**
     * @namespace BlackWidow::IO
     * @brief I/O and global access layer
     */
    namespace IO {
        /**
         * @namespace BlackWidow::IO::Binary
         * @brief Global access handler through I/O binary interface
         * 
         * Provides:
         * - Singleton global access handler
         * - Controlled allocation/deallocation functions (extern callable)
         * - Binary serialization for POD types
         * - Array allocation interface
         * - Statistics reporting
         * 
         * This is the ONLY way to access memory allocation from global scope
         * or across namespace boundaries.
         */
    }

    /**
     * @namespace BlackWidow::Overload
     * @brief Namespace allocator overloading framework
     */
    namespace Overload {
        /**
         * @namespace BlackWidow::Overload
         * @brief CRTP-based namespace-isolated allocator
         * 
         * Provides:
         * - Per-class operator new/delete overloading
         * - Namespace-isolated memory pools
         * - Automatic allocation type tracking
         * - Zero-overhead compile-time polymorphism
         * 
         * Usage: Inherit from NamespaceAllocatorBase<YourClass>
         */
    }

    /**
     * @namespace BlackWidow::App
     * @brief Application-level namespaces (examples)
     */
    namespace App {
        // Example namespace-isolated components
        // Each component has its own isolated memory pool
    }

    // Convenience type aliases
    using StatsSnapshot = Core::Allocator::AtomicMemoryPool::StatsSnapshot;
    using AllocationType = Core::Allocator::AllocationType;

    /**
     * @brief Get global memory statistics snapshot
     * @return StatsSnapshot containing current allocation statistics
     */
    inline StatsSnapshot GetGlobalStats() {
        return Core::Allocator::AtomicMemoryPool::GetGlobalStats();
    }

    /**
     * @brief Print global memory statistics to stdout
     */
    inline void PrintStatistics() {
        IO::Binary::PrintGlobalStatistics();
    }

    /**
     * @brief Allocate object through global I/O handler
     * @tparam T Type to allocate
     * @tparam Args Constructor argument types
     * @param args Constructor arguments
     * @return Pointer to allocated object
     */
    template<typename T, typename... Args>
    inline T* AllocateGlobal(Args&&... args) {
        return IO::Binary::AllocateGlobal<T>(std::forward<Args>(args)...);
    }

    /**
     * @brief Deallocate object through global I/O handler
     * @tparam T Type to deallocate
     * @param ptr Pointer to object
     */
    template<typename T>
    inline void DeallocateGlobal(T* ptr) {
        IO::Binary::DeallocateGlobal(ptr);
    }

    /**
     * @brief Allocate array through global I/O handler
     * @tparam T Element type
     * @param count Number of elements
     * @return Pointer to allocated array
     */
    template<typename T>
    inline T* AllocateGlobalArray(size_t count) {
        return IO::Binary::AllocateGlobalArray<T>(count);
    }

    /**
     * @brief Deallocate array through global I/O handler
     * @tparam T Element type
     * @param ptr Pointer to array
     * @param count Number of elements
     */
    template<typename T>
    inline void DeallocateGlobalArray(T* ptr, size_t count) {
        IO::Binary::DeallocateGlobalArray(ptr, count);
    }

} // namespace BlackWidow

/**
 * @example Basic namespace-isolated allocation
 * @code
 * namespace MyApp {
 *     class MyClass : public BlackWidow::Overload::NamespaceAllocatorBase<MyClass> {
 *     public:
 *         MyClass(int val) : value_(val) {}
 *         void DoWork() { std::cout << "Working: " << value_ << '\n'; }
 *     private:
 *         int value_;
 *     };
 * }
 * 
 * // Usage - automatically uses isolated allocator
 * auto* obj = new MyApp::MyClass(42);
 * obj->DoWork();
 * delete obj;  // Tracked and logged
 * @endcode
 */

/**
 * @example Global allocation through I/O handler
 * @code
 * // Allocate through global handler
 * auto* obj = BlackWidow::AllocateGlobal<MyClass>(constructor_args);
 * obj->DoWork();
 * BlackWidow::DeallocateGlobal(obj);
 * 
 * // Array variant
 * auto* arr = BlackWidow::AllocateGlobalArray<MyClass>(10);
 * BlackWidow::DeallocateGlobalArray(arr, 10);
 * @endcode
 */

/**
 * @example STL container with custom allocator
 * @code
 * using IntAlloc = BlackWidow::Safe::Allocation::ManagedAllocator<int>;
 * std::vector<int, IntAlloc> vec;
 * vec.push_back(42);  // Uses namespace-isolated allocator
 * 
 * // Check statistics
 * BlackWidow::PrintStatistics();
 * @endcode
 */

#endif // BLACKWIDOW_MEMORY_FRAMEWORK_HPP
