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
// EXAMPLE 01: Basic Allocation Patterns
// ============================================================================
// This example demonstrates the fundamental allocation patterns of the
// BlackWidow Memory Framework's Clandestine Forensic Decontaminator.
//
// Compile: g++ -std=c++17 -I../include -o 01_basic_allocation 01_basic_allocation.cpp -pthread
// ============================================================================

#include "ClandestineForensicDecontaminator.hpp"
#include <iostream>

// Custom data structure for demonstration
struct GameEntity {
    int id;
    float x, y, z;
    std::string name;
    
    GameEntity(int _id, const std::string& _name, float _x = 0, float _y = 0, float _z = 0)
        : id(_id), x(_x), y(_y), z(_z), name(_name) {
        std::cout << "[GameEntity] Created: " << name << " (ID: " << id << ")\n";
    }
    
    ~GameEntity() {
        std::cout << "[GameEntity] Destroyed: " << name << "\n";
    }
    
    void Move(float dx, float dy, float dz) {
        x += dx; y += dy; z += dz;
        std::cout << "[GameEntity] " << name << " moved to (" << x << ", " << y << ", " << z << ")\n";
    }
};

int main() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  EXAMPLE 01: Basic Allocation Patterns                     ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    // ========================================================================
    // PATTERN 1: Using DECONTAMINATED_ALLOC macro
    // ========================================================================
    std::cout << "▶ PATTERN 1: DECONTAMINATED_ALLOC Macro\n";
    std::cout << "─────────────────────────────────────────\n";
    
    // Allocate single object with constructor arguments
    auto* player = DECONTAMINATED_ALLOC(GameEntity, 1, "Player", 0.0f, 10.0f, 0.0f);
    player->Move(5.0f, 0.0f, 3.0f);
    
    // Clean deallocation
    DECONTAMINATED_FREE(player);
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 2: Using DecontaminatorCore directly
    // ========================================================================
    std::cout << "▶ PATTERN 2: DecontaminatorCore Direct Usage\n";
    std::cout << "──────────────────────────────────────────────\n";
    
    using Core = LegacyMainsClutter::ClandestineForensicDecontaminator::DecontaminatorCore;
    
    auto* enemy = Core::AllocateDecontaminated<GameEntity>(2, "Enemy", 100.0f, 0.0f, 100.0f);
    enemy->Move(-10.0f, 0.0f, -10.0f);
    Core::DeallocateDecontaminated(enemy);
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 3: Using namespace alias
    // ========================================================================
    std::cout << "▶ PATTERN 3: Namespace Alias (ClandestineDecontaminator)\n";
    std::cout << "──────────────────────────────────────────────────────────\n";
    
    // Using the convenience alias
    namespace CD = ClandestineDecontaminator;
    
    auto* npc = CD::DecontaminatorCore::AllocateDecontaminated<GameEntity>(3, "NPC", 50.0f, 0.0f, 50.0f);
    npc->Move(1.0f, 0.0f, 1.0f);
    CD::DecontaminatorCore::DeallocateDecontaminated(npc);
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 4: RAII-based Scoped Decontaminator
    // ========================================================================
    std::cout << "▶ PATTERN 4: RAII Scoped Decontaminator\n";
    std::cout << "─────────────────────────────────────────\n";
    
    {
        ClandestineDecontaminator::ScopedDecontaminator scope("GameLoop");
        scope.Log("Initializing game entities...");
        
        auto* item = DECONTAMINATED_ALLOC(GameEntity, 4, "HealthPotion", 25.0f, 5.0f, 25.0f);
        scope.Log("Item spawned at location");
        
        DECONTAMINATED_FREE(item);
        scope.Log("Item collected and removed");
        
        // ScopedDecontaminator automatically cleans up here
    }
    
    std::cout << "\n";

    // ========================================================================
    // Print final statistics
    // ========================================================================
    std::cout << "▶ FINAL STATISTICS\n";
    std::cout << "──────────────────\n";
    DECONTAMINATED_STATS();
    
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  Example completed successfully! ✓                         ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";
    
    return 0;
}
