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

#include "MemoryPoolCore.hpp"
#include "SafeAllocator.hpp"
#include "IOBinaryHandler.hpp"
#include "NamespaceAllocatorOverloads.hpp"
#include <iostream>
#include <vector>

// Example demonstrating all allocation patterns
int main() {
    std::cout << "\n========================================\n";
    std::cout << "BlackWidow Memory Management Framework\n";
    std::cout << "========================================\n\n";

    // ====================================================================
    // Example 1: Namespace-isolated allocations with operator overloading
    // ====================================================================
    std::cout << "\n--- Example 1: Namespace-Isolated Allocations ---\n";
    
    {
        std::cout << "\n[Test] Creating ComponentA::DataProcessor\n";
        auto* processor = new BlackWidow::App::ComponentA::DataProcessor(42, 2.5);
        processor->Process();
        delete processor;
    }

    {
        std::cout << "\n[Test] Creating ComponentB::NetworkHandler\n";
        auto* handler = new BlackWidow::App::ComponentB::NetworkHandler(512);
        handler->Send("Hello from BlackWidow!");
        delete handler;
    }

    // ====================================================================
    // Example 2: Array allocations with namespace isolation
    // ====================================================================
    std::cout << "\n--- Example 2: Namespace-Isolated Array Allocations ---\n";
    
    {
        std::cout << "\n[Test] Creating array of DataProcessors\n";
        auto* processors = new BlackWidow::App::ComponentA::DataProcessor[3];
        for (int i = 0; i < 3; ++i) {
            processors[i].Process();
        }
        delete[] processors;
    }

    // ====================================================================
    // Example 3: Global access through I/O Binary Handler
    // ====================================================================
    std::cout << "\n--- Example 3: Global Access via I/O Handler ---\n";
    
    {
        std::cout << "\n[Test] Allocating via GlobalAccessHandler\n";
        auto* global_processor = BlackWidow::IO::Binary::AllocateGlobal<
            BlackWidow::App::ComponentA::DataProcessor>(100, 3.14);
        global_processor->Process();
        BlackWidow::IO::Binary::DeallocateGlobal(global_processor);
    }

    {
        std::cout << "\n[Test] Allocating array via GlobalAccessHandler\n";
        auto* global_array = BlackWidow::IO::Binary::AllocateGlobalArray<
            BlackWidow::App::ComponentB::NetworkHandler>(5);
        global_array[0].Send("Message from global array");
        BlackWidow::IO::Binary::DeallocateGlobalArray(global_array, 5);
    }

    // ====================================================================
    // Example 4: STL container with ManagedAllocator
    // ====================================================================
    std::cout << "\n--- Example 4: STL Container with Custom Allocator ---\n";
    
    {
        std::cout << "\n[Test] Using std::vector with ManagedAllocator\n";
        using IntAllocator = BlackWidow::Safe::Allocation::ManagedAllocator<int>;
        std::vector<int, IntAllocator> vec;
        
        std::cout << "[Test] Pushing elements to vector\n";
        for (int i = 0; i < 5; ++i) {
            vec.push_back(i * 10);
        }
        
        std::cout << "[Test] Vector contents: ";
        for (const auto& val : vec) {
            std::cout << val << " ";
        }
        std::cout << "\n";
    }

    // ====================================================================
    // Example 5: Placement new with namespace-isolated class
    // ====================================================================
    std::cout << "\n--- Example 5: Placement New ---\n";
    
    {
        std::cout << "\n[Test] Using placement new\n";
        alignas(BlackWidow::App::ComponentA::DataProcessor) 
            unsigned char buffer[sizeof(BlackWidow::App::ComponentA::DataProcessor)];
        
        auto* placed = new (buffer) BlackWidow::App::ComponentA::DataProcessor(999, 1.5);
        placed->Process();
        placed->~DataProcessor();  // Manual destruction required
    }

    // ====================================================================
    // Example 6: Different allocation types demonstration
    // ====================================================================
    std::cout << "\n--- Example 6: Multiple Allocation Types ---\n";
    
    {
        std::cout << "\n[Test] Creating multiple objects to show allocation tracking\n";
        
        auto* obj1 = new BlackWidow::App::ComponentA::DataProcessor(1, 1.0);
        auto* obj2 = new BlackWidow::App::ComponentB::NetworkHandler(128);
        auto* obj3 = BlackWidow::IO::Binary::AllocateGlobal<
            BlackWidow::App::ComponentA::DataProcessor>(2, 2.0);
        
        obj1->Process();
        obj2->Send("Test message");
        obj3->Process();
        
        delete obj1;
        delete obj2;
        BlackWidow::IO::Binary::DeallocateGlobal(obj3);
    }

    // ====================================================================
    // Print final statistics
    // ====================================================================
    std::cout << "\n--- Final Memory Statistics ---\n";
    BlackWidow::IO::Binary::PrintGlobalStatistics();

    std::cout << "\n========================================\n";
    std::cout << "All tests completed successfully!\n";
    std::cout << "========================================\n\n";

    return 0;
}
