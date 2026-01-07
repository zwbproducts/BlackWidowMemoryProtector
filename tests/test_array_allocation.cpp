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

// Test: Array Allocation
#include "BlackWidowMemoryFramework.hpp"
#include <iostream>

namespace Test {
    class ArrayTestObject : public BlackWidow::Overload::NamespaceAllocatorBase<ArrayTestObject> {
    public:
        int id_;
        ArrayTestObject() : id_(0) {}
        ArrayTestObject(int id) : id_(id) {}
    };
}

int main() {
    std::cout << "[TEST] Array Allocation\n" << std::endl;
    
    auto initial_stats = BlackWidow::GetGlobalStats();
    
    // Test array allocation through global handler
    const size_t array_size = 10;
    auto* array = BlackWidow::AllocateGlobalArray<Test::ArrayTestObject>(array_size);
    
    // Verify array is valid
    bool array_valid = (array != nullptr);
    
    // Clean up
    BlackWidow::DeallocateGlobalArray(array, array_size);
    
    auto final_stats = BlackWidow::GetGlobalStats();
    bool no_leaks = (final_stats.current_allocations == initial_stats.current_allocations);
    
    bool success = array_valid && no_leaks;
    std::cout << "\n[RESULT] " << (success ? "✓ PASS" : "✗ FAIL") << std::endl;
    return success ? 0 : 1;
}
