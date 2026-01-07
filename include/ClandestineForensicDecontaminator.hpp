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

// ==============================================================================
// CLANDESTINE FORENSIC DECONTAMINATOR - HEADER LIBRARY
// BlackWidow Memory Framework Integration Layer
// 
// This header can be included in ANY C++ or C project to enforce namespace-
// isolated memory management through the BlackWidow framework.
//
// Usage:
//   #include "ClandestineForensicDecontaminator.hpp"
//   
//   auto* obj = ClandestineForensicDecontaminator::AllocateDecontaminated<MyClass>(args...);
//   ClandestineForensicDecontaminator::DeallocateDecontaminated(obj);
// ==============================================================================

#ifndef CLANDESTINE_FORENSIC_DECONTAMINATOR_HPP
#define CLANDESTINE_FORENSIC_DECONTAMINATOR_HPP

#include <iostream>
#include <string>
#include <cstdint>
#include <typeinfo>

// Include BlackWidow Memory Framework
#include "BlackWidowMemoryFramework.hpp"

// ==============================================================================
// LEGACY NAMESPACE - Optional wrapper for legacy code compatibility
// ==============================================================================

namespace LegacyMainsClutter {
    
    // ==============================================================================
    // CLANDESTINE FORENSIC DECONTAMINATOR - Primary Decontamination Layer
    // ==============================================================================
    
    namespace ClandestineForensicDecontaminator {
        
        // ==============================================================================
        // DecontaminatorCore - Global Static Control Class
        // ALL allocations in your project should flow through this class
        // ==============================================================================
        
        class DecontaminatorCore : public BlackWidow::Overload::NamespaceAllocatorBase<DecontaminatorCore> {
        private:
            static inline uint64_t s_subsystem_calls = 0;
            static inline uint64_t s_allocations_tracked = 0;
            static inline bool s_verbose_logging = true;
            
            std::string component_name;
            
        public:
            // Constructor
            explicit DecontaminatorCore(const std::string& name = "UnnamedComponent") 
                : component_name(name) {
                s_subsystem_calls++;
                if (s_verbose_logging) {
                    std::cout << "[ClandestineDecontaminator] Initializing: " << component_name << std::endl;
                }
            }
            
            // Destructor
            ~DecontaminatorCore() {
                if (s_verbose_logging) {
                    std::cout << "[ClandestineDecontaminator] Shutting down: " << component_name << std::endl;
                }
            }
            
            // ==============================================================================
            // PRIMARY ALLOCATION INTERFACE - Use these for all memory operations
            // ==============================================================================
            
            /**
             * Allocate a single object of type T with decontamination tracking
             * @tparam T Type to allocate
             * @tparam Args Constructor argument types
             * @param args Constructor arguments
             * @return Pointer to allocated object
             */
            template<typename T, typename... Args>
            static T* AllocateDecontaminated(Args&&... args) {
                if (s_verbose_logging) {
                    std::cout << "[Decontaminator] Allocating type: " << typeid(T).name() << std::endl;
                }
                T* ptr = BlackWidow::IO::Binary::GlobalAccessHandler::Instance().AllocateGlobal<T>(std::forward<Args>(args)...);
                s_allocations_tracked++;
                return ptr;
            }
            
            /**
             * Deallocate a single object with decontamination tracking
             * @tparam T Type to deallocate
             * @param ptr Pointer to object
             */
            template<typename T>
            static void DeallocateDecontaminated(T* ptr) {
                if (ptr) {
                    if (s_verbose_logging) {
                        std::cout << "[Decontaminator] Deallocating type: " << typeid(T).name() << std::endl;
                    }
                    BlackWidow::IO::Binary::GlobalAccessHandler::Instance().DeallocateGlobal(ptr);
                }
            }
            
            /**
             * Allocate an array of objects with decontamination tracking
             * @tparam T Element type
             * @param count Number of elements
             * @return Pointer to array
             */
            template<typename T>
            static T* AllocateArrayDecontaminated(size_t count) {
                if (s_verbose_logging) {
                    std::cout << "[Decontaminator] Allocating array of " << count 
                              << " elements of type: " << typeid(T).name() << std::endl;
                }
                T* ptr = BlackWidow::IO::Binary::GlobalAccessHandler::Instance().AllocateArray<T>(count);
                s_allocations_tracked++;
                return ptr;
            }
            
            /**
             * Deallocate an array with decontamination tracking
             * @tparam T Element type
             * @param ptr Pointer to array
             * @param count Number of elements
             */
            template<typename T>
            static void DeallocateArrayDecontaminated(T* ptr, size_t count) {
                if (ptr) {
                    if (s_verbose_logging) {
                        std::cout << "[Decontaminator] Deallocating array of " << count 
                                  << " elements" << std::endl;
                    }
                    BlackWidow::IO::Binary::GlobalAccessHandler::Instance().DeallocateArray(ptr, count);
                }
            }
            
            // ==============================================================================
            // CONFIGURATION AND MONITORING
            // ==============================================================================
            
            /**
             * Enable or disable verbose logging
             */
            static void SetVerboseLogging(bool enabled) {
                s_verbose_logging = enabled;
            }
            
            /**
             * Log activity for this component
             */
            void LogActivity(const std::string& activity) const {
                if (s_verbose_logging) {
                    std::cout << "[" << component_name << "] " << activity << std::endl;
                }
            }
            
            /**
             * Get component name
             */
            const std::string& GetComponentName() const {
                return component_name;
            }
            
            /**
             * Print comprehensive decontaminator statistics
             */
            static void PrintDecontaminatorStats() {
                auto stats = BlackWidow::Core::Allocator::AtomicMemoryPool::GetGlobalStats();
                std::cout << "\n╔═══════════════════════════════════════════════════════════╗" << std::endl;
                std::cout << "║   Clandestine Forensic Decontaminator Statistics         ║" << std::endl;
                std::cout << "╚═══════════════════════════════════════════════════════════╝" << std::endl;
                std::cout << "Subsystem Invocations: " << s_subsystem_calls << std::endl;
                std::cout << "Tracked Allocations:   " << s_allocations_tracked << std::endl;
                std::cout << "\nBlackWidow Memory Pool Statistics:" << std::endl;
                std::cout << "  Total Allocations:   " << stats.total_allocations << std::endl;
                std::cout << "  Total Deallocations: " << stats.total_deallocations << std::endl;
                std::cout << "  Current Active:      " << stats.current_allocations << std::endl;
                std::cout << "  Peak Allocations:    " << stats.peak_allocations << std::endl;
                std::cout << "  Bytes Allocated:     " << stats.bytes_allocated << std::endl;
                std::cout << "  Bytes Deallocated:   " << stats.bytes_deallocated << std::endl;
                
                if (stats.current_allocations == 0) {
                    std::cout << "\n✓ No memory leaks detected!" << std::endl;
                } else {
                    std::cout << "\n⚠ WARNING: " << stats.current_allocations 
                              << " allocations not freed!" << std::endl;
                }
                std::cout << "═══════════════════════════════════════════════════════════" << std::endl;
            }
            
            /**
             * Get current statistics snapshot
             */
            static BlackWidow::Core::Allocator::AtomicMemoryPool::StatsSnapshot GetStats() {
                return BlackWidow::Core::Allocator::AtomicMemoryPool::GetGlobalStats();
            }
            
            /**
             * Reset statistics counters
             */
            static void ResetStats() {
                s_subsystem_calls = 0;
                s_allocations_tracked = 0;
            }
        };
        
        // ==============================================================================
        // DecontaminatedStringBuffer - String management with decontamination
        // ==============================================================================
        
        class DecontaminatedStringBuffer : public BlackWidow::Overload::NamespaceAllocatorBase<DecontaminatedStringBuffer> {
        private:
            std::string buffer;
            std::string buffer_name;
            
        public:
            explicit DecontaminatedStringBuffer(const std::string& name = "Buffer") 
                : buffer_name(name) {
                std::cout << "[DecontaminatedBuffer] Created: " << buffer_name << std::endl;
            }
            
            ~DecontaminatedStringBuffer() {
                std::cout << "[DecontaminatedBuffer] Destroyed: " << buffer_name 
                          << " (size: " << buffer.size() << ")" << std::endl;
            }
            
            void Append(const std::string& data) {
                buffer += data;
            }
            
            void Clear() {
                buffer.clear();
            }
            
            std::string Get() const {
                return buffer;
            }
            
            size_t Size() const {
                return buffer.size();
            }
            
            const char* CStr() const {
                return buffer.c_str();
            }
        };
        
        // ==============================================================================
        // DecontaminatedCompilerState - Compiler/interpreter state management
        // ==============================================================================
        
        class DecontaminatedCompilerState : public BlackWidow::Overload::NamespaceAllocatorBase<DecontaminatedCompilerState> {
        private:
            char look_ahead;
            std::string current_token;
            int line_number;
            bool error_state;
            
        public:
            DecontaminatedCompilerState() 
                : look_ahead('\0'), current_token(""), line_number(1), error_state(false) {
                std::cout << "[DecontaminatedCompiler] State initialized" << std::endl;
            }
            
            ~DecontaminatedCompilerState() {
                std::cout << "[DecontaminatedCompiler] State destroyed (processed " 
                          << line_number << " lines)" << std::endl;
            }
            
            // Accessors
            void SetLookAhead(char c) { look_ahead = c; }
            char GetLookAhead() const { return look_ahead; }
            
            void SetToken(const std::string& token) { current_token = token; }
            std::string GetToken() const { return current_token; }
            
            void IncrementLine() { line_number++; }
            int GetLineNumber() const { return line_number; }
            
            void SetError(bool error = true) { error_state = error; }
            bool HasError() const { return error_state; }
        };
        
        // ==============================================================================
        // RAII Helper - Automatic decontaminator core management
        // ==============================================================================
        
        class ScopedDecontaminator {
        private:
            DecontaminatorCore* core;
            
        public:
            explicit ScopedDecontaminator(const std::string& name = "ScopedOperation") {
                core = new DecontaminatorCore(name);
            }
            
            ~ScopedDecontaminator() {
                delete core;
            }
            
            // Delete copy/move operations
            ScopedDecontaminator(const ScopedDecontaminator&) = delete;
            ScopedDecontaminator& operator=(const ScopedDecontaminator&) = delete;
            ScopedDecontaminator(ScopedDecontaminator&&) = delete;
            ScopedDecontaminator& operator=(ScopedDecontaminator&&) = delete;
            
            void Log(const std::string& activity) {
                core->LogActivity(activity);
            }
        };
        
    } // namespace ClandestineForensicDecontaminator
    
} // namespace LegacyMainsClutter

// ==============================================================================
// CONVENIENCE ALIASES - Shorter names for common usage
// ==============================================================================

namespace ClandestineDecontaminator = LegacyMainsClutter::ClandestineForensicDecontaminator;
using DecontaminatorCore = LegacyMainsClutter::ClandestineForensicDecontaminator::DecontaminatorCore;

// ==============================================================================
// GLOBAL ALLOCATION MACROS - For C-style code integration
// ==============================================================================

#define DECONTAMINATED_ALLOC(Type, ...) \
    LegacyMainsClutter::ClandestineForensicDecontaminator::DecontaminatorCore::AllocateDecontaminated<Type>(__VA_ARGS__)

#define DECONTAMINATED_FREE(ptr) \
    LegacyMainsClutter::ClandestineForensicDecontaminator::DecontaminatorCore::DeallocateDecontaminated(ptr)

#define DECONTAMINATED_ALLOC_ARRAY(Type, count) \
    LegacyMainsClutter::ClandestineForensicDecontaminator::DecontaminatorCore::AllocateArrayDecontaminated<Type>(count)

#define DECONTAMINATED_FREE_ARRAY(ptr, count) \
    LegacyMainsClutter::ClandestineForensicDecontaminator::DecontaminatorCore::DeallocateArrayDecontaminated(ptr, count)

#define DECONTAMINATED_STATS() \
    LegacyMainsClutter::ClandestineForensicDecontaminator::DecontaminatorCore::PrintDecontaminatorStats()

// ==============================================================================
// USAGE EXAMPLES IN COMMENTS
// ==============================================================================

/*
 * Example 1: Basic allocation/deallocation
 * 
 *   struct MyData { int x; double y; };
 *   auto* data = DECONTAMINATED_ALLOC(MyData);
 *   data->x = 42;
 *   DECONTAMINATED_FREE(data);
 *
 * Example 2: Array allocation
 * 
 *   int* array = DECONTAMINATED_ALLOC_ARRAY(int, 100);
 *   for (int i = 0; i < 100; i++) array[i] = i;
 *   DECONTAMINATED_FREE_ARRAY(array, 100);
 *
 * Example 3: Using the core directly
 * 
 *   using namespace ClandestineDecontaminator;
 *   auto* core = new DecontaminatorCore("MyComponent");
 *   core->LogActivity("Doing work");
 *   delete core;
 *
 * Example 4: RAII scoped operations
 * 
 *   {
 *       ClandestineDecontaminator::ScopedDecontaminator scoped("DatabaseOp");
 *       scoped.Log("Connecting to database");
 *       // ... database work ...
 *   } // Automatic cleanup
 *
 * Example 5: Custom classes with inheritance
 * 
 *   class MyClass : public BlackWidow::Overload::NamespaceAllocatorBase<MyClass> {
 *       // Your class implementation
 *   };
 *   
 *   auto* obj = new MyClass();  // Automatically tracked
 *   delete obj;                  // Automatically logged
 */

#endif // CLANDESTINE_FORENSIC_DECONTAMINATOR_HPP
