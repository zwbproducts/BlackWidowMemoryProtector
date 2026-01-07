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

// Test: Thread Safety
#include "BlackWidowMemoryFramework.hpp"
#include <iostream>
#include <thread>
#include <vector>

namespace Test {
    class ThreadTestObject : public BlackWidow::Overload::NamespaceAllocatorBase<ThreadTestObject> {
    public:
        int value_;
        ThreadTestObject(int val) : value_(val) {}
    };
}

void worker_thread(int thread_id, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        auto* obj = new Test::ThreadTestObject(thread_id * 1000 + i);
        delete obj;
    }
}

int main() {
    std::cout << "[TEST] Thread Safety\n" << std::endl;
    
    auto initial_stats = BlackWidow::GetGlobalStats();
    
    const int num_threads = 4;
    const int iterations_per_thread = 100;
    
    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker_thread, i, iterations_per_thread);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    auto final_stats = BlackWidow::GetGlobalStats();
    
    // All threads completed, should have no leaks
    bool no_leaks = (final_stats.current_allocations == initial_stats.current_allocations);
    
    // Should have tracked all allocations
    uint64_t expected_allocs = num_threads * iterations_per_thread;
    bool tracked_all = (final_stats.total_allocations >= initial_stats.total_allocations + expected_allocs);
    
    bool success = no_leaks && tracked_all;
    std::cout << "\n[RESULT] " << (success ? "✓ PASS" : "✗ FAIL") << std::endl;
    return success ? 0 : 1;
}
