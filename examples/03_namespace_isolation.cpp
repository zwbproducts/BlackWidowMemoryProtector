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
// EXAMPLE 03: Namespace-Isolated Allocation (NamespaceAllocatorBase)
// ============================================================================
// This example demonstrates how to create classes with namespace-isolated
// memory allocation using the NamespaceAllocatorBase CRTP pattern.
//
// Compile: g++ -std=c++17 -I../include -o 03_namespace_isolation 03_namespace_isolation.cpp -pthread
// ============================================================================

#include "MemoryPoolCore.hpp"
#include "SafeAllocator.hpp"
#include "NamespaceAllocatorOverloads.hpp"
#include <iostream>
#include <vector>
#include <memory>

// ============================================================================
// Custom namespace-isolated classes using CRTP pattern
// ============================================================================

namespace MyGame::Physics {

    // Physics component with isolated allocation
    class RigidBody : public BlackWidow::Overload::NamespaceAllocatorBase<RigidBody> {
    private:
        float mass_;
        float velocity_x_, velocity_y_, velocity_z_;
        bool is_kinematic_;
        
    public:
        RigidBody(float mass = 1.0f, bool kinematic = false)
            : mass_(mass), velocity_x_(0), velocity_y_(0), velocity_z_(0), is_kinematic_(kinematic) {
            std::cout << "[Physics::RigidBody] Created with mass=" << mass_ << "\n";
        }
        
        ~RigidBody() {
            std::cout << "[Physics::RigidBody] Destroyed\n";
        }
        
        void ApplyForce(float fx, float fy, float fz) {
            if (!is_kinematic_) {
                velocity_x_ += fx / mass_;
                velocity_y_ += fy / mass_;
                velocity_z_ += fz / mass_;
                std::cout << "[Physics::RigidBody] New velocity: (" 
                          << velocity_x_ << ", " << velocity_y_ << ", " << velocity_z_ << ")\n";
            }
        }
        
        void PrintState() const {
            std::cout << "  RigidBody[mass=" << mass_ << ", kinematic=" << is_kinematic_
                      << ", vel=(" << velocity_x_ << ", " << velocity_y_ << ", " << velocity_z_ << ")]\n";
        }
    };

} // namespace MyGame::Physics

namespace MyGame::Audio {

    // Audio component with isolated allocation
    class SoundEmitter : public BlackWidow::Overload::NamespaceAllocatorBase<SoundEmitter> {
    private:
        std::string sound_name_;
        float volume_;
        bool is_playing_;
        
    public:
        SoundEmitter(const std::string& name, float volume = 1.0f)
            : sound_name_(name), volume_(volume), is_playing_(false) {
            std::cout << "[Audio::SoundEmitter] Created: " << sound_name_ << "\n";
        }
        
        ~SoundEmitter() {
            std::cout << "[Audio::SoundEmitter] Destroyed: " << sound_name_ << "\n";
        }
        
        void Play() {
            is_playing_ = true;
            std::cout << "[Audio::SoundEmitter] Playing: " << sound_name_ << " at volume " << volume_ << "\n";
        }
        
        void Stop() {
            is_playing_ = false;
            std::cout << "[Audio::SoundEmitter] Stopped: " << sound_name_ << "\n";
        }
        
        void PrintState() const {
            std::cout << "  SoundEmitter[name=\"" << sound_name_ << "\", vol=" << volume_ 
                      << ", playing=" << (is_playing_ ? "yes" : "no") << "]\n";
        }
    };

} // namespace MyGame::Audio

namespace MyGame::Rendering {

    // Rendering component with isolated allocation  
    class Mesh : public BlackWidow::Overload::NamespaceAllocatorBase<Mesh> {
    private:
        std::string mesh_name_;
        size_t vertex_count_;
        size_t triangle_count_;
        
    public:
        Mesh(const std::string& name, size_t vertices, size_t triangles)
            : mesh_name_(name), vertex_count_(vertices), triangle_count_(triangles) {
            std::cout << "[Rendering::Mesh] Created: " << mesh_name_ 
                      << " (" << vertex_count_ << " verts, " << triangle_count_ << " tris)\n";
        }
        
        ~Mesh() {
            std::cout << "[Rendering::Mesh] Destroyed: " << mesh_name_ << "\n";
        }
        
        void Render() const {
            std::cout << "[Rendering::Mesh] Rendering " << mesh_name_ << "\n";
        }
        
        void PrintState() const {
            std::cout << "  Mesh[name=\"" << mesh_name_ << "\", verts=" << vertex_count_ 
                      << ", tris=" << triangle_count_ << "]\n";
        }
    };

} // namespace MyGame::Rendering

int main() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  EXAMPLE 03: Namespace-Isolated Allocation                 ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    // ========================================================================
    // Demonstrate Physics namespace allocations
    // ========================================================================
    std::cout << "▶ Physics Namespace Allocations\n";
    std::cout << "──────────────────────────────────\n";
    
    auto* body1 = new MyGame::Physics::RigidBody(10.0f);
    auto* body2 = new MyGame::Physics::RigidBody(5.0f, true);  // kinematic
    
    body1->ApplyForce(100.0f, 0.0f, 50.0f);
    body2->ApplyForce(100.0f, 0.0f, 50.0f);  // ignored - kinematic
    
    body1->PrintState();
    body2->PrintState();
    
    delete body1;
    delete body2;
    
    std::cout << "\n";

    // ========================================================================
    // Demonstrate Audio namespace allocations
    // ========================================================================
    std::cout << "▶ Audio Namespace Allocations\n";
    std::cout << "────────────────────────────────\n";
    
    auto* bgMusic = new MyGame::Audio::SoundEmitter("background_music.ogg", 0.7f);
    auto* sfx = new MyGame::Audio::SoundEmitter("explosion.wav", 1.0f);
    
    bgMusic->Play();
    sfx->Play();
    sfx->Stop();
    
    bgMusic->PrintState();
    sfx->PrintState();
    
    delete bgMusic;
    delete sfx;
    
    std::cout << "\n";

    // ========================================================================
    // Demonstrate Rendering namespace allocations
    // ========================================================================
    std::cout << "▶ Rendering Namespace Allocations\n";
    std::cout << "────────────────────────────────────\n";
    
    auto* playerMesh = new MyGame::Rendering::Mesh("player_model", 1024, 512);
    auto* terrainMesh = new MyGame::Rendering::Mesh("terrain_chunk", 4096, 2048);
    
    playerMesh->Render();
    terrainMesh->Render();
    
    playerMesh->PrintState();
    terrainMesh->PrintState();
    
    delete playerMesh;
    delete terrainMesh;
    
    std::cout << "\n";

    // ========================================================================
    // Demonstrate array allocation of namespace-isolated objects
    // ========================================================================
    std::cout << "▶ Array of Namespace-Isolated Objects\n";
    std::cout << "────────────────────────────────────────\n";
    
    auto* bodies = new MyGame::Physics::RigidBody[3];
    
    bodies[0].ApplyForce(10, 0, 0);
    bodies[1].ApplyForce(0, 10, 0);
    bodies[2].ApplyForce(0, 0, 10);
    
    for (int i = 0; i < 3; ++i) {
        std::cout << "  Body " << i << ": ";
        bodies[i].PrintState();
    }
    
    delete[] bodies;
    
    std::cout << "\n";

    // ========================================================================
    // Print final statistics
    // ========================================================================
    std::cout << "▶ GLOBAL MEMORY STATISTICS\n";
    std::cout << "────────────────────────────\n";
    BlackWidow::Core::Allocator::AtomicMemoryPool::PrintGlobalStats();
    
    std::cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  Namespace isolation example completed successfully! ✓     ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════╝\n\n";
    
    return 0;
}
