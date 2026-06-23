// Test for Exercise 4: CLS and RET
#include "../chip8.h"
#include <cassert>
#include <iostream>

int main() {
    Chip8 chip8;
    chip8.InitializeTables();
    
    // Test CLS (0x00E0)
    chip8.pc = 0x200;
    chip8.memory[0x200] = 0x00;
    chip8.memory[0x201] = 0xE0;
    
    // Set some pixels to verify they get cleared
    chip8.video[0] = 0xFFFFFFFF;
    chip8.video[100] = 0xFFFFFFFF;
    chip8.video[2047] = 0xFFFFFFFF;
    
    chip8.Cycle();
    
    assert(chip8.video[0] == 0);
    assert(chip8.video[100] == 0);
    assert(chip8.video[2047] == 0);
    assert(chip8.pc == 0x202);
    
    // Test RET (0x00EE)
    chip8.pc = 0x204;
    chip8.memory[0x204] = 0x00;
    chip8.memory[0x205] = 0xEE;
    chip8.sp = 1;
    chip8.stack[0] = 0x300;
    
    chip8.Cycle();
    
    assert(chip8.pc == 0x300);
    assert(chip8.sp == 0);
    
    // Test RET with multiple stack levels
    chip8.pc = 0x206;
    chip8.memory[0x206] = 0x00;
    chip8.memory[0x207] = 0xEE;
    chip8.sp = 3;
    chip8.stack[0] = 0x100;
    chip8.stack[1] = 0x200;
    chip8.stack[2] = 0x400;
    
    chip8.Cycle();
    
    assert(chip8.pc == 0x400);
    assert(chip8.sp == 2);
    
    std::cout << "Exercise 4: PASSED" << std::endl;
    return 0;
}
