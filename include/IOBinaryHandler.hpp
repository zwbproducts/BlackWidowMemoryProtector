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

#ifndef IO_BINARY_HANDLER_HPP
#define IO_BINARY_HANDLER_HPP

#include "SafeAllocator.hpp"
#include <iostream>
#include <sstream>
#include <type_traits>
#include <memory>

// I/O Binary Handler namespace - provides controlled global access
namespace BlackWidow::IO::Binary {

    // Binary serialization traits
    template<typename T>
    struct is_trivially_serializable : std::bool_constant<
        std::is_trivially_copyable_v<T> && std::is_standard_layout_v<T>
    > {};

    // Handler for global namespace access through I/O operations
    class GlobalAccessHandler {
    private:
        // Prevent direct instantiation
        GlobalAccessHandler() = default;

    public:
        // Singleton access pattern
        static GlobalAccessHandler& Instance() {
            static GlobalAccessHandler instance;
            return instance;
        }

        // Deleted copy/move operations
        GlobalAccessHandler(const GlobalAccessHandler&) = delete;
        GlobalAccessHandler& operator=(const GlobalAccessHandler&) = delete;
        GlobalAccessHandler(GlobalAccessHandler&&) = delete;
        GlobalAccessHandler& operator=(GlobalAccessHandler&&) = delete;

        // Controlled allocation through I/O handler (extern callable)
        template<typename T, typename... Args>
        T* AllocateGlobal(Args&&... args) {
            std::cout << "[GlobalAccess] Allocating type: " << typeid(T).name() << '\n';
            
            Safe::Allocation::ManagedAllocator<T> allocator;
            T* ptr = allocator.allocate(1);
            
            if (ptr) {
                // Construct object in-place
                new (ptr) T(std::forward<Args>(args)...);
                std::cout << "[GlobalAccess] Successfully allocated at: " << ptr << '\n';
            }
            
            return ptr;
        }

        // Controlled deallocation through I/O handler
        template<typename T>
        void DeallocateGlobal(T* ptr) {
            if (!ptr) {
                std::cout << "[GlobalAccess] Attempted to deallocate nullptr\n";
                return;
            }

            std::cout << "[GlobalAccess] Deallocating type: " << typeid(T).name() 
                      << " at: " << ptr << '\n';
            
            // Destroy object
            ptr->~T();
            
            Safe::Allocation::ManagedAllocator<T> allocator;
            allocator.deallocate(ptr, 1);
            
            std::cout << "[GlobalAccess] Deallocation complete\n";
        }

        // Binary write with allocation tracking
        template<typename T>
        bool WriteBinary(std::ostream& os, const T& obj) {
            static_assert(is_trivially_serializable<T>::value,
                "Type must be trivially serializable for binary write");

            std::cout << "[BinaryIO] Writing " << sizeof(T) << " bytes of type: " 
                      << typeid(T).name() << '\n';

            os.write(reinterpret_cast<const char*>(&obj), sizeof(T));
            return os.good();
        }

        // Binary read with allocation tracking
        template<typename T>
        bool ReadBinary(std::istream& is, T& obj) {
            static_assert(is_trivially_serializable<T>::value,
                "Type must be trivially serializable for binary read");

            std::cout << "[BinaryIO] Reading " << sizeof(T) << " bytes of type: " 
                      << typeid(T).name() << '\n';

            is.read(reinterpret_cast<char*>(&obj), sizeof(T));
            return is.good();
        }

        // Array allocation with controlled access
        template<typename T>
        T* AllocateArray(size_t count) {
            std::cout << "[GlobalAccess] Allocating array of " << count 
                      << " elements of type: " << typeid(T).name() << '\n';
            
            Safe::Allocation::ManagedAllocator<T> allocator;
            T* ptr = allocator.allocate(count);
            
            if (ptr) {
                // Default construct all elements
                for (size_t i = 0; i < count; ++i) {
                    new (ptr + i) T();
                }
                std::cout << "[GlobalAccess] Array allocated at: " << ptr << '\n';
            }
            
            return ptr;
        }

        // Array deallocation
        template<typename T>
        void DeallocateArray(T* ptr, size_t count) {
            if (!ptr) {
                std::cout << "[GlobalAccess] Attempted to deallocate nullptr array\n";
                return;
            }

            std::cout << "[GlobalAccess] Deallocating array of " << count 
                      << " elements at: " << ptr << '\n';
            
            // Destroy all elements
            for (size_t i = 0; i < count; ++i) {
                (ptr + i)->~T();
            }
            
            Safe::Allocation::ManagedAllocator<T> allocator;
            allocator.deallocate(ptr, count);
            
            std::cout << "[GlobalAccess] Array deallocation complete\n";
        }

        // Print global memory statistics
        void PrintStatistics() {
            Core::Allocator::AtomicMemoryPool::PrintGlobalStats();
        }
    };

    // Global extern-callable function wrappers
    template<typename T, typename... Args>
    inline T* AllocateGlobal(Args&&... args) {
        return GlobalAccessHandler::Instance().AllocateGlobal<T>(std::forward<Args>(args)...);
    }

    template<typename T>
    inline void DeallocateGlobal(T* ptr) {
        GlobalAccessHandler::Instance().DeallocateGlobal(ptr);
    }

    template<typename T>
    inline T* AllocateGlobalArray(size_t count) {
        return GlobalAccessHandler::Instance().AllocateArray<T>(count);
    }

    template<typename T>
    inline void DeallocateGlobalArray(T* ptr, size_t count) {
        GlobalAccessHandler::Instance().DeallocateArray(ptr, count);
    }

    inline void PrintGlobalStatistics() {
        GlobalAccessHandler::Instance().PrintStatistics();
    }

} // namespace BlackWidow::IO::Binary

#endif // IO_BINARY_HANDLER_HPP
