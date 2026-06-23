// Test for Exercise 3: Fetch-Decode-Execute Cycle
#include "../chip8.h"
#include <cassert>
#include <iostream>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test basic opcode fetching
    chip8.pc = 0x200;
    chip8.memory[0x200] = 0xA2;  // First byte of ANNN opcode
    chip8.memory[0x201] = 0xF0;  // Second byte (0xF0)
    
    // Run one cycle
    chip8.Cycle();
    
    // After cycle, PC should be 0x202
    assert(chip8.pc == 0x202);
    
    // Test timer decrement
    chip8.delayTimer = 5;
    chip8.soundTimer = 3;
    
    chip8.Cycle();
    assert(chip8.delayTimer == 4);
    assert(chip8.soundTimer == 2);
    
    chip8.Cycle();
    assert(chip8.delayTimer == 3);
    assert(chip8.soundTimer == 1);
    
    // Test BEEP on sound timer reaching 1
    chip8.soundTimer = 1;
    chip8.Cycle();  // Should print "BEEP!"
    assert(chip8.soundTimer == 0);
    
    // Test that timers don't go below 0
    chip8.delayTimer = 0;
    chip8.soundTimer = 0;
    chip8.Cycle();
    assert(chip8.delayTimer == 0);
    assert(chip8.soundTimer == 0);
    
    std::cout << "Exercise 3: PASSED" << std::endl;
    return 0;
}
