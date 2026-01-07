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

#ifndef MEMORY_POOL_CORE_HPP
#define MEMORY_POOL_CORE_HPP

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <iostream>
#include <mutex>
#include <string_view>

// Outermost namespace - Abstract Memory Pool/GC/JIT with atomics
namespace BlackWidow::Core::Allocator {

    // Allocation type enumeration for tracking
    enum class AllocationType : uint8_t {
        NEW_OPERATOR,
        DELETE_OPERATOR,
        NEW_ARRAY,
        DELETE_ARRAY,
        MALLOC,
        CALLOC,
        REALLOC,
        FREE,
        ALIGNED_ALLOC,
        PLACEMENT_NEW,
        CUSTOM_POOL
    };

    // Convert allocation type to string for stdout logging
    constexpr std::string_view AllocationTypeToString(AllocationType type) {
        switch (type) {
            case AllocationType::NEW_OPERATOR:     return "operator new";
            case AllocationType::DELETE_OPERATOR:  return "operator delete";
            case AllocationType::NEW_ARRAY:        return "operator new[]";
            case AllocationType::DELETE_ARRAY:     return "operator delete[]";
            case AllocationType::MALLOC:           return "malloc";
            case AllocationType::CALLOC:           return "calloc";
            case AllocationType::REALLOC:          return "realloc";
            case AllocationType::FREE:             return "free";
            case AllocationType::ALIGNED_ALLOC:    return "aligned_alloc";
            case AllocationType::PLACEMENT_NEW:    return "placement new";
            case AllocationType::CUSTOM_POOL:      return "custom_pool";
            default:                                return "unknown";
        }
    }

    // Statistics structure using atomics
    struct AllocationStats {
        std::atomic<uint64_t> total_allocations{0};
        std::atomic<uint64_t> total_deallocations{0};
        std::atomic<uint64_t> bytes_allocated{0};
        std::atomic<uint64_t> bytes_deallocated{0};
        std::atomic<uint64_t> current_allocations{0};
        std::atomic<uint64_t> peak_allocations{0};
    };

    // Core memory pool with GC/JIT capabilities
    class AtomicMemoryPool {
    protected:
        // Static protected inline memory pool - shared across all instances
        static inline AllocationStats global_stats_{};
        static inline std::atomic<bool> initialized_{false};
        static inline std::mutex pool_mutex_;

        // Instance-specific statistics
        AllocationStats instance_stats_{};

        // Protected constructor - only accessible to derived classes
        AtomicMemoryPool() {
            if (!initialized_.exchange(true, std::memory_order_acquire)) {
                std::lock_guard<std::mutex> lock(pool_mutex_);
                std::cout << "[MemoryPool] Initializing global atomic memory pool\n";
            }
        }

        // Log allocation event to stdout
        static void LogAllocation(AllocationType type, size_t size, void* ptr) {
            std::cout << "[ALLOC] Type: " << AllocationTypeToString(type) 
                      << " | Size: " << size << " bytes"
                      << " | Address: " << ptr << '\n';
        }

        // Log deallocation event to stdout
        static void LogDeallocation(AllocationType type, void* ptr) {
            std::cout << "[DEALLOC] Type: " << AllocationTypeToString(type)
                      << " | Address: " << ptr << '\n';
        }

        // Update statistics atomically
        void UpdateAllocStats(size_t size) {
            global_stats_.total_allocations.fetch_add(1, std::memory_order_relaxed);
            global_stats_.bytes_allocated.fetch_add(size, std::memory_order_relaxed);
            
            uint64_t current = global_stats_.current_allocations.fetch_add(1, std::memory_order_relaxed) + 1;
            uint64_t peak = global_stats_.peak_allocations.load(std::memory_order_relaxed);
            
            while (current > peak) {
                if (global_stats_.peak_allocations.compare_exchange_weak(
                    peak, current, std::memory_order_relaxed)) {
                    break;
                }
            }

            instance_stats_.total_allocations.fetch_add(1, std::memory_order_relaxed);
            instance_stats_.bytes_allocated.fetch_add(size, std::memory_order_relaxed);
        }

        void UpdateDeallocStats(size_t size) {
            global_stats_.total_deallocations.fetch_add(1, std::memory_order_relaxed);
            global_stats_.bytes_deallocated.fetch_add(size, std::memory_order_relaxed);
            global_stats_.current_allocations.fetch_sub(1, std::memory_order_relaxed);

            instance_stats_.total_deallocations.fetch_add(1, std::memory_order_relaxed);
            instance_stats_.bytes_deallocated.fetch_add(size, std::memory_order_relaxed);
        }

    public:
        virtual ~AtomicMemoryPool() = default;

        // Get global statistics snapshot
        struct StatsSnapshot {
            uint64_t total_allocations;
            uint64_t total_deallocations;
            uint64_t bytes_allocated;
            uint64_t bytes_deallocated;
            uint64_t current_allocations;
            uint64_t peak_allocations;
        };

        static StatsSnapshot GetGlobalStats() {
            StatsSnapshot snapshot;
            snapshot.total_allocations = 
                global_stats_.total_allocations.load(std::memory_order_relaxed);
            snapshot.total_deallocations = 
                global_stats_.total_deallocations.load(std::memory_order_relaxed);
            snapshot.bytes_allocated = 
                global_stats_.bytes_allocated.load(std::memory_order_relaxed);
            snapshot.bytes_deallocated = 
                global_stats_.bytes_deallocated.load(std::memory_order_relaxed);
            snapshot.current_allocations = 
                global_stats_.current_allocations.load(std::memory_order_relaxed);
            snapshot.peak_allocations = 
                global_stats_.peak_allocations.load(std::memory_order_relaxed);
            return snapshot;
        }

        // Print statistics to stdout
        static void PrintGlobalStats() {
            auto stats = GetGlobalStats();
            std::cout << "\n=== Global Memory Pool Statistics ===\n"
                      << "Total Allocations:   " << stats.total_allocations << '\n'
                      << "Total Deallocations: " << stats.total_deallocations << '\n'
                      << "Bytes Allocated:     " << stats.bytes_allocated << '\n'
                      << "Bytes Deallocated:   " << stats.bytes_deallocated << '\n'
                      << "Current Active:      " << stats.current_allocations << '\n'
                      << "Peak Allocations:    " << stats.peak_allocations << '\n'
                      << "====================================\n\n";
        }
    };

} // namespace BlackWidow::Core::Allocator

#endif // MEMORY_POOL_CORE_HPP
