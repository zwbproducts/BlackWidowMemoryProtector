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
// EXAMPLE 04: STL Container Integration (ManagedAllocator)
// ============================================================================
// This example demonstrates how to use the ManagedAllocator with STL
// containers for tracked memory management in standard library collections.
//
// Compile: g++ -std=c++17 -I../include -o 04_stl_integration 04_stl_integration.cpp -pthread
// ============================================================================

#include "MemoryPoolCore.hpp"
#include "SafeAllocator.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <map>
#include <set>
#include <string>
#include <algorithm>

// Type aliases for STL containers with ManagedAllocator
template<typename T>
using TrackedVector = std::vector<T, BlackWidow::Safe::Allocation::ManagedAllocator<T>>;

template<typename T>
using TrackedList = std::list<T, BlackWidow::Safe::Allocation::ManagedAllocator<T>>;

template<typename T>
using TrackedDeque = std::deque<T, BlackWidow::Safe::Allocation::ManagedAllocator<T>>;

// For map/set we need to use std::allocator_traits properly
template<typename K, typename V>
using TrackedMap = std::map<K, V, std::less<K>, 
    BlackWidow::Safe::Allocation::ManagedAllocator<std::pair<const K, V>>>;

template<typename T>
using TrackedSet = std::set<T, std::less<T>, BlackWidow::Safe::Allocation::ManagedAllocator<T>>;

int main() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  EXAMPLE 04: STL Container Integration                     ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    // ========================================================================
    // PATTERN 1: std::vector with ManagedAllocator
    // ========================================================================
    std::cout << "▶ PATTERN 1: Tracked std::vector<int>\n";
    std::cout << "────────────────────────────────────────\n";
    
    {
        TrackedVector<int> numbers;
        
        std::cout << "  Pushing 10 numbers...\n";
        for (int i = 0; i < 10; ++i) {
            numbers.push_back(i * 10);
        }
        
        std::cout << "  Contents: ";
        for (const auto& n : numbers) {
            std::cout << n << " ";
        }
        std::cout << "\n";
        
        std::cout << "  Capacity: " << numbers.capacity() << ", Size: " << numbers.size() << "\n";
    }
    std::cout << "  Vector destroyed - memory returned to pool\n\n";

    // ========================================================================
    // PATTERN 2: std::vector with complex objects
    // ========================================================================
    std::cout << "▶ PATTERN 2: Tracked std::vector<std::string>\n";
    std::cout << "─────────────────────────────────────────────\n";
    
    {
        TrackedVector<std::string> names;
        names.reserve(5);
        
        names.push_back("Alice");
        names.push_back("Bob");
        names.push_back("Charlie");
        names.push_back("Diana");
        names.push_back("Eve");
        
        std::cout << "  Names in vector:\n";
        for (size_t i = 0; i < names.size(); ++i) {
            std::cout << "    [" << i << "] " << names[i] << "\n";
        }
        
        // Demonstrate erase
        names.erase(names.begin() + 2);  // Remove Charlie
        std::cout << "  After erasing index 2: ";
        for (const auto& name : names) std::cout << name << " ";
        std::cout << "\n";
    }
    std::cout << "  Vector destroyed\n\n";

    // ========================================================================
    // PATTERN 3: std::list with ManagedAllocator
    // ========================================================================
    std::cout << "▶ PATTERN 3: Tracked std::list<double>\n";
    std::cout << "────────────────────────────────────────\n";
    
    {
        TrackedList<double> values;
        
        values.push_back(3.14);
        values.push_front(2.71);
        values.push_back(1.41);
        values.insert(++values.begin(), 1.61);  // Insert after first element
        
        std::cout << "  List contents (in order): ";
        for (const auto& v : values) {
            std::cout << v << " ";
        }
        std::cout << "\n";
        
        values.sort();
        std::cout << "  After sorting: ";
        for (const auto& v : values) {
            std::cout << v << " ";
        }
        std::cout << "\n";
    }
    std::cout << "  List destroyed\n\n";

    // ========================================================================
    // PATTERN 4: std::deque with ManagedAllocator
    // ========================================================================
    std::cout << "▶ PATTERN 4: Tracked std::deque<int>\n";
    std::cout << "────────────────────────────────────────\n";
    
    {
        TrackedDeque<int> deq;
        
        // Push from both ends
        deq.push_back(3);
        deq.push_front(1);
        deq.push_back(4);
        deq.push_front(0);
        deq.push_back(5);
        
        std::cout << "  Deque contents: ";
        for (const auto& d : deq) {
            std::cout << d << " ";
        }
        std::cout << "\n";
        
        std::cout << "  Front: " << deq.front() << ", Back: " << deq.back() << "\n";
        
        deq.pop_front();
        deq.pop_back();
        
        std::cout << "  After pop_front & pop_back: ";
        for (const auto& d : deq) {
            std::cout << d << " ";
        }
        std::cout << "\n";
    }
    std::cout << "  Deque destroyed\n\n";

    // ========================================================================
    // PATTERN 5: std::set with ManagedAllocator
    // ========================================================================
    std::cout << "▶ PATTERN 5: Tracked std::set<int>\n";
    std::cout << "────────────────────────────────────\n";
    
    {
        TrackedSet<int> uniqueNums;
        
        uniqueNums.insert(5);
        uniqueNums.insert(3);
        uniqueNums.insert(8);
        uniqueNums.insert(3);  // Duplicate - won't be added
        uniqueNums.insert(1);
        uniqueNums.insert(8);  // Duplicate - won't be added
        
        std::cout << "  Set contents (automatically sorted, unique): ";
        for (const auto& n : uniqueNums) {
            std::cout << n << " ";
        }
        std::cout << "\n";
        
        std::cout << "  Contains 3? " << (uniqueNums.count(3) ? "yes" : "no") << "\n";
        std::cout << "  Contains 7? " << (uniqueNums.count(7) ? "yes" : "no") << "\n";
    }
    std::cout << "  Set destroyed\n\n";

    // ========================================================================
    // PATTERN 6: std::map with ManagedAllocator
    // ========================================================================
    std::cout << "▶ PATTERN 6: Tracked std::map<std::string, int>\n";
    std::cout << "──────────────────────────────────────────────\n";
    
    {
        TrackedMap<std::string, int> scores;
        
        scores["Alice"] = 95;
        scores["Bob"] = 87;
        scores["Charlie"] = 92;
        scores.insert({"Diana", 88});
        
        std::cout << "  Map contents:\n";
        for (const auto& [name, score] : scores) {
            std::cout << "    " << name << ": " << score << "\n";
        }
        
        // Access and modify
        scores["Bob"] += 5;
        std::cout << "  Bob's new score: " << scores["Bob"] << "\n";
    }
    std::cout << "  Map destroyed\n\n";

    // ========================================================================
    // Print final statistics
    // ========================================================================
    std::cout << "▶ GLOBAL MEMORY STATISTICS\n";
    std::cout << "────────────────────────────\n";
    BlackWidow::Core::Allocator::AtomicMemoryPool::PrintGlobalStats();
    
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  STL integration example completed successfully! ✓         ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";
    
    return 0;
}
