// Test for Exercise 1: Class Structure
#include "../chip8.h"
#include <cassert>
#include <iostream>

int main() {
    Chip8 chip8;
    
    // Verify initial state
    assert(chip8.pc == 0x200);  // Program counter starts at 0x200
    assert(chip8.index == 0);   // Index register starts at 0
    assert(chip8.sp == 0);      // Stack pointer starts at 0
    assert(chip8.opcode == 0);  // No opcode loaded
    
    // Verify arrays exist and have correct size
    assert(sizeof(chip8.registers) == 16);
    assert(sizeof(chip8.memory) == 4096);
    assert(sizeof(chip8.stack) == 16);
    assert(sizeof(chip8.keypad) == 16);
    assert(sizeof(chip8.video) == 64 * 32);
    
    // Verify timers start at 0
    assert(chip8.delayTimer == 0);
    assert(chip8.soundTimer == 0);
    
    std::cout << "Exercise 1: PASSED" << std::endl;
    return 0;
}
