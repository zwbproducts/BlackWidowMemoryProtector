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

// Test: Statistics Accuracy
#include "BlackWidowMemoryFramework.hpp"
#include <iostream>

namespace Test {
    class StatsTestObject : public BlackWidow::Overload::NamespaceAllocatorBase<StatsTestObject> {
    public:
        char data_[64];
        StatsTestObject() { for(int i=0; i<64; ++i) data_[i] = 'A'; }
    };
}

int main() {
    std::cout << "[TEST] Statistics Accuracy\n" << std::endl;
    
    auto initial_stats = BlackWidow::GetGlobalStats();
    
    const int num_objects = 5;
    Test::StatsTestObject* objects[num_objects];
    
    // Allocate
    for (int i = 0; i < num_objects; ++i) {
        objects[i] = new Test::StatsTestObject();
    }
    
    auto mid_stats = BlackWidow::GetGlobalStats();
    
    // Check stats after allocation
    bool alloc_count_correct = (mid_stats.current_allocations >= initial_stats.current_allocations + num_objects);
    bool total_allocs_increased = (mid_stats.total_allocations > initial_stats.total_allocations);
    
    // Deallocate
    for (int i = 0; i < num_objects; ++i) {
        delete objects[i];
    }
    
    auto final_stats = BlackWidow::GetGlobalStats();
    
    // Check stats after deallocation
    bool dealloc_count_correct = (final_stats.total_deallocations >= initial_stats.total_deallocations + num_objects);
    bool no_leaks = (final_stats.current_allocations == initial_stats.current_allocations);
    
    bool success = alloc_count_correct && total_allocs_increased && 
                   dealloc_count_correct && no_leaks;
    
    std::cout << "\nStatistics:" << std::endl;
    std::cout << "  Initial allocations: " << initial_stats.current_allocations << std::endl;
    std::cout << "  Mid allocations:     " << mid_stats.current_allocations << std::endl;
    std::cout << "  Final allocations:   " << final_stats.current_allocations << std::endl;
    std::cout << "  Total allocated:     " << final_stats.total_allocations << std::endl;
    std::cout << "  Total deallocated:   " << final_stats.total_deallocations << std::endl;
    
    std::cout << "\n[RESULT] " << (success ? "✓ PASS" : "✗ FAIL") << std::endl;
    return success ? 0 : 1;
}
