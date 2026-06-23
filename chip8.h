#ifndef CHIP8_H
#define CHIP8_H

#include <cstdint>
#include <cstring>
#include <chrono>
#include <random>
#include <iostream>
#include <fstream>

class Chip8 {
public:
    // ============================================
    // EXERCISE 1: Complete the class members
    // ============================================
    // TODO: Add these member variables:
    // - uint8_t registers[16] - 16 general purpose registers (V0-VF)
    // - uint8_t memory[4096] - 4K bytes of memory
    // - uint16_t index - Index register
    // - uint16_t pc - Program counter
    // - uint16_t stack[16] - 16-level stack
    // - uint8_t sp - Stack pointer
    // - uint8_t delayTimer - Delay timer
    // - uint8_t soundTimer - Sound timer
    // - uint8_t keypad[16] - 16 input keys
    // - uint32_t video[64 * 32] - Display buffer (0x00000000 = off, 0xFFFFFFFF = on)
    // - uint16_t opcode - Current opcode
    
    uint8_t registers[16]{};
    uint8_t memory[4096]{};
    uint16_t index{};
    uint16_t pc{};
    uint16_t stack[16]{};
    uint8_t sp{};
    uint8_t delayTimer{};
    uint8_t soundTimer{};
    uint8_t keypad[16]{};
    uint32_t video[64 * 32]{};
    uint16_t opcode{};
    
    // ============================================
    // Random number generator
    // ============================================
    std::default_random_engine randGen;
    std::uniform_int_distribution<uint8_t> randByte;
    
    // ============================================
    // Constants
    // ============================================
    static const unsigned int START_ADDRESS = 0x200;
    static const unsigned int FONTSET_START_ADDRESS = 0x50;
    static const unsigned int FONTSET_SIZE = 80;
    static const unsigned int VIDEO_WIDTH = 64;
    static const unsigned int VIDEO_HEIGHT = 32;
    
    // ============================================
    // Function pointer type for opcodes
    // ============================================
    typedef void (Chip8::*OpcodeFunc)();
    
    // Function pointer tables
    OpcodeFunc table[0xF + 1]{};
    OpcodeFunc table0[0xE + 1]{};
    OpcodeFunc table8[0xE + 1]{};
    OpcodeFunc tableE[0xE + 1]{};
    OpcodeFunc tableF[0x65 + 1]{};
    
    // ============================================
    // Constructor and main methods
    // ============================================
    Chip8();
    void LoadROM(const char* filename);
    void Cycle();
    void InitializeTables();
    
    // ============================================
    // Helper functions for decoding opcodes
    // ============================================
    uint8_t GetX() { return (opcode & 0x0F00u) >> 8u; }
    uint8_t GetY() { return (opcode & 0x00F0u) >> 4u; }
    uint8_t GetN() { return opcode & 0x000Fu; }
    uint8_t GetNN() { return opcode & 0x00FFu; }
    uint16_t GetNNN() { return opcode & 0x0FFFu; }
    
    // ============================================
    // EXERCISE 4-13: Opcode implementations
    // ============================================
    void OP_00E0();  // CLS - Clear display
    void OP_00EE();  // RET - Return from subroutine
    void OP_1nnn();  // JP addr - Jump to address
    void OP_2nnn();  // CALL addr - Call subroutine
    void OP_3xkk();  // SE Vx, byte - Skip if Vx == kk
    void OP_4xkk();  // SNE Vx, byte - Skip if Vx != kk
    void OP_5xy0();  // SE Vx, Vy - Skip if Vx == Vy
    void OP_6xkk();  // LD Vx, byte - Set Vx = kk
    void OP_7xkk();  // ADD Vx, byte - Set Vx = Vx + kk
    void OP_8xy0();  // LD Vx, Vy - Set Vx = Vy
    void OP_8xy1();  // OR Vx, Vy - Set Vx = Vx OR Vy
    void OP_8xy2();  // AND Vx, Vy - Set Vx = Vx AND Vy
    void OP_8xy3();  // XOR Vx, Vy - Set Vx = Vx XOR Vy
    void OP_8xy4();  // ADD Vx, Vy - Set Vx = Vx + Vy, VF = carry
    void OP_8xy5();  // SUB Vx, Vy - Set Vx = Vx - Vy, VF = NOT borrow
    void OP_8xy6();  // SHR Vx - Set Vx = Vx >> 1, VF = LSB
    void OP_8xy7();  // SUBN Vx, Vy - Set Vx = Vy - Vx, VF = NOT borrow
    void OP_8xyE();  // SHL Vx - Set Vx = Vx << 1, VF = MSB
    void OP_9xy0();  // SNE Vx, Vy - Skip if Vx != Vy
    void OP_Annn();  // LD I, addr - Set I = nnn
    void OP_Bnnn();  // JP V0, addr - Jump to V0 + nnn
    void OP_Cxkk();  // RND Vx, byte - Set Vx = random byte AND kk
    void OP_Dxyn();  // DRW Vx, Vy, n - Draw sprite
    void OP_Ex9E();  // SKP Vx - Skip if key Vx is pressed
    void OP_ExA1();  // SKNP Vx - Skip if key Vx is not pressed
    void OP_Fx07();  // LD Vx, DT - Get delay timer
    void OP_Fx0A();  // LD Vx, K - Wait for key press
    void OP_Fx15();  // LD DT, Vx - Set delay timer
    void OP_Fx18();  // LD ST, Vx - Set sound timer
    void OP_Fx1E();  // ADD I, Vx - Set I = I + Vx
    void OP_Fx29();  // LD F, Vx - Set I = font sprite address
    void OP_Fx33();  // LD B, Vx - Store BCD of Vx
    void OP_Fx55();  // LD [I], Vx - Store V0-Vx to memory
    void OP_Fx65();  // LD Vx, [I] - Load V0-Vx from memory
    void OP_NULL();  // Invalid opcode handler
};

#endif // CHIP8_H
