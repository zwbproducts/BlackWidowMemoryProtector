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

#ifndef SAFE_ALLOCATOR_HPP
#define SAFE_ALLOCATOR_HPP

#include "MemoryPoolCore.hpp"
#include <new>
#include <cstdlib>
#include <cstring>

// Safe namespace for protected allocation implementation
namespace BlackWidow::Safe::Allocation {

    // Forward declaration for friend access
    template<typename T>
    class ManagedAllocator;

    // Protected allocation manager - acts as friend to classes needing allocation
    class ProtectedAllocationManager : public Core::Allocator::AtomicMemoryPool {
    private:
        // Private constructor - only accessible through friend template
        ProtectedAllocationManager() = default;

        // Friend template has access to create instances
        template<typename T>
        friend class ManagedAllocator;

        // Actual allocation implementation with type tracking
        void* AllocateImpl(size_t size, Core::Allocator::AllocationType type) {
            void* ptr = nullptr;

            switch (type) {
                case Core::Allocator::AllocationType::NEW_OPERATOR:
                case Core::Allocator::AllocationType::NEW_ARRAY:
                case Core::Allocator::AllocationType::CUSTOM_POOL:
                    ptr = ::operator new(size, std::nothrow);
                    break;

                case Core::Allocator::AllocationType::MALLOC:
                    ptr = std::malloc(size);
                    break;

                case Core::Allocator::AllocationType::CALLOC:
                    ptr = std::calloc(1, size);
                    break;

                case Core::Allocator::AllocationType::ALIGNED_ALLOC:
                    ptr = std::aligned_alloc(alignof(std::max_align_t), size);
                    break;

                default:
                    ptr = ::operator new(size, std::nothrow);
                    break;
            }

            if (ptr) {
                LogAllocation(type, size, ptr);
                UpdateAllocStats(size);
            }

            return ptr;
        }

        // Deallocation implementation
        void DeallocateImpl(void* ptr, size_t size, Core::Allocator::AllocationType type) {
            if (!ptr) return;

            LogDeallocation(type, ptr);
            UpdateDeallocStats(size);

            switch (type) {
                case Core::Allocator::AllocationType::DELETE_OPERATOR:
                case Core::Allocator::AllocationType::DELETE_ARRAY:
                case Core::Allocator::AllocationType::CUSTOM_POOL:
                    ::operator delete(ptr);
                    break;

                case Core::Allocator::AllocationType::FREE:
                    std::free(ptr);
                    break;

                default:
                    ::operator delete(ptr);
                    break;
            }
        }

        // Reallocation implementation
        void* ReallocateImpl(void* old_ptr, size_t old_size, size_t new_size) {
            void* new_ptr = std::realloc(old_ptr, new_size);
            
            if (new_ptr) {
                LogDeallocation(Core::Allocator::AllocationType::REALLOC, old_ptr);
                LogAllocation(Core::Allocator::AllocationType::REALLOC, new_size, new_ptr);
                
                if (new_size > old_size) {
                    UpdateAllocStats(new_size - old_size);
                } else {
                    UpdateDeallocStats(old_size - new_size);
                }
            }

            return new_ptr;
        }

    public:
        // Deleted copy/move operations - singleton pattern per type
        ProtectedAllocationManager(const ProtectedAllocationManager&) = delete;
        ProtectedAllocationManager& operator=(const ProtectedAllocationManager&) = delete;
        ProtectedAllocationManager(ProtectedAllocationManager&&) = delete;
        ProtectedAllocationManager& operator=(ProtectedAllocationManager&&) = delete;

        ~ProtectedAllocationManager() override = default;
    };

    // Managed allocator template - provides type-safe interface
    template<typename T>
    class ManagedAllocator {
    private:
        // Static protected instance per type T
        static inline ProtectedAllocationManager manager_{};

    public:
        using value_type = T;

        ManagedAllocator() noexcept = default;

        template<typename U>
        ManagedAllocator(const ManagedAllocator<U>&) noexcept {}

        // Allocate n objects of type T
        T* allocate(size_t n) {
            size_t size = n * sizeof(T);
            void* ptr = manager_.AllocateImpl(size, Core::Allocator::AllocationType::CUSTOM_POOL);
            
            if (!ptr) {
                throw std::bad_alloc();
            }

            return static_cast<T*>(ptr);
        }

        // Deallocate memory
        void deallocate(T* ptr, size_t n) noexcept {
            size_t size = n * sizeof(T);
            manager_.DeallocateImpl(ptr, size, Core::Allocator::AllocationType::CUSTOM_POOL);
        }

        // Equality comparison
        template<typename U>
        bool operator==(const ManagedAllocator<U>&) const noexcept {
            return true;
        }

        template<typename U>
        bool operator!=(const ManagedAllocator<U>&) const noexcept {
            return false;
        }
    };

} // namespace BlackWidow::Safe::Allocation

#endif // SAFE_ALLOCATOR_HPP
