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
// EXAMPLE 05: Global Access Handler (I/O Binary Handler)
// ============================================================================
// This example demonstrates the GlobalAccessHandler singleton pattern for
// controlled global access to memory allocation and binary I/O operations.
//
// Compile: g++ -std=c++17 -I../include -o 05_global_access_handler 05_global_access_handler.cpp -pthread
// ============================================================================

#include "IOBinaryHandler.hpp"
#include "NamespaceAllocatorOverloads.hpp"
#include <iostream>
#include <sstream>
#include <cstring>

// Example data structures for binary I/O
struct ConfigData {
    int version;
    float gamma;
    int resolution_x;
    int resolution_y;
    bool fullscreen;
    char padding[3];  // Alignment padding
    
    void Print() const {
        std::cout << "  ConfigData {\n";
        std::cout << "    version: " << version << "\n";
        std::cout << "    gamma: " << gamma << "\n";
        std::cout << "    resolution: " << resolution_x << "x" << resolution_y << "\n";
        std::cout << "    fullscreen: " << (fullscreen ? "yes" : "no") << "\n";
        std::cout << "  }\n";
    }
};

struct PlayerSaveData {
    int player_id;
    int level;
    float health;
    float mana;
    int gold;
    float position[3];
    
    void Print() const {
        std::cout << "  PlayerSaveData {\n";
        std::cout << "    player_id: " << player_id << "\n";
        std::cout << "    level: " << level << "\n";
        std::cout << "    health: " << health << "\n";
        std::cout << "    mana: " << mana << "\n";
        std::cout << "    gold: " << gold << "\n";
        std::cout << "    position: (" << position[0] << ", " << position[1] << ", " << position[2] << ")\n";
        std::cout << "  }\n";
    }
};

int main() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  EXAMPLE 05: Global Access Handler (I/O Binary Handler)    ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    // Get reference to the singleton handler
    auto& handler = BlackWidow::IO::Binary::GlobalAccessHandler::Instance();

    // ========================================================================
    // PATTERN 1: Global Allocation via Handler
    // ========================================================================
    std::cout << "▶ PATTERN 1: Global Allocation via Handler\n";
    std::cout << "─────────────────────────────────────────────\n";
    
    // Allocate using handler directly
    auto* processor = handler.AllocateGlobal<BlackWidow::App::ComponentA::DataProcessor>(42, 3.14);
    processor->Process();
    handler.DeallocateGlobal(processor);
    
    // Allocate using convenience functions
    auto* handler2 = BlackWidow::IO::Binary::AllocateGlobal<BlackWidow::App::ComponentB::NetworkHandler>(1024);
    handler2->Send("Hello via GlobalAccessHandler!");
    BlackWidow::IO::Binary::DeallocateGlobal(handler2);
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 2: Array Allocation via Handler
    // ========================================================================
    std::cout << "▶ PATTERN 2: Array Allocation via Handler\n";
    std::cout << "────────────────────────────────────────────\n";
    
    // Allocate array of processors
    constexpr size_t PROC_COUNT = 3;
    auto* processors = BlackWidow::IO::Binary::AllocateGlobalArray<
        BlackWidow::App::ComponentA::DataProcessor>(PROC_COUNT);
    
    for (size_t i = 0; i < PROC_COUNT; ++i) {
        std::cout << "  Processing array element " << i << ":\n";
        processors[i].Process();
    }
    
    BlackWidow::IO::Binary::DeallocateGlobalArray(processors, PROC_COUNT);
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 3: Binary Serialization - Write
    // ========================================================================
    std::cout << "▶ PATTERN 3: Binary Serialization (Write/Read)\n";
    std::cout << "─────────────────────────────────────────────────\n";
    
    // Create config data
    ConfigData config;
    config.version = 2;
    config.gamma = 2.2f;
    config.resolution_x = 1920;
    config.resolution_y = 1080;
    config.fullscreen = true;
    
    std::cout << "  Original config:\n";
    config.Print();
    
    // Serialize to stringstream (simulating file I/O)
    std::stringstream ss(std::ios::binary | std::ios::in | std::ios::out);
    
    std::cout << "  Writing to binary stream...\n";
    bool write_ok = handler.WriteBinary(ss, config);
    std::cout << "  Write successful: " << (write_ok ? "yes" : "no") << "\n";
    
    // Reset stream position
    ss.seekg(0);
    
    // Read back into new struct
    ConfigData loaded_config;
    std::memset(&loaded_config, 0, sizeof(loaded_config));
    
    std::cout << "  Reading from binary stream...\n";
    bool read_ok = handler.ReadBinary(ss, loaded_config);
    std::cout << "  Read successful: " << (read_ok ? "yes" : "no") << "\n";
    
    std::cout << "  Loaded config:\n";
    loaded_config.Print();
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 4: Complex Data Serialization
    // ========================================================================
    std::cout << "▶ PATTERN 4: Complex Save Data Serialization\n";
    std::cout << "───────────────────────────────────────────────\n";
    
    PlayerSaveData save;
    save.player_id = 12345;
    save.level = 50;
    save.health = 850.5f;
    save.mana = 420.0f;
    save.gold = 999999;
    save.position[0] = 100.5f;
    save.position[1] = 64.0f;
    save.position[2] = -200.25f;
    
    std::cout << "  Original save data:\n";
    save.Print();
    
    std::stringstream save_stream(std::ios::binary | std::ios::in | std::ios::out);
    
    handler.WriteBinary(save_stream, save);
    save_stream.seekg(0);
    
    PlayerSaveData loaded_save;
    handler.ReadBinary(save_stream, loaded_save);
    
    std::cout << "  Loaded save data:\n";
    loaded_save.Print();
    
    // Verify integrity
    bool data_matches = (save.player_id == loaded_save.player_id &&
                         save.level == loaded_save.level &&
                         save.gold == loaded_save.gold);
    std::cout << "  Data integrity verified: " << (data_matches ? "✓ PASS" : "✗ FAIL") << "\n";
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 5: Mixed allocation with handler statistics
    // ========================================================================
    std::cout << "▶ PATTERN 5: Mixed Allocations with Statistics\n";
    std::cout << "─────────────────────────────────────────────────\n";
    
    // Allocate several objects
    auto* obj1 = BlackWidow::IO::Binary::AllocateGlobal<BlackWidow::App::ComponentA::DataProcessor>(1, 1.0);
    auto* obj2 = BlackWidow::IO::Binary::AllocateGlobal<BlackWidow::App::ComponentA::DataProcessor>(2, 2.0);
    auto* obj3 = BlackWidow::IO::Binary::AllocateGlobal<BlackWidow::App::ComponentB::NetworkHandler>(256);
    
    obj1->Process();
    obj2->Process();
    obj3->Send("Statistics test message");
    
    // Deallocate in different order
    BlackWidow::IO::Binary::DeallocateGlobal(obj2);
    BlackWidow::IO::Binary::DeallocateGlobal(obj1);
    BlackWidow::IO::Binary::DeallocateGlobal(obj3);
    
    std::cout << "\n";

    // ========================================================================
    // Print final statistics
    // ========================================================================
    std::cout << "▶ GLOBAL STATISTICS (via Handler)\n";
    std::cout << "──────────────────────────────────\n";
    BlackWidow::IO::Binary::PrintGlobalStatistics();
    
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  Global access handler example completed successfully! ✓   ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";
    
    return 0;
}
