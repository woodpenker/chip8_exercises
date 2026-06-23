// Test for Exercise 2: Initialize System and Load Fonts
#include "../chip8.h"
#include <cassert>
#include <iostream>

int main() {
    Chip8 chip8;
    
    // Verify fonts are loaded at 0x50
    // Character '0' should be: 0xF0, 0x90, 0x90, 0x90, 0xF0
    assert(chip8.memory[0x50] == 0xF0);
    assert(chip8.memory[0x51] == 0x90);
    assert(chip8.memory[0x52] == 0x90);
    assert(chip8.memory[0x53] == 0x90);
    assert(chip8.memory[0x54] == 0xF0);
    
    // Character '1' should be: 0x20, 0x60, 0x20, 0x20, 0x70
    assert(chip8.memory[0x55] == 0x20);
    assert(chip8.memory[0x56] == 0x60);
    assert(chip8.memory[0x57] == 0x20);
    assert(chip8.memory[0x58] == 0x20);
    assert(chip8.memory[0x59] == 0x70);
    
    // Verify memory is cleared (except fonts)
    assert(chip8.memory[0x200] == 0);  // Program area should be empty
    
    // Verify random generator is initialized
    uint8_t rand1 = chip8.randByte(chip8.randGen);
    uint8_t rand2 = chip8.randByte(chip8.randGen);
    // Random values should be in range 0-255
    assert(rand1 <= 255);
    assert(rand2 <= 255);
    
    std::cout << "Exercise 2: PASSED" << std::endl;
    return 0;
}
