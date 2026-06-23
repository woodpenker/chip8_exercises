# CHIP-8 Emulator Development Learning Plan

## Overview
This plan provides a structured approach to building a CHIP-8 emulator, with 14 progressive exercises. Each exercise includes:
- Learning objective
- Code snippet to complete
- Test cases for verification
- Expected behavior

## Prerequisites
- C++ compiler (g++ or similar)
- Basic understanding of C++ classes and bitwise operations
- No external libraries needed for core exercises (display/input can be added later)

---

## Phase 1: Foundation (Exercises 1-3)

### Exercise 1: Create the CHIP-8 Class Structure
**Objective:** Understand the CHIP-8 architecture and create the basic data structures.

**What to implement:**
```cpp
// chip8.h
#include <cstdint>
#include <cstring>
#include <chrono>
#include <random>

class Chip8 {
public:
    // TODO: Add the following member variables:
    // - 16 8-bit registers (V0-VF)
    // - 4K bytes of memory
    // - 16-bit index register
    // - 16-bit program counter
    // - 16-level stack
    // - 8-bit stack pointer
    // - 8-bit delay timer
    // - 8-bit sound timer
    // - 16 input keys
    // - 64x32 display buffer (use uint32_t for pixels)
    // - Current opcode
    
    Chip8();
    void LoadROM(const char* filename);
    void Cycle();
    
private:
    // Random number generator
    std::default_random_engine randGen;
    std::uniform_int_distribution<uint8_t> randByte;
};
```

**Test Case:**
```cpp
// test_exercise1.cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    
    // Verify initial state
    assert(chip8.pc == 0x200);  // Program counter starts at 0x200
    
    std::cout << "Exercise 1: PASSED" << std::endl;
    return 0;
}
```

---

### Exercise 2: Initialize System and Load Fonts
**Objective:** Initialize all CHIP-8 components and load the built-in fontset.

**What to implement:**
```cpp
// chip8.cpp - Constructor and font loading

const unsigned int FONTSET_SIZE = 80;
const unsigned int FONTSET_START_ADDRESS = 0x50;

uint8_t fontset[FONTSET_SIZE] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

Chip8::Chip8()
    : randGen(std::chrono::system_clock::now().time_since_epoch().count())
{
    // TODO: Initialize PC to 0x200
    // TODO: Initialize other registers to 0
    // TODO: Load fontset into memory starting at 0x50
    // TODO: Initialize random byte distribution (0-255)
}

void Chip8::LoadROM(const char* filename) {
    // TODO: Open file in binary mode
    // TODO: Read file contents into memory starting at 0x200
    // TODO: Handle file errors
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    
    // Verify fonts are loaded at 0x50
    // Character '0' should be: 0xF0, 0x90, 0x90, 0x90, 0xF0
    assert(chip8.memory[0x50] == 0xF0);
    assert(chip8.memory[0x51] == 0x90);
    assert(chip8.memory[0x52] == 0x90);
    assert(chip8.memory[0x53] == 0x90);
    assert(chip8.memory[0x54] == 0xF0);
    
    // Verify memory is cleared (except fonts)
    assert(chip8.memory[0x200] == 0);
    
    std::cout << "Exercise 2: PASSED" << std::endl;
    return 0;
}
```

---

### Exercise 3: Implement the Fetch-Decode-Execute Cycle
**Objective:** Understand the core CPU cycle and implement opcode fetching.

**What to implement:**
```cpp
// chip8.cpp - Main cycle function

void Chip8::Cycle() {
    // TODO: Fetch opcode
    // Opcode is 2 bytes, stored at memory[pc] and memory[pc+1]
    // Combine them: opcode = memory[pc] << 8 | memory[pc+1]
    
    // TODO: Increment program counter by 2 (before execution)
    
    // TODO: Decode and execute opcode (we'll implement this in later exercises)
    // For now, just print the opcode for debugging
    
    // TODO: Update timers
    // If delayTimer > 0, decrement it
    // If soundTimer > 0, decrement it and print "BEEP!" if it reaches 1
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    
    // Store a test opcode at 0x200
    chip8.memory[0x200] = 0xA2;  // First byte
    chip8.memory[0x201] = 0xF0;  // Second byte
    
    // Run one cycle
    chip8.Cycle();
    
    // After cycle, PC should be 0x202
    assert(chip8.pc == 0x202);
    
    std::cout << "Exercise 3: PASSED" << std::endl;
    return 0;
}
```

---

## Phase 2: Basic Opcodes (Exercises 4-6)

### Exercise 4: Implement CLS (Clear Screen) and RET (Return)
**Objective:** Implement the simplest opcodes and understand function pointer tables.

**What to implement:**
```cpp
// chip8.h - Add function pointer table declarations

// Function pointer type for opcodes
typedef void (Chip8::*OpcodeFunc)();

// TODO: Create function pointer arrays
OpcodeFunc table[0xF + 1];          // Main table (first nibble)
OpcodeFunc table0[0xE + 1];         // 0x0___ opcodes
OpcodeFunc table8[0xE + 1];         // 0x8___ opcodes
OpcodeFunc tableE[0xE + 1];         // 0xE___ opcodes
OpcodeFunc tableF[0x65 + 1];        // 0xF___ opcodes

void InitializeTables();

// Opcode implementations
void OP_00E0();  // CLS - Clear display
void OP_00EE();  // RET - Return from subroutine
void OP_NULL();  // Invalid opcode handler

// Helper functions for decoding
uint8_t GetX();   // Get X from opcode (bits 8-11)
uint8_t GetY();   // Get Y from opcode (bits 4-7)
uint8_t GetN();   // Get N from opcode (bits 0-3)
uint8_t GetNN();  // Get NN from opcode (bits 0-7)
uint16_t GetNNN();// Get NNN from opcode (bits 0-11)
```

```cpp
// chip8.cpp - Implement table initialization and basic opcodes

void Chip8::InitializeTables() {
    // TODO: Initialize all table entries to OP_NULL
    
    // TODO: Set table[0x0] to point to table0
    
    // TODO: Set specific opcodes:
    // table0[0xE0] = &Chip8::OP_00E0;  // CLS
    // table0[0xEE] = &Chip8::OP_00EE;  // RET
}

void Chip8::OP_00E0() {
    // TODO: Clear the entire video buffer to 0
    // Hint: Use memset(video, 0, sizeof(video));
}

void Chip8::OP_00EE() {
    // TODO: Return from subroutine
    // 1. Decrement stack pointer
    // 2. Set PC to stack[sp]
}

void Chip8::OP_NULL() {
    // Do nothing - handles invalid opcodes
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test CLS opcode (0x00E0)
    chip8.pc = 0x200;
    chip8.memory[0x200] = 0x00;
    chip8.memory[0x201] = 0xE0;
    
    // Set some pixels to verify they get cleared
    chip8.video[0] = 0xFFFFFFFF;
    chip8.video[100] = 0xFFFFFFFF;
    
    chip8.Cycle();
    
    assert(chip8.video[0] == 0);
    assert(chip8.video[100] == 0);
    assert(chip8.pc == 0x202);
    
    // Test RET opcode (0x00EE)
    chip8.pc = 0x204;
    chip8.memory[0x204] = 0x00;
    chip8.memory[0x205] = 0xEE;
    chip8.sp = 1;
    chip8.stack[0] = 0x300;
    
    chip8.Cycle();
    
    assert(chip8.pc == 0x300);
    assert(chip8.sp == 0);
    
    std::cout << "Exercise 4: PASSED" << std::endl;
    return 0;
}
```

---

### Exercise 5: Implement Jump and Call
**Objective:** Implement control flow opcodes and understand the stack.

**What to implement:**
```cpp
// chip8.h - Add declarations
void OP_1nnn();  // JP addr - Jump to address
void OP_2nnn();  // CALL addr - Call subroutine
void OP_3xkk();  // SE Vx, byte - Skip if Vx == kk
void OP_4xkk();  // SNE Vx, byte - Skip if Vx != kk
```

```cpp
// chip8.cpp

void Chip8::OP_1nnn() {
    // TODO: Jump to address NNN
    // Set PC = NNN (don't increment by 2 since we already did)
    uint16_t address = GetNNN();
    pc = address;
}

void Chip8::OP_2nnn() {
    // TODO: Call subroutine at NNN
    // 1. Push current PC onto stack
    // 2. Increment stack pointer
    // 3. Set PC to NNN
    uint16_t address = GetNNN();
    stack[sp] = pc;
    ++sp;
    pc = address;
}

void Chip8::OP_3xkk() {
    // TODO: Skip next instruction if Vx == kk
    // If equal, increment PC by 2 (in addition to the +2 already done)
    uint8_t Vx = GetX();
    uint8_t byte = GetNN();
    
    if (registers[Vx] == byte) {
        pc += 2;
    }
}

void Chip8::OP_4xkk() {
    // TODO: Skip next instruction if Vx != kk
    // If not equal, increment PC by 2
    uint8_t Vx = GetX();
    uint8_t byte = GetNN();
    
    if (registers[Vx] != byte) {
        pc += 2;
    }
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test JP (0x1nnn)
    chip8.pc = 0x200;
    chip8.memory[0x200] = 0x13;  // Jump to 0x300
    chip8.memory[0x201] = 0x00;
    
    chip8.Cycle();
    assert(chip8.pc == 0x300);
    
    // Test CALL (0x2nnn)
    chip8.pc = 0x202;
    chip8.memory[0x202] = 0x24;  // Call 0x400
    chip8.memory[0x203] = 0x00;
    chip8.sp = 0;
    
    chip8.Cycle();
    assert(chip8.pc == 0x400);
    assert(chip8.sp == 1);
    assert(chip8.stack[0] == 0x204);  // Return address (0x202 + 2)
    
    // Test SE (0x3xkk) - should skip
    chip8.pc = 0x200;
    chip8.registers[0x5] = 0x42;
    chip8.memory[0x200] = 0x35;  // Skip if V5 == 0x42
    chip8.memory[0x201] = 0x42;
    
    chip8.Cycle();
    assert(chip8.pc == 0x204);  // Skipped next instruction
    
    // Test SNE (0x4xkk) - should skip
    chip8.pc = 0x200;
    chip8.registers[0x5] = 0x42;
    chip8.memory[0x200] = 0x45;  // Skip if V5 != 0x43
    chip8.memory[0x201] = 0x43;
    
    chip8.Cycle();
    assert(chip8.pc == 0x204);  // Skipped next instruction
    
    std::cout << "Exercise 5: PASSED" << std::endl;
    return 0;
}
```

---

### Exercise 6: Implement Load and Add Opcodes
**Objective:** Implement basic register operations.

**What to implement:**
```cpp
// chip8.h - Add declarations
void OP_6xkk();  // LD Vx, byte - Set Vx = kk
void OP_7xkk();  // ADD Vx, byte - Set Vx = Vx + kk
void OP_5xy0();  // SE Vx, Vy - Skip if Vx == Vy
void OP_9xy0();  // SNE Vx, Vy - Skip if Vx != Vy
```

```cpp
// chip8.cpp

void Chip8::OP_6xkk() {
    // TODO: Load immediate value into register
    // Set Vx = kk
    uint8_t Vx = GetX();
    uint8_t byte = GetNN();
    registers[Vx] = byte;
}

void Chip8::OP_7xkk() {
    // TODO: Add immediate value to register
    // Set Vx = Vx + kk (no carry flag affected)
    uint8_t Vx = GetX();
    uint8_t byte = GetNN();
    registers[Vx] += byte;
}

void Chip8::OP_5xy0() {
    // TODO: Skip if Vx == Vy
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    
    if (registers[Vx] == registers[Vy]) {
        pc += 2;
    }
}

void Chip8::OP_9xy0() {
    // TODO: Skip if Vx != Vy
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    
    if (registers[Vx] != registers[Vy]) {
        pc += 2;
    }
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test LD (0x6xkk)
    chip8.pc = 0x200;
    chip8.memory[0x200] = 0x65;  // Load 0x42 into V5
    chip8.memory[0x201] = 0x42;
    
    chip8.Cycle();
    assert(chip8.registers[0x5] == 0x42);
    assert(chip8.pc == 0x202);
    
    // Test ADD (0x7xkk)
    chip8.pc = 0x202;
    chip8.registers[0x5] = 0x10;
    chip8.memory[0x202] = 0x75;  // Add 0x05 to V5
    chip8.memory[0x203] = 0x05;
    
    chip8.Cycle();
    assert(chip8.registers[0x5] == 0x15);
    
    // Test ADD overflow (wraps around)
    chip8.pc = 0x204;
    chip8.registers[0x5] = 0xFF;
    chip8.memory[0x204] = 0x75;  // Add 0x01 to V5 (should wrap to 0x00)
    chip8.memory[0x205] = 0x01;
    
    chip8.Cycle();
    assert(chip8.registers[0x5] == 0x00);  // Wrapped around
    
    // Test SE Vx, Vy (0x5xy0)
    chip8.pc = 0x206;
    chip8.registers[0x1] = 0x42;
    chip8.registers[0x2] = 0x42;
    chip8.memory[0x206] = 0x51;  // Skip if V1 == V2
    chip8.memory[0x207] = 0x20;
    
    chip8.Cycle();
    assert(chip8.pc == 0x20A);  // Skipped
    
    std::cout << "Exercise 6: PASSED" << std::endl;
    return 0;
}
```

---

## Phase 3: Arithmetic & Logic (Exercises 7-8)

### Exercise 7: Implement Arithmetic with Carry/Borrow
**Objective:** Understand how carry and borrow flags work in the VF register.

**What to implement:**
```cpp
// chip8.h - Add declarations
void OP_8xy0();  // LD Vx, Vy - Set Vx = Vy
void OP_8xy1();  // OR Vx, Vy - Set Vx = Vx OR Vy
void OP_8xy2();  // AND Vx, Vy - Set Vx = Vx AND Vy
void OP_8xy3();  // XOR Vx, Vy - Set Vx = Vx XOR Vy
void OP_8xy4();  // ADD Vx, Vy - Set Vx = Vx + Vy, VF = carry
void OP_8xy5();  // SUB Vx, Vy - Set Vx = Vx - Vy, VF = NOT borrow
void OP_8xy7();  // SUBN Vx, Vy - Set Vx = Vy - Vx, VF = NOT borrow
void OP_8xy6();  // SHR Vx - Set Vx = Vx >> 1, VF = LSB
void OP_8xyE();  // SHL Vx - Set Vx = Vx << 1, VF = MSB
```

```cpp
// chip8.cpp

void Chip8::OP_8xy0() {
    // TODO: Set Vx = Vy
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    registers[Vx] = registers[Vy];
}

void Chip8::OP_8xy1() {
    // TODO: Set Vx = Vx OR Vy
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    registers[Vx] |= registers[Vy];
}

void Chip8::OP_8xy2() {
    // TODO: Set Vx = Vx AND Vy
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    registers[Vx] &= registers[Vy];
}

void Chip8::OP_8xy3() {
    // TODO: Set Vx = Vx XOR Vy
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    registers[Vx] ^= registers[Vy];
}

void Chip8::OP_8xy4() {
    // TODO: Add Vx and Vy, store in Vx
    // Set VF = 1 if carry (result > 255), else 0
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    
    uint16_t sum = registers[Vx] + registers[Vy];
    
    if (sum > 255) {
        registers[0xF] = 1;
    } else {
        registers[0xF] = 0;
    }
    
    registers[Vx] = sum & 0xFF;  // Keep only lower 8 bits
}

void Chip8::OP_8xy5() {
    // TODO: Subtract Vy from Vx, store in Vx
    // Set VF = 1 if NOT borrow (Vx >= Vy), else 0
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    
    if (registers[Vx] > registers[Vy]) {
        registers[0xF] = 1;
    } else {
        registers[0xF] = 0;
    }
    
    registers[Vx] -= registers[Vy];
}

void Chip8::OP_8xy6() {
    // TODO: Shift Vx right by 1
    // Set VF = LSB of Vx before shift
    uint8_t Vx = GetX();
    
    registers[0xF] = registers[Vx] & 0x1;  // Save LSB
    registers[Vx] >>= 1;
}

void Chip8::OP_8xy7() {
    // TODO: Set Vx = Vy - Vx
    // Set VF = 1 if NOT borrow (Vy >= Vx), else 0
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    
    if (registers[Vy] > registers[Vx]) {
        registers[0xF] = 1;
    } else {
        registers[0xF] = 0;
    }
    
    registers[Vx] = registers[Vy] - registers[Vx];
}

void Chip8::OP_8xyE() {
    // TODO: Shift Vx left by 1
    // Set VF = MSB of Vx before shift
    uint8_t Vx = GetX();
    
    registers[0xF] = (registers[Vx] & 0x80) >> 7;  // Save MSB
    registers[Vx] <<= 1;
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test ADD with carry (0x8xy4)
    chip8.pc = 0x200;
    chip8.registers[0x1] = 0xFF;
    chip8.registers[0x2] = 0x02;
    chip8.memory[0x200] = 0x81;  // V1 += V2
    chip8.memory[0x201] = 0x24;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0x01);  // 0xFF + 0x02 = 0x101, lower 8 bits = 0x01
    assert(chip8.registers[0xF] == 1);     // Carry occurred
    
    // Test SUB without borrow (0x8xy5)
    chip8.pc = 0x202;
    chip8.registers[0x1] = 0x10;
    chip8.registers[0x2] = 0x05;
    chip8.memory[0x202] = 0x81;  // V1 -= V2
    chip8.memory[0x203] = 0x25;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0x0B);  // 0x10 - 0x05 = 0x0B
    assert(chip8.registers[0xF] == 1);     // No borrow
    
    // Test SUB with borrow
    chip8.pc = 0x204;
    chip8.registers[0x1] = 0x05;
    chip8.registers[0x2] = 0x10;
    chip8.memory[0x204] = 0x81;  // V1 -= V2
    chip8.memory[0x205] = 0x25;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0xF5);  // 0x05 - 0x10 = 0xF5 (wraps)
    assert(chip8.registers[0xF] == 0);     // Borrow occurred
    
    // Test SHR (0x8xy6)
    chip8.pc = 0x206;
    chip8.registers[0x1] = 0b10110101;  // 0xB5
    chip8.memory[0x206] = 0x81;  // V1 >>= 1
    chip8.memory[0x207] = 0x26;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0b01011010);  // 0x5A
    assert(chip8.registers[0xF] == 1);           // LSB was 1
    
    // Test SHL (0x8xyE)
    chip8.pc = 0x208;
    chip8.registers[0x1] = 0b10110101;  // 0xB5
    chip8.memory[0x208] = 0x81;  // V1 <<= 1
    chip8.memory[0x209] = 0x2E;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0b01101010);  // 0x6A (MSB shifted out)
    assert(chip8.registers[0xF] == 1);           // MSB was 1
    
    std::cout << "Exercise 7: PASSED" << std::endl;
    return 0;
}
```

---

### Exercise 8: Complete Arithmetic Operations
**Objective:** Test all arithmetic operations together and verify edge cases.

**What to implement:**
Add the remaining table entries to your function pointer tables:
```cpp
void Chip8::InitializeTables() {
    // ... existing code ...
    
    // Table 8 (arithmetic operations)
    table8[0x0] = &Chip8::OP_8xy0;  // LD Vx, Vy
    table8[0x1] = &Chip8::OP_8xy1;  // OR
    table8[0x2] = &Chip8::OP_8xy2;  // AND
    table8[0x3] = &Chip8::OP_8xy3;  // XOR
    table8[0x4] = &Chip8::OP_8xy4;  // ADD with carry
    table8[0x5] = &Chip8::OP_8xy5;  // SUB
    table8[0x6] = &Chip8::OP_8xy6;  // SHR
    table8[0x7] = &Chip8::OP_8xy7;  // SUBN
    table8[0xE] = &Chip8::OP_8xyE;  // SHL
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test OR (0x8xy1)
    chip8.pc = 0x200;
    chip8.registers[0x1] = 0b10101010;
    chip8.registers[0x2] = 0b01010101;
    chip8.memory[0x200] = 0x81;
    chip8.memory[0x201] = 0x21;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0xFF);
    
    // Test AND (0x8xy2)
    chip8.pc = 0x202;
    chip8.registers[0x1] = 0b10101010;
    chip8.registers[0x2] = 0b11001100;
    chip8.memory[0x202] = 0x81;
    chip8.memory[0x203] = 0x22;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0b10001000);
    
    // Test XOR (0x8xy3)
    chip8.pc = 0x204;
    chip8.registers[0x1] = 0b10101010;
    chip8.registers[0x2] = 0b11001100;
    chip8.memory[0x204] = 0x81;
    chip8.memory[0x205] = 0x23;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0b01100110);
    
    // Test LD Vx, Vy (0x8xy0)
    chip8.pc = 0x206;
    chip8.registers[0x1] = 0x42;
    chip8.registers[0x2] = 0x99;
    chip8.memory[0x206] = 0x81;
    chip8.memory[0x207] = 0x20;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0x99);
    
    // Test SUBN (0x8xy7)
    chip8.pc = 0x208;
    chip8.registers[0x1] = 0x10;
    chip8.registers[0x2] = 0x20;
    chip8.memory[0x208] = 0x81;
    chip8.memory[0x209] = 0x27;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0x10);  // 0x20 - 0x10 = 0x10
    assert(chip8.registers[0xF] == 1);     // No borrow
    
    std::cout << "Exercise 8: PASSED" << std::endl;
    return 0;
}
```

---

## Phase 4: Memory & Display (Exercises 9-10)

### Exercise 9: Implement Memory Operations
**Objective:** Implement opcodes that work with the index register and memory.

**What to implement:**
```cpp
// chip8.h - Add declarations
void OP_Annn();  // LD I, addr - Set I = nnn
void OP_Bnnn();  // JP V0, addr - Jump to V0 + nnn
void OP_Cxkk();  // RND Vx, byte - Set Vx = random byte AND kk
void OP_Fx1E();  // ADD I, Vx - Set I = I + Vx
void OP_Fx29();  // LD F, Vx - Set I = font sprite address
void OP_Fx33();  // LD B, Vx - Store BCD of Vx
void OP_Fx55();  // LD [I], Vx - Store V0-Vx to memory
void OP_Fx65();  // LD Vx, [I] - Load V0-Vx from memory
```

```cpp
// chip8.cpp

void Chip8::OP_Annn() {
    // TODO: Set index register to address NNN
    uint16_t address = GetNNN();
    index = address;
}

void Chip8::OP_Bnnn() {
    // TODO: Jump to address V0 + NNN
    uint16_t address = GetNNN();
    pc = registers[0] + address;
}

void Chip8::OP_Cxkk() {
    // TODO: Set Vx = random byte AND kk
    uint8_t Vx = GetX();
    uint8_t byte = GetNN();
    registers[Vx] = randByte(randGen) & byte;
}

void Chip8::OP_Fx1E() {
    // TODO: Add Vx to index register
    uint8_t Vx = GetX();
    index += registers[Vx];
}

void Chip8::OP_Fx29() {
    // TODO: Set I to font sprite location for digit Vx
    // Font characters start at 0x50, each is 5 bytes
    uint8_t Vx = GetX();
    uint8_t digit = registers[Vx];
    index = 0x50 + (5 * digit);
}

void Chip8::OP_Fx33() {
    // TODO: Store BCD representation of Vx at I, I+1, I+2
    // Hundreds digit at I
    // Tens digit at I+1
    // Ones digit at I+2
    uint8_t Vx = GetX();
    uint8_t value = registers[Vx];
    
    memory[index] = value / 100;
    memory[index + 1] = (value / 10) % 10;
    memory[index + 2] = value % 10;
}

void Chip8::OP_Fx55() {
    // TODO: Store registers V0 through Vx into memory starting at I
    uint8_t Vx = GetX();
    for (uint8_t i = 0; i <= Vx; ++i) {
        memory[index + i] = registers[i];
    }
}

void Chip8::OP_Fx65() {
    // TODO: Load registers V0 through Vx from memory starting at I
    uint8_t Vx = GetX();
    for (uint8_t i = 0; i <= Vx; ++i) {
        registers[i] = memory[index + i];
    }
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test LD I (0xAnnn)
    chip8.pc = 0x200;
    chip8.memory[0x200] = 0xA2;
    chip8.memory[0x201] = 0xF0;
    
    chip8.Cycle();
    assert(chip8.index == 0x2F0);
    
    // Test LD F (0xFx29) - get font address for digit 0
    chip8.pc = 0x202;
    chip8.registers[0x1] = 0;
    chip8.memory[0x202] = 0xF1;
    chip8.memory[0x203] = 0x29;
    
    chip8.Cycle();
    assert(chip8.index == 0x50);  // Font '0' starts at 0x50
    
    // Test LD F for digit A (10)
    chip8.pc = 0x204;
    chip8.registers[0x1] = 0xA;
    chip8.memory[0x204] = 0xF1;
    chip8.memory[0x205] = 0x29;
    
    chip8.Cycle();
    assert(chip8.index == 0x50 + (5 * 0xA));  // 0x50 + 50 = 0x82
    
    // Test LD B (0xFx33) - store BCD of 254
    chip8.pc = 0x206;
    chip8.registers[0x1] = 254;
    chip8.index = 0x300;
    chip8.memory[0x206] = 0xF1;
    chip8.memory[0x207] = 0x33;
    
    chip8.Cycle();
    assert(chip8.memory[0x300] == 2);   // Hundreds
    assert(chip8.memory[0x301] == 5);   // Tens
    assert(chip8.memory[0x302] == 4);   // Ones
    
    // Test LD [I] (0xFx55) - store V0-V2
    chip8.pc = 0x208;
    chip8.registers[0x0] = 0x11;
    chip8.registers[0x1] = 0x22;
    chip8.registers[0x2] = 0x33;
    chip8.index = 0x400;
    chip8.memory[0x208] = 0xF2;
    chip8.memory[0x209] = 0x55;
    
    chip8.Cycle();
    assert(chip8.memory[0x400] == 0x11);
    assert(chip8.memory[0x401] == 0x22);
    assert(chip8.memory[0x402] == 0x33);
    
    // Test LD Vx, [I] (0xFx65) - load V0-V2
    chip8.pc = 0x20A;
    chip8.index = 0x400;
    chip8.memory[0x20A] = 0xF2;
    chip8.memory[0x20B] = 0x65;
    
    chip8.Cycle();
    assert(chip8.registers[0x0] == 0x11);
    assert(chip8.registers[0x1] == 0x22);
    assert(chip8.registers[0x2] == 0x33);
    
    std::cout << "Exercise 9: PASSED" << std::endl;
    return 0;
}
```

---

### Exercise 10: Implement the Draw Opcode
**Objective:** Implement the most complex opcode - sprite drawing with collision detection.

**What to implement:**
```cpp
// chip8.h - Add declaration
void OP_Dxyn();  // DRW Vx, Vy, n - Draw sprite

const unsigned int VIDEO_WIDTH = 64;
const unsigned int VIDEO_HEIGHT = 32;
```

```cpp
// chip8.cpp

void Chip8::OP_Dxyn() {
    // TODO: Draw sprite at (Vx, Vy) with height n
    // Sprites are 8 pixels wide, n pixels tall
    // Sprite data starts at memory[index]
    
    uint8_t Vx = GetX();
    uint8_t Vy = GetY();
    uint8_t height = opcode & 0x000F;  // Get n from opcode
    
    // Starting position (wrap around screen)
    uint8_t xPos = registers[Vx] % VIDEO_WIDTH;
    uint8_t yPos = registers[Vy] % VIDEO_HEIGHT;
    
    // Reset collision flag
    registers[0xF] = 0;
    
    // Draw each row of the sprite
    for (unsigned int row = 0; row < height; ++row) {
        // Get the sprite byte for this row
        uint8_t spriteByte = memory[index + row];
        
        // Draw each pixel in the row (8 pixels wide)
        for (unsigned int col = 0; col < 8; ++col) {
            // Get the current sprite pixel (1 or 0)
            uint8_t spritePixel = spriteByte & (0x80 >> col);
            
            // Calculate screen pixel position
            uint32_t* screenPixel = &video[(yPos + row) * VIDEO_WIDTH + (xPos + col)];
            
            // If sprite pixel is on
            if (spritePixel) {
                // Check for collision (both sprite and screen pixel are on)
                if (*screenPixel == 0xFFFFFFFF) {
                    registers[0xF] = 1;
                }
                
                // XOR the screen pixel with the sprite pixel
                *screenPixel ^= 0xFFFFFFFF;
            }
        }
    }
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test basic drawing
    chip8.pc = 0x200;
    chip8.registers[0x0] = 10;  // X position
    chip8.registers[0x1] = 5;   // Y position
    chip8.index = 0x300;
    
    // Create a simple 8x1 sprite (horizontal line)
    chip8.memory[0x300] = 0xFF;  // 11111111 - 8 pixels wide
    
    // Store the DRW opcode: DRW V0, V1, 1 (draw 1 row)
    chip8.memory[0x200] = 0xD0;
    chip8.memory[0x201] = 0x11;
    
    chip8.Cycle();
    
    // Verify pixels are drawn
    for (int i = 0; i < 8; ++i) {
        assert(chip8.video[5 * 64 + 10 + i] == 0xFFFFFFFF);
    }
    assert(chip8.registers[0xF] == 0);  // No collision
    
    // Test collision detection
    chip8.pc = 0x202;
    chip8.registers[0x0] = 10;  // Same X position
    chip8.registers[0x1] = 5;   // Same Y position
    chip8.index = 0x300;
    chip8.memory[0x202] = 0xD0;
    chip8.memory[0x203] = 0x11;
    
    chip8.Cycle();
    
    // All pixels should be cleared (XOR)
    for (int i = 0; i < 8; ++i) {
        assert(chip8.video[5 * 64 + 10 + i] == 0);
    }
    assert(chip8.registers[0xF] == 1);  // Collision occurred
    
    // Test wrapping
    chip8.pc = 0x204;
    chip8.registers[0x0] = 62;  // Near right edge
    chip8.registers[0x1] = 30;  // Near bottom edge
    chip8.index = 0x300;
    chip8.memory[0x300] = 0xFF;  // 8 pixels wide
    chip8.memory[0x204] = 0xD0;
    chip8.memory[0x205] = 0x11;
    
    chip8.Cycle();
    
    // Should wrap around (62 + 8 = 70, 70 % 64 = 6)
    assert(chip8.video[30 * 64 + 62] == 0xFFFFFFFF);
    assert(chip8.video[30 * 64 + 0] == 0xFFFFFFFF);  // Wrapped
    
    std::cout << "Exercise 10: PASSED" << std::endl;
    return 0;
}
```

---

## Phase 5: Input & Timers (Exercises 11-12)

### Exercise 11: Implement Input Opcodes
**Objective:** Implement opcodes that handle keyboard input.

**What to implement:**
```cpp
// chip8.h - Add declarations
void OP_Ex9E();  // SKP Vx - Skip if key Vx is pressed
void OP_ExA1();  // SKNP Vx - Skip if key Vx is not pressed
void OP_Fx0A();  // LD Vx, K - Wait for key press
void OP_Fx07();  // LD Vx, DT - Get delay timer
void OP_Fx15();  // LD DT, Vx - Set delay timer
void OP_Fx18();  // LD ST, Vx - Set sound timer
```

```cpp
// chip8.cpp

void Chip8::OP_Ex9E() {
    // TODO: Skip next instruction if key Vx is pressed
    uint8_t Vx = GetX();
    uint8_t key = registers[Vx];
    
    if (keypad[key]) {
        pc += 2;
    }
}

void Chip8::OP_ExA1() {
    // TODO: Skip next instruction if key Vx is NOT pressed
    uint8_t Vx = GetX();
    uint8_t key = registers[Vx];
    
    if (!keypad[key]) {
        pc += 2;
    }
}

void Chip8::OP_Fx0A() {
    // TODO: Wait for key press, store key in Vx
    // If no key is pressed, decrement PC by 2 to repeat this instruction
    uint8_t Vx = GetX();
    
    // Check all 16 keys
    for (uint8_t i = 0; i < 16; ++i) {
        if (keypad[i]) {
            registers[Vx] = i;
            return;  // Key found, continue execution
        }
    }
    
    // No key pressed, repeat this instruction
    pc -= 2;
}

void Chip8::OP_Fx07() {
    // TODO: Set Vx = delay timer value
    uint8_t Vx = GetX();
    registers[Vx] = delayTimer;
}

void Chip8::OP_Fx15() {
    // TODO: Set delay timer = Vx
    uint8_t Vx = GetX();
    delayTimer = registers[Vx];
}

void Chip8::OP_Fx18() {
    // TODO: Set sound timer = Vx
    uint8_t Vx = GetX();
    soundTimer = registers[Vx];
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test SKP (0xEx9E) - key is pressed
    chip8.pc = 0x200;
    chip8.registers[0x1] = 5;  // Key 5
    chip8.keypad[5] = 1;       // Key 5 is pressed
    chip8.memory[0x200] = 0xE1;
    chip8.memory[0x201] = 0x9E;
    
    chip8.Cycle();
    assert(chip8.pc == 0x204);  // Skipped
    
    // Test SKP - key not pressed
    chip8.pc = 0x202;
    chip8.keypad[5] = 0;
    chip8.memory[0x202] = 0xE1;
    chip8.memory[0x203] = 0x9E;
    
    chip8.Cycle();
    assert(chip8.pc == 0x204);  // Not skipped
    
    // Test SKNP (0xExA1) - key not pressed
    chip8.pc = 0x206;
    chip8.registers[0x1] = 5;
    chip8.keypad[5] = 0;
    chip8.memory[0x206] = 0xE1;
    chip8.memory[0x207] = 0xA1;
    
    chip8.Cycle();
    assert(chip8.pc == 0x20A);  // Skipped
    
    // Test LD Vx, K (0xFx0A) - no key pressed
    chip8.pc = 0x208;
    chip8.memory[0x208] = 0xF1;
    chip8.memory[0x209] = 0x0A;
    
    // Clear all keys
    for (int i = 0; i < 16; ++i) chip8.keypad[i] = 0;
    
    chip8.Cycle();
    assert(chip8.pc == 0x208);  // PC decremented, will repeat
    
    // Test LD Vx, K - key pressed
    chip8.keypad[0xA] = 1;  // Press key A
    chip8.Cycle();
    assert(chip8.registers[0x1] == 0xA);  // V1 = 0xA
    assert(chip8.pc == 0x20A);  // Moved to next instruction
    
    // Test LD DT (0xFx07)
    chip8.pc = 0x20A;
    chip8.delayTimer = 60;
    chip8.memory[0x20A] = 0xF1;
    chip8.memory[0x20B] = 0x07;
    
    chip8.Cycle();
    assert(chip8.registers[0x1] == 60);
    
    // Test LD DT, Vx (0xFx15)
    chip8.pc = 0x20C;
    chip8.registers[0x1] = 30;
    chip8.memory[0x20C] = 0xF1;
    chip8.memory[0x20D] = 0x15;
    
    chip8.Cycle();
    assert(chip8.delayTimer == 30);
    
    // Test LD ST, Vx (0xFx18)
    chip8.pc = 0x20E;
    chip8.registers[0x1] = 15;
    chip8.memory[0x20E] = 0xF1;
    chip8.memory[0x20F] = 0x18;
    
    chip8.Cycle();
    assert(chip8.soundTimer == 15);
    
    std::cout << "Exercise 11: PASSED" << std::endl;
    return 0;
}
```

---

### Exercise 12: Test Timer Behavior
**Objective:** Verify that timers decrement correctly.

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Set delay timer
    chip8.delayTimer = 5;
    chip8.soundTimer = 3;
    
    // Run several cycles to decrement timers
    for (int i = 0; i < 5; ++i) {
        chip8.Cycle();
    }
    
    assert(chip8.delayTimer == 0);  // Should have decremented to 0
    assert(chip8.soundTimer == 0);  // Should have decremented to 0
    
    // Test that timers don't go below 0
    chip8.delayTimer = 2;
    for (int i = 0; i < 5; ++i) {
        chip8.Cycle();
    }
    assert(chip8.delayTimer == 0);  // Should stay at 0
    
    std::cout << "Exercise 12: PASSED" << std::endl;
    return 0;
}
```

---

## Phase 6: Integration (Exercises 13-14)

### Exercise 13: Complete Function Pointer Table
**Objective:** Finalize all opcode implementations and the dispatch mechanism.

**What to implement:**
```cpp
// chip8.cpp - Complete table initialization

void Chip8::InitializeTables() {
    // Initialize main table with OP_NULL
    for (int i = 0; i <= 0xF; ++i) {
        table[i] = &Chip8::OP_NULL;
    }
    
    // Initialize sub-tables with OP_NULL
    for (int i = 0; i <= 0xE; ++i) {
        table0[i] = &Chip8::OP_NULL;
        table8[i] = &Chip8::OP_NULL;
        tableE[i] = &Chip8::OP_NULL;
    }
    for (int i = 0; i <= 0x65; ++i) {
        tableF[i] = &Chip8::OP_NULL;
    }
    
    // Table 0 - Special opcodes
    table[0x0] = table0;
    table0[0xE0] = &Chip8::OP_00E0;  // CLS
    table0[0xEE] = &Chip8::OP_00EE;  // RET
    
    // Table 1-C - Jump, Call, Skip, Load, Add
    table[0x1] = &Chip8::OP_1nnn;  // JP
    table[0x2] = &Chip8::OP_2nnn;  // CALL
    table[0x3] = &Chip8::OP_3xkk;  // SE Vx, byte
    table[0x4] = &Chip8::OP_4xkk;  // SNE Vx, byte
    table[0x5] = &Chip8::OP_5xy0;  // SE Vx, Vy
    table[0x6] = &Chip8::OP_6xkk;  // LD Vx, byte
    table[0x7] = &Chip8::OP_7xkk;  // ADD Vx, byte
    table[0x9] = &Chip8::OP_9xy0;  // SNE Vx, Vy
    table[0xA] = &Chip8::OP_Annn;  // LD I, addr
    table[0xB] = &Chip8::OP_Bnnn;  // JP V0, addr
    table[0xC] = &Chip8::OP_Cxkk;  // RND Vx, byte
    
    // Table D - Draw
    table[0xD] = &Chip8::OP_Dxyn;  // DRW
    
    // Table 8 - Arithmetic
    table[0x8] = table8;
    table8[0x0] = &Chip8::OP_8xy0;  // LD Vx, Vy
    table8[0x1] = &Chip8::OP_8xy1;  // OR
    table8[0x2] = &Chip8::OP_8xy2;  // AND
    table8[0x3] = &Chip8::OP_8xy3;  // XOR
    table8[0x4] = &Chip8::OP_8xy4;  // ADD
    table8[0x5] = &Chip8::OP_8xy5;  // SUB
    table8[0x6] = &Chip8::OP_8xy6;  // SHR
    table8[0x7] = &Chip8::OP_8xy7;  // SUBN
    table8[0xE] = &Chip8::OP_8xyE;  // SHL
    
    // Table E - Input
    table[0xE] = tableE;
    tableE[0x9E] = &Chip8::OP_Ex9E;  // SKP
    tableE[0xA1] = &Chip8::OP_ExA1;  // SKNP
    
    // Table F - Timer, Memory, BCD
    table[0xF] = tableF;
    tableF[0x07] = &Chip8::OP_Fx07;  // LD Vx, DT
    tableF[0x0A] = &Chip8::OP_Fx0A;  // LD Vx, K
    tableF[0x15] = &Chip8::OP_Fx15;  // LD DT, Vx
    tableF[0x18] = &Chip8::OP_Fx18;  // LD ST, Vx
    tableF[0x1E] = &Chip8::OP_Fx1E;  // ADD I, Vx
    tableF[0x29] = &Chip8::OP_Fx29;  // LD F, Vx
    tableF[0x33] = &Chip8::OP_Fx33;  // LD B, Vx
    tableF[0x55] = &Chip8::OP_Fx55;  // LD [I], Vx
    tableF[0x65] = &Chip8::OP_Fx65;  // LD Vx, [I]
}

void Chip8::Cycle() {
    // Fetch opcode
    opcode = memory[pc] << 8 | memory[pc + 1];
    
    // Increment PC before execution
    pc += 2;
    
    // Decode and execute
    // Get first nibble (bits 12-15)
    uint8_t tableIndex = (opcode & 0xF000) >> 12;
    
    // Check if we need sub-table dispatch
    if (tableIndex == 0x0 || tableIndex == 0x8 || 
        tableIndex == 0xE || tableIndex == 0xF) {
        
        OpcodeFunc subTable[128];  // Will be pointed to by main table
        OpcodeFunc* targetTable = nullptr;
        
        if (tableIndex == 0x0) {
            targetTable = table0;
            // Get last byte for dispatch
            uint8_t subIndex = opcode & 0x00FF;
            (this->*table0[subIndex])();
        } else if (tableIndex == 0x8) {
            targetTable = table8;
            uint8_t subIndex = opcode & 0x000F;
            (this->*table8[subIndex])();
        } else if (tableIndex == 0xE) {
            targetTable = tableE;
            uint8_t subIndex = opcode & 0x00FF;
            (this->*tableE[subIndex])();
        } else if (tableIndex == 0xF) {
            targetTable = tableF;
            uint8_t subIndex = opcode & 0x00FF;
            (this->*tableF[subIndex])();
        }
    } else {
        // Direct dispatch from main table
        (this->*table[tableIndex])();
    }
    
    // Update timers
    if (delayTimer > 0) {
        --delayTimer;
    }
    
    if (soundTimer > 0) {
        if (soundTimer == 1) {
            // BEEP! (print for now)
            std::cout << "BEEP!" << std::endl;
        }
        --soundTimer;
    }
}
```

**Test Case:**
```cpp
#include "chip8.h"
#include <cassert>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test a sequence of instructions
    // Program: Load 42 into V1, Load 58 into V2, Add them, Store in V3
    
    // LD V1, 42 (0x61 0x2A)
    chip8.memory[0x200] = 0x61;
    chip8.memory[0x201] = 0x2A;
    
    // LD V2, 58 (0x62 0x3A)
    chip8.memory[0x202] = 0x62;
    chip8.memory[0x203] = 0x3A;
    
    // ADD V1, V2 (0x81 0x24)
    chip8.memory[0x204] = 0x81;
    chip8.memory[0x205] = 0x24;
    
    // LD V3, V1 (0x83 0x10)
    chip8.memory[0x206] = 0x83;
    chip8.memory[0x207] = 0x10;
    
    // Run 4 cycles
    for (int i = 0; i < 4; ++i) {
        chip8.Cycle();
    }
    
    assert(chip8.registers[0x1] == 42);
    assert(chip8.registers[0x2] == 58);
    assert(chip8.registers[0x3] == 100);  // 42 + 58
    assert(chip8.pc == 0x208);
    
    std::cout << "Exercise 13: PASSED" << std::endl;
    return 0;
}
```

---

### Exercise 14: Load and Run a Real ROM
**Objective:** Test your emulator with a real CHIP-8 game.

**What to implement:**
```cpp
// main.cpp - Simple test harness
#include "chip8.h"
#include <iostream>

int main(int argc, char** argv) {
    Chip8 chip8;
    chip8.InitializeTables();
    
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <rom_file>" << std::endl;
        return 1;
    }
    
    // Load ROM
    chip8.LoadROM(argv[1]);
    
    // Run emulation loop
    bool running = true;
    while (running) {
        chip8.Cycle();
        
        // In a real emulator, you would:
        // 1. Update display if draw flag is set
        // 2. Handle input
        // 3. Limit speed to ~500 Hz (or 60 Hz for timers)
        
        // For testing, we'll just run a fixed number of cycles
        static int cycleCount = 0;
        if (++cycleCount > 10000) {
            running = false;
        }
    }
    
    std::cout << "Emulation completed!" << std::endl;
    return 0;
}
```

**Test Case:**
Download a CHIP-8 test ROM (like `test_opcode.ch8` or `BC_test.ch8`) and run:
```bash
g++ -o chip8 chip8.cpp main.cpp
./chip8 test_opcode.ch8
```

Expected output should show the emulator executing instructions without crashing.

---

## Summary

After completing all 14 exercises, you will have implemented:
- ✅ All 34 CHIP-8 opcodes
- ✅ Memory and register management
- ✅ Stack operations for subroutines
- ✅ Timer functionality
- ✅ Input handling
- ✅ Sprite drawing with collision detection
- ✅ Function pointer dispatch mechanism
- ✅ ROM loading

**Next Steps:**
1. Add SDL2 for graphics display
2. Add keyboard input handling
3. Implement proper timing (~500 Hz)
4. Test with various CHIP-8 games (Space Invaders, Pong, etc.)
5. Add Super CHIP-8 extensions (optional)
