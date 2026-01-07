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

// Test: Memory Leak Detection
#include "BlackWidowMemoryFramework.hpp"
#include <iostream>

namespace Test {
    class LeakTestObject : public BlackWidow::Overload::NamespaceAllocatorBase<LeakTestObject> {
    public:
        int data_[100];
        LeakTestObject() { for(int i=0; i<100; ++i) data_[i] = i; }
    };
}

int main() {
    std::cout << "[TEST] Memory Leak Detection\n" << std::endl;
    
    auto initial_stats = BlackWidow::GetGlobalStats();
    
    {
        auto* obj1 = new Test::LeakTestObject();
        auto* obj2 = new Test::LeakTestObject();
        auto* obj3 = new Test::LeakTestObject();
        
        delete obj1;
        delete obj2;
        delete obj3;
    }
    
    auto final_stats = BlackWidow::GetGlobalStats();
    
    // Should have no active allocations
    bool no_leaks = (final_stats.current_allocations == initial_stats.current_allocations);
    
    // Should have tracked allocations
    bool tracked = (final_stats.total_allocations > initial_stats.total_allocations);
    
    bool success = no_leaks && tracked;
    std::cout << "\n[RESULT] " << (success ? "✓ PASS" : "✗ FAIL") << std::endl;
    return success ? 0 : 1;
}
