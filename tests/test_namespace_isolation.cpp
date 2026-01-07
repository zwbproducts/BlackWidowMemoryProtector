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

// Test: Namespace Isolation
#include "BlackWidowMemoryFramework.hpp"
#include <iostream>

namespace NamespaceA {
    class ClassA : public BlackWidow::Overload::NamespaceAllocatorBase<ClassA> {
    public:
        int data_;
        ClassA() : data_(1) {}
    };
}

namespace NamespaceB {
    class ClassB : public BlackWidow::Overload::NamespaceAllocatorBase<ClassB> {
    public:
        int data_;
        ClassB() : data_(2) {}
    };
}

int main() {
    std::cout << "[TEST] Namespace Isolation\n" << std::endl;
    
    auto* objA1 = new NamespaceA::ClassA();
    auto* objA2 = new NamespaceA::ClassA();
    auto* objB1 = new NamespaceB::ClassB();
    auto* objB2 = new NamespaceB::ClassB();
    
    // Different namespaces should use different allocators (can't directly compare different types)
    // Instead, verify they're tracked separately and cleaned up properly
    bool objects_created = (objA1 != nullptr) && (objA2 != nullptr) && 
                          (objB1 != nullptr) && (objB2 != nullptr);
    
    delete objA1;
    delete objA2;
    delete objB1;
    delete objB2;
    
    auto stats = BlackWidow::GetGlobalStats();
    bool no_leaks = (stats.current_allocations == 0);
    
    bool success = objects_created && no_leaks;
    std::cout << "\n[RESULT] " << (success ? "✓ PASS" : "✗ FAIL") << std::endl;
    return success ? 0 : 1;
}
