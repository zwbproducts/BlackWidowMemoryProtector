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
// EXAMPLE 02: Array Allocation Patterns
// ============================================================================
// This example demonstrates array allocation and deallocation using the
// BlackWidow Memory Framework's tracking system.
//
// Compile: g++ -std=c++17 -I../include -o 02_array_allocations 02_array_allocations.cpp -pthread
// ============================================================================

#include "ClandestineForensicDecontaminator.hpp"
#include <iostream>
#include <cstring>

// Custom particle system for demonstration
struct Particle {
    float x, y, z;
    float vx, vy, vz;
    float lifetime;
    bool active;
    
    Particle() : x(0), y(0), z(0), vx(0), vy(0), vz(0), lifetime(1.0f), active(true) {}
    
    void Update(float dt) {
        if (!active) return;
        x += vx * dt;
        y += vy * dt;
        z += vz * dt;
        lifetime -= dt;
        if (lifetime <= 0) active = false;
    }
    
    void Print() const {
        std::cout << "  Particle[" << (active ? "ACTIVE" : "DEAD") 
                  << "] pos=(" << x << ", " << y << ", " << z 
                  << ") vel=(" << vx << ", " << vy << ", " << vz 
                  << ") life=" << lifetime << "\n";
    }
};

int main() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  EXAMPLE 02: Array Allocation Patterns                     ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    // ========================================================================
    // PATTERN 1: Primitive Array Allocation (int, float, etc.)
    // ========================================================================
    std::cout << "▶ PATTERN 1: Primitive Array (int buffer)\n";
    std::cout << "────────────────────────────────────────────\n";
    
    constexpr size_t BUFFER_SIZE = 100;
    int* intBuffer = DECONTAMINATED_ALLOC_ARRAY(int, BUFFER_SIZE);
    
    // Initialize buffer
    for (size_t i = 0; i < BUFFER_SIZE; ++i) {
        intBuffer[i] = static_cast<int>(i * i);
    }
    
    std::cout << "  First 10 values: ";
    for (size_t i = 0; i < 10; ++i) {
        std::cout << intBuffer[i] << " ";
    }
    std::cout << "\n";
    
    DECONTAMINATED_FREE_ARRAY(intBuffer, BUFFER_SIZE);
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 2: Object Array Allocation (Particle system)
    // ========================================================================
    std::cout << "▶ PATTERN 2: Object Array (Particle System)\n";
    std::cout << "──────────────────────────────────────────────\n";
    
    constexpr size_t PARTICLE_COUNT = 5;
    
    // Using the DecontaminatorCore directly for arrays
    using Core = ClandestineDecontaminator::DecontaminatorCore;
    
    Particle* particles = Core::AllocateArrayDecontaminated<Particle>(PARTICLE_COUNT);
    
    // Initialize particles
    for (size_t i = 0; i < PARTICLE_COUNT; ++i) {
        particles[i].x = static_cast<float>(i * 10);
        particles[i].vx = static_cast<float>(i);
        particles[i].vy = 9.8f;  // gravity
        particles[i].lifetime = 1.0f + static_cast<float>(i) * 0.5f;
    }
    
    std::cout << "  Initial state:\n";
    for (size_t i = 0; i < PARTICLE_COUNT; ++i) {
        particles[i].Print();
    }
    
    // Simulate update
    std::cout << "\n  After 0.5 second update:\n";
    for (size_t i = 0; i < PARTICLE_COUNT; ++i) {
        particles[i].Update(0.5f);
        particles[i].Print();
    }
    
    Core::DeallocateArrayDecontaminated(particles, PARTICLE_COUNT);
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 3: Using Global Access Handler for arrays
    // ========================================================================
    std::cout << "▶ PATTERN 3: GlobalAccessHandler Array\n";
    std::cout << "────────────────────────────────────────\n";
    
    constexpr size_t DOUBLE_ARRAY_SIZE = 10;
    
    double* mathBuffer = BlackWidow::IO::Binary::AllocateGlobalArray<double>(DOUBLE_ARRAY_SIZE);
    
    // Fill with mathematical values
    for (size_t i = 0; i < DOUBLE_ARRAY_SIZE; ++i) {
        mathBuffer[i] = static_cast<double>(i + 1) * 3.14159265359;
    }
    
    std::cout << "  Math buffer values (i * π):\n  ";
    for (size_t i = 0; i < DOUBLE_ARRAY_SIZE; ++i) {
        std::cout << mathBuffer[i] << " ";
    }
    std::cout << "\n";
    
    BlackWidow::IO::Binary::DeallocateGlobalArray(mathBuffer, DOUBLE_ARRAY_SIZE);
    
    std::cout << "\n";

    // ========================================================================
    // PATTERN 4: String/Character Buffer
    // ========================================================================
    std::cout << "▶ PATTERN 4: Character Buffer (C-string)\n";
    std::cout << "──────────────────────────────────────────\n";
    
    constexpr size_t STR_BUFFER_SIZE = 256;
    char* strBuffer = DECONTAMINATED_ALLOC_ARRAY(char, STR_BUFFER_SIZE);
    
    // Use the buffer
    std::strcpy(strBuffer, "BlackWidow Memory Framework - Decontaminated String Buffer");
    std::cout << "  Buffer contents: " << strBuffer << "\n";
    std::cout << "  String length: " << std::strlen(strBuffer) << " bytes\n";
    
    DECONTAMINATED_FREE_ARRAY(strBuffer, STR_BUFFER_SIZE);
    
    std::cout << "\n";

    // ========================================================================
    // Print final statistics
    // ========================================================================
    std::cout << "▶ FINAL STATISTICS\n";
    std::cout << "──────────────────\n";
    DECONTAMINATED_STATS();
    
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  Array example completed successfully! ✓                   ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";
    
    return 0;
}
