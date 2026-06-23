// Complete test suite for all CHIP-8 opcodes
// Run this after completing all exercises to verify your implementation
#include "../chip8.h"
#include <cassert>
#include <iostream>

class Chip8Tester {
public:
    Chip8 chip8;
    int testsPassed = 0;
    int testsFailed = 0;
    
    void RunAllTests() {
        std::cout << "Running CHIP-8 Emulator Tests..." << std::endl;
        std::cout << "=================================" << std::endl;
        
        TestExercise1();
        TestExercise2();
        TestExercise4();
        TestExercise5();
        TestExercise6();
        TestExercise7();
        TestExercise9();
        TestExercise10();
        TestExercise11();
        TestExercise13();
        
        std::cout << "=================================" << std::endl;
        std::cout << "Tests Complete!" << std::endl;
        std::cout << "Passed: " << testsPassed << std::endl;
        std::cout << "Failed: " << testsFailed << std::endl;
    }
    
    void TestExercise1() {
        std::cout << "\nTesting Exercise 1: Class Structure..." << std::endl;
        
        try {
            assert(chip8.pc == 0x200);
            assert(chip8.index == 0);
            assert(chip8.sp == 0);
            assert(sizeof(chip8.registers) == 16);
            assert(sizeof(chip8.memory) == 4096);
            
            std::cout << "  Exercise 1: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 1: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise2() {
        std::cout << "\nTesting Exercise 2: Initialize System..." << std::endl;
        
        try {
            // Check font '0'
            assert(chip8.memory[0x50] == 0xF0);
            assert(chip8.memory[0x51] == 0x90);
            assert(chip8.memory[0x52] == 0x90);
            assert(chip8.memory[0x53] == 0x90);
            assert(chip8.memory[0x54] == 0xF0);
            
            // Check font 'A'
            assert(chip8.memory[0x9A] == 0xF0);  // 0x50 + 10*5 + 0
            
            std::cout << "  Exercise 2: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 2: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise4() {
        std::cout << "\nTesting Exercise 4: CLS and RET..." << std::endl;
        
        try {
            chip8.InitializeTables();
            
            // Test CLS (0x00E0)
            chip8.pc = 0x200;
            chip8.memory[0x200] = 0x00;
            chip8.memory[0x201] = 0xE0;
            chip8.video[0] = 0xFFFFFFFF;
            chip8.video[100] = 0xFFFFFFFF;
            
            chip8.Cycle();
            assert(chip8.video[0] == 0);
            assert(chip8.video[100] == 0);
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
            
            std::cout << "  Exercise 4: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 4: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise5() {
        std::cout << "\nTesting Exercise 5: JP, CALL, SE, SNE..." << std::endl;
        
        try {
            chip8.InitializeTables();
            
            // Test JP (0x1nnn)
            chip8.pc = 0x200;
            chip8.memory[0x200] = 0x13;
            chip8.memory[0x201] = 0x00;
            chip8.Cycle();
            assert(chip8.pc == 0x300);
            
            // Test CALL (0x2nnn)
            chip8.pc = 0x202;
            chip8.memory[0x202] = 0x24;
            chip8.memory[0x203] = 0x00;
            chip8.sp = 0;
            chip8.Cycle();
            assert(chip8.pc == 0x400);
            assert(chip8.sp == 1);
            assert(chip8.stack[0] == 0x204);
            
            // Test SE Vx, byte (0x3xkk) - skip
            chip8.pc = 0x206;
            chip8.registers[0x5] = 0x42;
            chip8.memory[0x206] = 0x35;
            chip8.memory[0x207] = 0x42;
            chip8.Cycle();
            assert(chip8.pc == 0x20A);  // Skipped
            
            // Test SNE Vx, byte (0x4xkk) - skip
            chip8.pc = 0x208;
            chip8.registers[0x5] = 0x42;
            chip8.memory[0x208] = 0x45;
            chip8.memory[0x209] = 0x43;
            chip8.Cycle();
            assert(chip8.pc == 0x20C);  // Skipped
            
            std::cout << "  Exercise 5: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 5: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise6() {
        std::cout << "\nTesting Exercise 6: LD, ADD..." << std::endl;
        
        try {
            chip8.InitializeTables();
            
            // Test LD Vx, byte (0x6xkk)
            chip8.pc = 0x200;
            chip8.memory[0x200] = 0x65;
            chip8.memory[0x201] = 0x42;
            chip8.Cycle();
            assert(chip8.registers[0x5] == 0x42);
            assert(chip8.pc == 0x202);
            
            // Test ADD Vx, byte (0x7xkk)
            chip8.pc = 0x202;
            chip8.registers[0x5] = 0x10;
            chip8.memory[0x202] = 0x75;
            chip8.memory[0x203] = 0x05;
            chip8.Cycle();
            assert(chip8.registers[0x5] == 0x15);
            
            std::cout << "  Exercise 6: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 6: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise7() {
        std::cout << "\nTesting Exercise 7: Arithmetic with Carry..." << std::endl;
        
        try {
            chip8.InitializeTables();
            
            // Test ADD with carry (0x8xy4)
            chip8.pc = 0x200;
            chip8.registers[0x1] = 0xFF;
            chip8.registers[0x2] = 0x02;
            chip8.memory[0x200] = 0x81;
            chip8.memory[0x201] = 0x24;
            chip8.Cycle();
            assert(chip8.registers[0x1] == 0x01);
            assert(chip8.registers[0xF] == 1);
            
            // Test SUB without borrow (0x8xy5)
            chip8.pc = 0x202;
            chip8.registers[0x1] = 0x10;
            chip8.registers[0x2] = 0x05;
            chip8.memory[0x202] = 0x81;
            chip8.memory[0x203] = 0x25;
            chip8.Cycle();
            assert(chip8.registers[0x1] == 0x0B);
            assert(chip8.registers[0xF] == 1);
            
            // Test SHR (0x8xy6)
            chip8.pc = 0x204;
            chip8.registers[0x1] = 0b10110101;
            chip8.memory[0x204] = 0x81;
            chip8.memory[0x205] = 0x26;
            chip8.Cycle();
            assert(chip8.registers[0x1] == 0b01011010);
            assert(chip8.registers[0xF] == 1);
            
            std::cout << "  Exercise 7: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 7: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise9() {
        std::cout << "\nTesting Exercise 9: Memory Operations..." << std::endl;
        
        try {
            chip8.InitializeTables();
            
            // Test LD I (0xAnnn)
            chip8.pc = 0x200;
            chip8.memory[0x200] = 0xA2;
            chip8.memory[0x201] = 0xF0;
            chip8.Cycle();
            assert(chip8.index == 0x2F0);
            
            // Test LD F (0xFx29)
            chip8.pc = 0x202;
            chip8.registers[0x1] = 0;
            chip8.memory[0x202] = 0xF1;
            chip8.memory[0x203] = 0x29;
            chip8.Cycle();
            assert(chip8.index == 0x50);
            
            // Test LD B (0xFx33)
            chip8.pc = 0x204;
            chip8.registers[0x1] = 254;
            chip8.index = 0x300;
            chip8.memory[0x204] = 0xF1;
            chip8.memory[0x205] = 0x33;
            chip8.Cycle();
            assert(chip8.memory[0x300] == 2);
            assert(chip8.memory[0x301] == 5);
            assert(chip8.memory[0x302] == 4);
            
            std::cout << "  Exercise 9: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 9: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise10() {
        std::cout << "\nTesting Exercise 10: Draw Sprite..." << std::endl;
        
        try {
            chip8.InitializeTables();
            
            // Test basic drawing
            chip8.pc = 0x200;
            chip8.registers[0x0] = 10;
            chip8.registers[0x1] = 5;
            chip8.index = 0x300;
            chip8.memory[0x300] = 0xFF;  // 8 pixels wide
            chip8.memory[0x200] = 0xD0;
            chip8.memory[0x201] = 0x11;
            
            chip8.Cycle();
            
            for (int i = 0; i < 8; ++i) {
                assert(chip8.video[5 * 64 + 10 + i] == 0xFFFFFFFF);
            }
            assert(chip8.registers[0xF] == 0);
            
            // Test collision
            chip8.pc = 0x202;
            chip8.memory[0x202] = 0xD0;
            chip8.memory[0x203] = 0x11;
            
            chip8.Cycle();
            
            for (int i = 0; i < 8; ++i) {
                assert(chip8.video[5 * 64 + 10 + i] == 0);
            }
            assert(chip8.registers[0xF] == 1);
            
            std::cout << "  Exercise 10: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 10: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise11() {
        std::cout << "\nTesting Exercise 11: Input and Timers..." << std::endl;
        
        try {
            chip8.InitializeTables();
            
            // Test SKP (0xEx9E)
            chip8.pc = 0x200;
            chip8.registers[0x1] = 5;
            chip8.keypad[5] = 1;
            chip8.memory[0x200] = 0xE1;
            chip8.memory[0x201] = 0x9E;
            chip8.Cycle();
            assert(chip8.pc == 0x204);
            
            // Test LD Vx, DT (0xFx07)
            chip8.pc = 0x202;
            chip8.delayTimer = 60;
            chip8.memory[0x202] = 0xF1;
            chip8.memory[0x203] = 0x07;
            chip8.Cycle();
            assert(chip8.registers[0x1] == 60);
            
            std::cout << "  Exercise 11: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 11: FAILED" << std::endl;
            testsFailed++;
        }
    }
    
    void TestExercise13() {
        std::cout << "\nTesting Exercise 13: Complete Integration..." << std::endl;
        
        try {
            chip8.InitializeTables();
            
            // Program: LD V1, 42; LD V2, 58; ADD V1, V2; LD V3, V1
            chip8.memory[0x200] = 0x61;
            chip8.memory[0x201] = 0x2A;
            chip8.memory[0x202] = 0x62;
            chip8.memory[0x203] = 0x3A;
            chip8.memory[0x204] = 0x81;
            chip8.memory[0x205] = 0x24;
            chip8.memory[0x206] = 0x83;
            chip8.memory[0x207] = 0x10;
            
            for (int i = 0; i < 4; ++i) {
                chip8.Cycle();
            }
            
            assert(chip8.registers[0x1] == 42);
            assert(chip8.registers[0x2] == 58);
            assert(chip8.registers[0x3] == 100);
            assert(chip8.pc == 0x208);
            
            std::cout << "  Exercise 13: PASSED" << std::endl;
            testsPassed++;
        } catch (...) {
            std::cout << "  Exercise 13: FAILED" << std::endl;
            testsFailed++;
        }
    }
};

int main() {
    Chip8Tester tester;
    tester.RunAllTests();
    
    return tester.testsFailed > 0 ? 1 : 0;
}
