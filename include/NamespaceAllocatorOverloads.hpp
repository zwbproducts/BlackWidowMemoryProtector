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

#ifndef NAMESPACE_ALLOCATOR_OVERLOADS_HPP
#define NAMESPACE_ALLOCATOR_OVERLOADS_HPP

#include "SafeAllocator.hpp"
#include <memory>

// Namespace-specific allocation overloading framework
namespace BlackWidow::Overload {

    // Base class for namespace-isolated allocation
    template<typename Derived>
    class NamespaceAllocatorBase {
    protected:
        // Static protected inline memory pool accessor per derived type
        static inline Safe::Allocation::ManagedAllocator<Derived> allocator_{};

        // Protected allocation interface - only accessible to derived classes
        static void* AllocateMemory(size_t size) {
            std::cout << "[NamespaceAlloc] Type: " << typeid(Derived).name() 
                      << " allocating " << size << " bytes\n";
            
            // Use managed allocator for type-safe allocation
            size_t count = (size + sizeof(Derived) - 1) / sizeof(Derived);
            return allocator_.allocate(count);
        }

        static void DeallocateMemory(void* ptr, size_t size) {
            if (!ptr) return;

            std::cout << "[NamespaceAlloc] Type: " << typeid(Derived).name() 
                      << " deallocating " << size << " bytes at " << ptr << "\n";
            
            size_t count = (size + sizeof(Derived) - 1) / sizeof(Derived);
            allocator_.deallocate(static_cast<Derived*>(ptr), count);
        }

        // Protected constructor
        NamespaceAllocatorBase() = default;

    public:
        virtual ~NamespaceAllocatorBase() = default;

        // Overloaded operators - namespace-isolated
        static void* operator new(size_t size) {
            std::cout << "[operator new] Namespace-isolated allocation for type: " 
                      << typeid(Derived).name() << '\n';
            return AllocateMemory(size);
        }

        static void operator delete(void* ptr) noexcept {
            std::cout << "[operator delete] Namespace-isolated deallocation for type: " 
                      << typeid(Derived).name() << '\n';
            DeallocateMemory(ptr, sizeof(Derived));
        }

        static void* operator new[](size_t size) {
            std::cout << "[operator new[]] Namespace-isolated array allocation for type: " 
                      << typeid(Derived).name() << '\n';
            return AllocateMemory(size);
        }

        static void operator delete[](void* ptr) noexcept {
            std::cout << "[operator delete[]] Namespace-isolated array deallocation for type: " 
                      << typeid(Derived).name() << '\n';
            DeallocateMemory(ptr, 0); // Size not tracked for arrays
        }

        // Placement new overload
        static void* operator new(size_t size, void* ptr) noexcept {
            std::cout << "[placement new] Type: " << typeid(Derived).name() 
                      << " at address: " << ptr << '\n';
            return ptr;
        }

        static void operator delete(void* ptr, void* place) noexcept {
            std::cout << "[placement delete] Type: " << typeid(Derived).name() << '\n';
            // No deallocation for placement delete
        }
    };

} // namespace BlackWidow::Overload

// Example namespace-isolated application classes
namespace BlackWidow::App::ComponentA {

    // Component A with isolated allocation
    class DataProcessor : public Overload::NamespaceAllocatorBase<DataProcessor> {
    private:
        int data_value_;
        double processing_factor_;

    public:
        DataProcessor(int val = 0, double factor = 1.0) 
            : data_value_(val), processing_factor_(factor) {
            std::cout << "[ComponentA::DataProcessor] Constructed with value=" 
                      << val << ", factor=" << factor << '\n';
        }

        ~DataProcessor() {
            std::cout << "[ComponentA::DataProcessor] Destructed\n";
        }

        void Process() {
            std::cout << "[ComponentA::DataProcessor] Processing: " 
                      << data_value_ * processing_factor_ << '\n';
        }
    };

} // namespace BlackWidow::App::ComponentA

namespace BlackWidow::App::ComponentB {

    // Component B with separate isolated allocation
    class NetworkHandler : public Overload::NamespaceAllocatorBase<NetworkHandler> {
    private:
        char buffer_[256];
        size_t buffer_size_;

    public:
        explicit NetworkHandler(size_t size = 256) : buffer_size_(size) {
            std::cout << "[ComponentB::NetworkHandler] Constructed with buffer size=" 
                      << size << '\n';
        }

        ~NetworkHandler() {
            std::cout << "[ComponentB::NetworkHandler] Destructed\n";
        }

        void Send(const char* msg) {
            std::cout << "[ComponentB::NetworkHandler] Sending: " << msg << '\n';
        }
    };

} // namespace BlackWidow::App::ComponentB

#endif // NAMESPACE_ALLOCATOR_OVERLOADS_HPP
