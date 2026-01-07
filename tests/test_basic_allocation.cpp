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

// Test: Basic Allocation Tracking
#include "BlackWidowMemoryFramework.hpp"
#include <iostream>

namespace Test {
    class TestObject : public BlackWidow::Overload::NamespaceAllocatorBase<TestObject> {
    public:
        int value_;
        TestObject(int val = 0) : value_(val) {}
    };
}

int main() {
    std::cout << "[TEST] Basic Allocation Tracking\n" << std::endl;
    
    auto initial_stats = BlackWidow::GetGlobalStats();
    
    {
        auto* obj1 = new Test::TestObject(42);
        auto* obj2 = new Test::TestObject(100);
        auto* obj3 = new Test::TestObject(200);
        
        delete obj1;
        delete obj2;
        delete obj3;
    }
    
    auto final_stats = BlackWidow::GetGlobalStats();
    
    bool success = (final_stats.current_allocations == initial_stats.current_allocations) &&
                   (final_stats.total_allocations > initial_stats.total_allocations);
    
    std::cout << "\n[RESULT] " << (success ? "✓ PASS" : "✗ FAIL") << std::endl;
    return success ? 0 : 1;
}
