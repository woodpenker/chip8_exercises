// Simple test harness for CHIP-8 emulator
// #include "chip8.h"
// #include <iostream>

// int main(int argc, char** argv) {
//     Chip8 chip8;
//     chip8.InitializeTables();
    
//     if (argc == 2) {
//         // Load ROM if provided
//         chip8.LoadROM(argv[1]);
//         std::cout << "Loaded ROM: " << argv[1] << std::endl;
        
//         // Run emulation
//         std::cout << "Running emulation..." << std::endl;
//         for (int i = 0; i < 100; ++i) {
//             chip8.Cycle();
//         }
//         std::cout << "Emulation complete!" << std::endl;
//     } else {
//         // Run simple test program
//         std::cout << "Running simple test program..." << std::endl;
        
//         // Store a simple program:
//         // LD V0, 42    (0x60 0x2A)
//         // LD V1, 58    (0x61 0x3A)
//         // ADD V0, V1   (0x80 0x14)
        
//         chip8.memory[0x200] = 0x60;
//         chip8.memory[0x201] = 0x2A;
//         chip8.memory[0x202] = 0x61;
//         chip8.memory[0x203] = 0x3A;
//         chip8.memory[0x204] = 0x80;
//         chip8.memory[0x205] = 0x14;
        
//         // Run 3 cycles
//         for (int i = 0; i < 3; ++i) {
//             chip8.Cycle();
//         }
        
//         std::cout << "V0 = " << (int)chip8.registers[0] << std::endl;
//         std::cout << "V1 = " << (int)chip8.registers[1] << std::endl;
//         std::cout << "Expected: V0 = 100, V1 = 58" << std::endl;
        
//         if (chip8.registers[0] == 100 && chip8.registers[1] == 58) {
//             std::cout << "Test PASSED!" << std::endl;
//         } else {
//             std::cout << "Test FAILED!" << std::endl;
//             return 1;
//         }
//     }
    
//     return 0;
// }

// test_exercise1.cpp
// #include "chip8.h"
// #include <cassert>

// int main() {
//     Chip8 chip8;
    
//     // Verify initial state
//     assert(chip8.pc == 0x200);  // Program counter starts at 0x200
    
//     std::cout << "Exercise 1: PASSED" << std::endl;
//     return 0;
// }

// test exercise2.cpp
// #include "chip8.h"
// #include <cassert>

// int main() {
//     Chip8 chip8;
    
//     // Verify fonts are loaded at 0x50
//     // Character '0' should be: 0xF0, 0x90, 0x90, 0x90, 0xF0
//     assert(chip8.memory[0x50] == 0xF0);
//     assert(chip8.memory[0x51] == 0x90);
//     assert(chip8.memory[0x52] == 0x90);
//     assert(chip8.memory[0x53] == 0x90);
//     assert(chip8.memory[0x54] == 0xF0);
    
//     // Verify memory is cleared (except fonts)
//     assert(chip8.memory[0x200] == 0);
    
//     std::cout << "Exercise 2: PASSED" << std::endl;
//     return 0;
// }

// test_exercise3.cpp
// #include "chip8.h"
// #include <cassert>

// int main() {
//     Chip8 chip8;
    
//     // Store a test opcode at 0x200
//     chip8.memory[0x200] = 0xA2;  // First byte
//     chip8.memory[0x201] = 0xF0;  // Second byte
    
//     // Run one cycle
//     chip8.Cycle();
    
//     // After cycle, PC should be 0x202
//     assert(chip8.pc == 0x202);
    
//     std::cout << "Exercise 3: PASSED" << std::endl;
//     return 0;
// }

// test_exercise4.cpp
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
