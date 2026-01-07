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

// ============================================================================
// EXAMPLE 06: Thread Safety Demonstration
// ============================================================================
// This example demonstrates thread-safe memory allocation using the
// BlackWidow Memory Framework's atomic statistics and concurrent allocations.
//
// Compile: g++ -std=c++17 -I../include -o 06_thread_safety 06_thread_safety.cpp -pthread
// ============================================================================

#include "ClandestineForensicDecontaminator.hpp"
#include "IOBinaryHandler.hpp"
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <atomic>
#include <chrono>

// Thread-safe output
std::mutex cout_mutex;

void ThreadSafeLog(const std::string& msg) {
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << msg << "\n";
}

// Worker data structure
struct WorkerData {
    int worker_id;
    int iterations;
    std::atomic<int>* completed_count;
    
    WorkerData(int id, int iter, std::atomic<int>* counter)
        : worker_id(id), iterations(iter), completed_count(counter) {}
};

// Worker function that performs allocations
void AllocationWorker(WorkerData data) {
    using Core = ClandestineDecontaminator::DecontaminatorCore;
    
    ThreadSafeLog("  [Worker " + std::to_string(data.worker_id) + "] Starting...");
    
    for (int i = 0; i < data.iterations; ++i) {
        // Allocate
        auto* obj = Core::AllocateDecontaminated<BlackWidow::App::ComponentA::DataProcessor>(
            data.worker_id * 100 + i, static_cast<double>(i) / 10.0);
        
        // Simulate some work
        std::this_thread::sleep_for(std::chrono::microseconds(100));
        
        // Process
        obj->Process();
        
        // Deallocate
        Core::DeallocateDecontaminated(obj);
        
        data.completed_count->fetch_add(1);
    }
    
    ThreadSafeLog("  [Worker " + std::to_string(data.worker_id) + "] Completed " 
                  + std::to_string(data.iterations) + " allocations");
}

// Array allocation worker
void ArrayWorker(int worker_id, int array_size, std::atomic<int>* completed) {
    ThreadSafeLog("  [ArrayWorker " + std::to_string(worker_id) + "] Starting...");
    
    for (int i = 0; i < 3; ++i) {
        auto* arr = BlackWidow::IO::Binary::AllocateGlobalArray<int>(static_cast<size_t>(array_size));
        
        // Fill array
        for (int j = 0; j < array_size; ++j) {
            arr[j] = worker_id * 1000 + j;
        }
        
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        
        BlackWidow::IO::Binary::DeallocateGlobalArray(arr, static_cast<size_t>(array_size));
        completed->fetch_add(1);
    }
    
    ThreadSafeLog("  [ArrayWorker " + std::to_string(worker_id) + "] Done");
}

int main() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  EXAMPLE 06: Thread Safety Demonstration                   ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    // Disable verbose logging for cleaner concurrent output
    ClandestineDecontaminator::DecontaminatorCore::SetVerboseLogging(false);

    // ========================================================================
    // TEST 1: Concurrent Object Allocations
    // ========================================================================
    std::cout << "▶ TEST 1: Concurrent Object Allocations (4 threads)\n";
    std::cout << "─────────────────────────────────────────────────────\n";
    
    {
        constexpr int NUM_THREADS = 4;
        constexpr int ITERATIONS_PER_THREAD = 10;
        
        std::atomic<int> completed_count{0};
        std::vector<std::thread> threads;
        
        auto start = std::chrono::high_resolution_clock::now();
        
        // Launch threads
        for (int i = 0; i < NUM_THREADS; ++i) {
            threads.emplace_back(AllocationWorker, 
                WorkerData(i, ITERATIONS_PER_THREAD, &completed_count));
        }
        
        // Wait for completion
        for (auto& t : threads) {
            t.join();
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        
        std::cout << "\n  Total allocations completed: " << completed_count.load() << "\n";
        std::cout << "  Expected: " << (NUM_THREADS * ITERATIONS_PER_THREAD) << "\n";
        std::cout << "  Time elapsed: " << duration.count() << "ms\n";
        std::cout << "  Result: " << (completed_count.load() == NUM_THREADS * ITERATIONS_PER_THREAD 
                                      ? "✓ PASS" : "✗ FAIL") << "\n";
    }
    
    std::cout << "\n";

    // ========================================================================
    // TEST 2: Concurrent Array Allocations
    // ========================================================================
    std::cout << "▶ TEST 2: Concurrent Array Allocations (3 threads)\n";
    std::cout << "────────────────────────────────────────────────────\n";
    
    {
        constexpr int NUM_THREADS = 3;
        constexpr int ARRAY_SIZE = 100;
        
        std::atomic<int> completed{0};
        std::vector<std::thread> threads;
        
        for (int i = 0; i < NUM_THREADS; ++i) {
            threads.emplace_back(ArrayWorker, i, ARRAY_SIZE, &completed);
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        std::cout << "\n  Array operations completed: " << completed.load() << "\n";
        std::cout << "  Expected: " << (NUM_THREADS * 3) << "\n";
        std::cout << "  Result: " << (completed.load() == NUM_THREADS * 3 ? "✓ PASS" : "✗ FAIL") << "\n";
    }
    
    std::cout << "\n";

    // ========================================================================
    // TEST 3: Mixed Allocation Types Concurrently
    // ========================================================================
    std::cout << "▶ TEST 3: Mixed Concurrent Allocations\n";
    std::cout << "────────────────────────────────────────\n";
    
    {
        std::atomic<int> total_ops{0};
        std::vector<std::thread> threads;
        
        // Object allocation threads
        for (int i = 0; i < 2; ++i) {
            threads.emplace_back([&total_ops, i]() {
                for (int j = 0; j < 5; ++j) {
                    auto* obj = DECONTAMINATED_ALLOC(BlackWidow::App::ComponentB::NetworkHandler, 256);
                    std::this_thread::sleep_for(std::chrono::microseconds(10));
                    DECONTAMINATED_FREE(obj);
                    total_ops.fetch_add(1);
                }
            });
        }
        
        // Array allocation threads
        for (int i = 0; i < 2; ++i) {
            threads.emplace_back([&total_ops, i]() {
                for (int j = 0; j < 5; ++j) {
                    auto* arr = DECONTAMINATED_ALLOC_ARRAY(double, 50);
                    std::this_thread::sleep_for(std::chrono::microseconds(10));
                    DECONTAMINATED_FREE_ARRAY(arr, 50);
                    total_ops.fetch_add(1);
                }
            });
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        std::cout << "  Mixed operations completed: " << total_ops.load() << "\n";
        std::cout << "  Expected: 20\n";
        std::cout << "  Result: " << (total_ops.load() == 20 ? "✓ PASS" : "✗ FAIL") << "\n";
    }
    
    std::cout << "\n";

    // ========================================================================
    // TEST 4: Statistics Accuracy Under Concurrency
    // ========================================================================
    std::cout << "▶ TEST 4: Statistics Accuracy Under Concurrency\n";
    std::cout << "──────────────────────────────────────────────────\n";
    
    {
        // Get stats before test
        auto before_stats = BlackWidow::Core::Allocator::AtomicMemoryPool::GetGlobalStats();
        
        std::atomic<int> alloc_count{0};
        std::vector<std::thread> threads;
        
        constexpr int THREADS = 4;
        constexpr int OPS_PER_THREAD = 25;
        
        for (int i = 0; i < THREADS; ++i) {
            threads.emplace_back([&alloc_count]() {
                for (int j = 0; j < OPS_PER_THREAD; ++j) {
                    auto* data = BlackWidow::IO::Binary::AllocateGlobal<int>();
                    *data = j;
                    BlackWidow::IO::Binary::DeallocateGlobal(data);
                    alloc_count.fetch_add(1);
                }
            });
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        auto after_stats = BlackWidow::Core::Allocator::AtomicMemoryPool::GetGlobalStats();
        
        uint64_t new_allocs = after_stats.total_allocations - before_stats.total_allocations;
        uint64_t new_deallocs = after_stats.total_deallocations - before_stats.total_deallocations;
        
        std::cout << "  Operations tracked: " << alloc_count.load() << "\n";
        std::cout << "  New allocations in stats: " << new_allocs << "\n";
        std::cout << "  New deallocations in stats: " << new_deallocs << "\n";
        std::cout << "  Current active: " << after_stats.current_allocations << "\n";
        std::cout << "  Result: " << ((new_allocs == new_deallocs) ? "✓ PASS (balanced)" : "✗ FAIL") << "\n";
    }
    
    std::cout << "\n";

    // Re-enable verbose logging
    ClandestineDecontaminator::DecontaminatorCore::SetVerboseLogging(true);

    // ========================================================================
    // Print final statistics
    // ========================================================================
    std::cout << "▶ FINAL GLOBAL STATISTICS\n";
    std::cout << "──────────────────────────\n";
    DECONTAMINATED_STATS();
    
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  Thread safety example completed successfully! ✓           ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";
    
    return 0;
}
