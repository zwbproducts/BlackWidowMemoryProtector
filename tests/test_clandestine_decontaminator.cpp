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

// Test harness for Clandestine Forensic Decontaminator
// Compile: g++ -std=c++17 -o test_decontaminator test_clandestine_decontaminator.cpp -pthread

#include "ClandestineForensicDecontaminator.hpp"
#include <iostream>

// Example class using decontamination
class TestComponent : public BlackWidow::Overload::NamespaceAllocatorBase<TestComponent> {
private:
    int value;
    std::string name;
    
public:
    TestComponent(int v, const std::string& n) : value(v), name(n) {
        std::cout << "[TestComponent] Constructed: " << name << " = " << value << std::endl;
    }
    
    ~TestComponent() {
        std::cout << "[TestComponent] Destroyed: " << name << std::endl;
    }
    
    void Display() const {
        std::cout << "  " << name << " = " << value << std::endl;
    }
};

void TestBasicAllocation() {
    std::cout << "\n=== Test 1: Basic Allocation ===" << std::endl;
    
    ClandestineDecontaminator::ScopedDecontaminator scoped("BasicAllocationTest");
    
    auto* comp1 = DECONTAMINATED_ALLOC(TestComponent, 42, "Component1");
    auto* comp2 = DECONTAMINATED_ALLOC(TestComponent, 99, "Component2");
    
    comp1->Display();
    comp2->Display();
    
    DECONTAMINATED_FREE(comp1);
    DECONTAMINATED_FREE(comp2);
}

void TestArrayAllocation() {
    std::cout << "\n=== Test 2: Array Allocation ===" << std::endl;
    
    ClandestineDecontaminator::ScopedDecontaminator scoped("ArrayAllocationTest");
    
    int* array = DECONTAMINATED_ALLOC_ARRAY(int, 10);
    
    for (int i = 0; i < 10; i++) {
        array[i] = i * 10;
    }
    
    std::cout << "Array contents: ";
    for (int i = 0; i < 10; i++) {
        std::cout << array[i] << " ";
    }
    std::cout << std::endl;
    
    DECONTAMINATED_FREE_ARRAY(array, 10);
}

void TestStringBuffer() {
    std::cout << "\n=== Test 3: String Buffer ===" << std::endl;
    
    auto* buffer = new ClandestineDecontaminator::DecontaminatedStringBuffer("TestBuffer");
    
    buffer->Append("Hello ");
    buffer->Append("Decontaminated ");
    buffer->Append("World!");
    
    std::cout << "Buffer contents: " << buffer->Get() << std::endl;
    std::cout << "Buffer size: " << buffer->Size() << std::endl;
    
    delete buffer;
}

void TestCompilerState() {
    std::cout << "\n=== Test 4: Compiler State ===" << std::endl;
    
    auto* state = new ClandestineDecontaminator::DecontaminatedCompilerState();
    
    state->SetToken("BEGIN");
    state->SetLookAhead('{');
    state->IncrementLine();
    state->IncrementLine();
    
    std::cout << "Current token: " << state->GetToken() << std::endl;
    std::cout << "Look-ahead char: " << state->GetLookAhead() << std::endl;
    std::cout << "Line number: " << state->GetLineNumber() << std::endl;
    
    delete state;
}

void TestScopedDecontaminator() {
    std::cout << "\n=== Test 5: Scoped Decontaminator (RAII) ===" << std::endl;
    
    {
        ClandestineDecontaminator::ScopedDecontaminator scoped("DatabaseOperation");
        scoped.Log("Connecting to database");
        scoped.Log("Executing query");
        scoped.Log("Fetching results");
        scoped.Log("Closing connection");
        // Automatic cleanup when scoped goes out of scope
    }
    
    std::cout << "Scope exited - automatic cleanup completed" << std::endl;
}

void TestNestedAllocations() {
    std::cout << "\n=== Test 6: Nested Allocations ===" << std::endl;
    
    auto* outer = new ClandestineDecontaminator::DecontaminatorCore("OuterComponent");
    outer->LogActivity("Starting nested allocation test");
    
    {
        auto* inner = new ClandestineDecontaminator::DecontaminatorCore("InnerComponent");
        inner->LogActivity("Performing inner operations");
        
        auto* comp = DECONTAMINATED_ALLOC(TestComponent, 777, "NestedComponent");
        comp->Display();
        DECONTAMINATED_FREE(comp);
        
        delete inner;
    }
    
    outer->LogActivity("Nested allocation test completed");
    delete outer;
}

int main() {
    std::cout << "╔═══════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Clandestine Forensic Decontaminator - Test Suite        ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n" << std::endl;
    
    std::cout << "[MemoryPool] Initializing BlackWidow Decontaminated Environment" << std::endl;
    
    // Run all tests
    TestBasicAllocation();
    TestArrayAllocation();
    TestStringBuffer();
    TestCompilerState();
    TestScopedDecontaminator();
    TestNestedAllocations();
    
    // Print final statistics
    DECONTAMINATED_STATS();
    
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  All Tests Completed ✓                                    ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════════════════════════╝" << std::endl;
    
    return 0;
}
