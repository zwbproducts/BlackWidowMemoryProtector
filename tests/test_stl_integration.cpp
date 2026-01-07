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

// Test: STL Integration
#include "BlackWidowMemoryFramework.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <map>

int main() {
    std::cout << "[TEST] STL Integration\n" << std::endl;
    
    auto initial_stats = BlackWidow::GetGlobalStats();
    
    {
        // Vector with custom allocator
        using IntAlloc = BlackWidow::Safe::Allocation::ManagedAllocator<int>;
        std::vector<int, IntAlloc> vec;
        for (int i = 0; i < 10; ++i) {
            vec.push_back(i);
        }
        bool vec_works = (vec.size() == 10);
        
        // List with custom allocator
        using DoubleAlloc = BlackWidow::Safe::Allocation::ManagedAllocator<double>;
        std::list<double, DoubleAlloc> lst;
        lst.push_back(3.14);
        lst.push_back(2.71);
        bool list_works = (lst.size() == 2);
        
        bool success = vec_works && list_works;
        std::cout << "\n[RESULT] " << (success ? "✓ PASS" : "✗ FAIL") << std::endl;
        return success ? 0 : 1;
    }
}
