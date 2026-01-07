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

// Test: Global Access Handler
#include "BlackWidowMemoryFramework.hpp"
#include <iostream>

namespace Test {
    class GlobalTestClass : public BlackWidow::Overload::NamespaceAllocatorBase<GlobalTestClass> {
    public:
        int value_;
        GlobalTestClass(int val = 0) : value_(val) {}
    };
}

int main() {
    std::cout << "[TEST] Global Access Handler\n" << std::endl;
    
    auto initial_stats = BlackWidow::GetGlobalStats();
    
    // Test global allocation
    auto* obj1 = BlackWidow::AllocateGlobal<Test::GlobalTestClass>(42);
    auto* obj2 = BlackWidow::AllocateGlobal<Test::GlobalTestClass>(100);
    
    bool values_correct = (obj1->value_ == 42) && (obj2->value_ == 100);
    
    BlackWidow::DeallocateGlobal(obj1);
    BlackWidow::DeallocateGlobal(obj2);
    
    auto final_stats = BlackWidow::GetGlobalStats();
    bool no_leaks = (final_stats.current_allocations == initial_stats.current_allocations);
    
    bool success = values_correct && no_leaks;
    std::cout << "\n[RESULT] " << (success ? "✓ PASS" : "✗ FAIL") << std::endl;
    return success ? 0 : 1;
}
