#include "chip8.h"

// ============================================
// Fontset - 16 characters (0-F), each 5 bytes
// ============================================
const uint8_t fontset[Chip8::FONTSET_SIZE] = {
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

// ============================================
// EXERCISE 2: Constructor - Initialize system
// ============================================
Chip8::Chip8()
    : randGen(std::chrono::system_clock::now().time_since_epoch().count())
{
    // TODO: Initialize PC to START_ADDRESS (0x200)
    pc = START_ADDRESS;
    
    // TODO: Initialize other registers to 0
    // (Already done via {} initialization in header)
    
    // TODO: Load fontset into memory starting at FONTSET_START_ADDRESS (0x50)
    for (unsigned int i = 0; i < FONTSET_SIZE; ++i) {
        memory[FONTSET_START_ADDRESS + i] = fontset[i];
    }
    
    // TODO: Initialize random byte distribution (0-255)
    randByte = std::uniform_int_distribution<uint8_t>(0, 255U);
}

// ============================================
// EXERCISE 2: Load ROM into memory
// ============================================
void Chip8::LoadROM(const char* filename) {
    // TODO: Open file in binary mode
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    
    if (file.is_open()) {
        // TODO: Get file size
        std::streampos size = file.tellg();
        char* buffer = new char[size];
        
        // TODO: Read file contents
        file.seekg(0, std::ios::beg);
        file.read(buffer, size);
        file.close();
        
        // TODO: Copy ROM data into memory starting at 0x200
        for (long i = 0; i < size; ++i) {
            memory[START_ADDRESS + i] = buffer[i];
        }
        
        // TODO: Free buffer
        delete[] buffer;
    }
}

// ============================================
// EXERCISE 13: Function pointer table initialization
// ============================================
void Chip8::InitializeTables() {
    // TODO: Initialize all tables with OP_NULL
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
    
    // TODO: Set up table[0x0] to dispatch to table0
    // TODO: Set up table[0x8] to dispatch to table8
    // TODO: Set up table[0xE] to dispatch to tableE
    // TODO: Set up table[0xF] to dispatch to tableF
    
    // TODO: Map each opcode to its implementation function
    // See Exercise 13 for complete implementation
}

// ============================================
// EXERCISE 3: Fetch-Decode-Execute Cycle
// ============================================
void Chip8::Cycle() {
    // TODO: Fetch opcode from memory
    opcode = memory[pc] << 8 | memory[pc + 1];
    
    // TODO: Increment PC by 2 (before execution)
    pc += 2;
    
    // TODO: Decode and execute using function pointer tables
    // (See Exercise 13 for complete implementation)
    std::cout << "Executing opcode: 0x" << std::hex << std::uppercase << opcode << std::endl;
    
    // TODO: Update timers
    if (delayTimer > 0) --delayTimer;
    if (soundTimer > 0) { if (soundTimer == 1) std::cout << "BEEP!" << std::endl; --soundTimer; }
}

// ============================================
// EXERCISE 4: Basic opcodes (CLS, RET)
// ============================================
void Chip8::OP_00E0() {
    // TODO: Clear the entire video buffer to 0
    // Hint: Use memset(video, 0, sizeof(video));
    memset(video, 0, sizeof(video));
}

void Chip8::OP_00EE() {
    // TODO: Return from subroutine
    // 1. Decrement stack pointer
    // 2. Set PC to stack[sp]
    --sp;
    pc = stack[sp];
}

void Chip8::OP_NULL() {
    // Do nothing - handles invalid opcodes
    std::cout << "Unknown opcode: 0x" << std::hex << std::uppercase << opcode << std::endl;
}

// ============================================
// EXERCISE 5: Control flow (JP, CALL, SE, SNE)
// ============================================
void Chip8::OP_1nnn() {
    // TODO: Jump to address NNN
    uint16_t address = GetNNN();
    pc = address;
}

void Chip8::OP_2nnn() {
    // TODO: Call subroutine at NNN
    // 1. Push current PC onto stack
    uint16_t address = GetNNN();
    stack[sp] = pc;
    // 2. Increment stack pointer
    ++sp;
    // 3. Set PC to NNN
    pc = address;
}

void Chip8::OP_3xkk() {
    // TODO: Skip next instruction if Vx == kk
    // uint8_t Vx = GetX();
    // uint8_t byte = GetNN();
    // if (registers[Vx] == byte) { pc += 2; }
}

void Chip8::OP_4xkk() {
    // TODO: Skip next instruction if Vx != kk
    // uint8_t Vx = GetX();
    // uint8_t byte = GetNN();
    // if (registers[Vx] != byte) { pc += 2; }
}

void Chip8::OP_5xy0() {
    // TODO: Skip next instruction if Vx == Vy
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // if (registers[Vx] == registers[Vy]) { pc += 2; }
}

void Chip8::OP_9xy0() {
    // TODO: Skip next instruction if Vx != Vy
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // if (registers[Vx] != registers[Vy]) { pc += 2; }
}

// ============================================
// EXERCISE 6: Load and Add
// ============================================
void Chip8::OP_6xkk() {
    // TODO: Set Vx = kk
    // uint8_t Vx = GetX();
    // uint8_t byte = GetNN();
    // registers[Vx] = byte;
}

void Chip8::OP_7xkk() {
    // TODO: Set Vx = Vx + kk (no carry flag affected)
    // uint8_t Vx = GetX();
    // uint8_t byte = GetNN();
    // registers[Vx] += byte;
}

// ============================================
// EXERCISE 7-8: Arithmetic and Logic
// ============================================
void Chip8::OP_8xy0() {
    // TODO: Set Vx = Vy
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // registers[Vx] = registers[Vy];
}

void Chip8::OP_8xy1() {
    // TODO: Set Vx = Vx OR Vy
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // registers[Vx] |= registers[Vy];
}

void Chip8::OP_8xy2() {
    // TODO: Set Vx = Vx AND Vy
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // registers[Vx] &= registers[Vy];
}

void Chip8::OP_8xy3() {
    // TODO: Set Vx = Vx XOR Vy
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // registers[Vx] ^= registers[Vy];
}

void Chip8::OP_8xy4() {
    // TODO: Add Vx and Vy, store in Vx
    // Set VF = 1 if carry (result > 255), else 0
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // uint16_t sum = registers[Vx] + registers[Vy];
    // if (sum > 255) { registers[0xF] = 1; } else { registers[0xF] = 0; }
    // registers[Vx] = sum & 0xFF;
}

void Chip8::OP_8xy5() {
    // TODO: Subtract Vy from Vx, store in Vx
    // Set VF = 1 if NOT borrow (Vx >= Vy), else 0
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // if (registers[Vx] > registers[Vy]) { registers[0xF] = 1; } else { registers[0xF] = 0; }
    // registers[Vx] -= registers[Vy];
}

void Chip8::OP_8xy6() {
    // TODO: Shift Vx right by 1
    // Set VF = LSB of Vx before shift
    // uint8_t Vx = GetX();
    // registers[0xF] = registers[Vx] & 0x1;
    // registers[Vx] >>= 1;
}

void Chip8::OP_8xy7() {
    // TODO: Set Vx = Vy - Vx
    // Set VF = 1 if NOT borrow (Vy >= Vx), else 0
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // if (registers[Vy] > registers[Vx]) { registers[0xF] = 1; } else { registers[0xF] = 0; }
    // registers[Vx] = registers[Vy] - registers[Vx];
}

void Chip8::OP_8xyE() {
    // TODO: Shift Vx left by 1
    // Set VF = MSB of Vx before shift
    // uint8_t Vx = GetX();
    // registers[0xF] = (registers[Vx] & 0x80) >> 7;
    // registers[Vx] <<= 1;
}

// ============================================
// EXERCISE 9: Memory operations
// ============================================
void Chip8::OP_Annn() {
    // TODO: Set index register to address NNN
    // uint16_t address = GetNNN();
    // index = address;
}

void Chip8::OP_Bnnn() {
    // TODO: Jump to address V0 + NNN
    // uint16_t address = GetNNN();
    // pc = registers[0] + address;
}

void Chip8::OP_Cxkk() {
    // TODO: Set Vx = random byte AND kk
    // uint8_t Vx = GetX();
    // uint8_t byte = GetNN();
    // registers[Vx] = randByte(randGen) & byte;
}

void Chip8::OP_Fx1E() {
    // TODO: Add Vx to index register
    // uint8_t Vx = GetX();
    // index += registers[Vx];
}

void Chip8::OP_Fx29() {
    // TODO: Set I to font sprite location for digit Vx
    // Font characters start at 0x50, each is 5 bytes
    // uint8_t Vx = GetX();
    // uint8_t digit = registers[Vx];
    // index = FONTSET_START_ADDRESS + (5 * digit);
}

void Chip8::OP_Fx33() {
    // TODO: Store BCD representation of Vx at I, I+1, I+2
    // uint8_t Vx = GetX();
    // uint8_t value = registers[Vx];
    // memory[index] = value / 100;
    // memory[index + 1] = (value / 10) % 10;
    // memory[index + 2] = value % 10;
}

void Chip8::OP_Fx55() {
    // TODO: Store registers V0 through Vx into memory starting at I
    // uint8_t Vx = GetX();
    // for (uint8_t i = 0; i <= Vx; ++i) {
    //     memory[index + i] = registers[i];
    // }
}

void Chip8::OP_Fx65() {
    // TODO: Load registers V0 through Vx from memory starting at I
    // uint8_t Vx = GetX();
    // for (uint8_t i = 0; i <= Vx; ++i) {
    //     registers[i] = memory[index + i];
    // }
}

// ============================================
// EXERCISE 10: Draw sprite
// ============================================
void Chip8::OP_Dxyn() {
    // TODO: Draw sprite at (Vx, Vy) with height n
    // Sprites are 8 pixels wide, n pixels tall
    // Sprite data starts at memory[index]
    // Set VF = 1 if collision occurs
    // uint8_t Vx = GetX();
    // uint8_t Vy = GetY();
    // uint8_t height = opcode & 0x000F;
    // uint8_t xPos = registers[Vx] % VIDEO_WIDTH;
    // uint8_t yPos = registers[Vy] % VIDEO_HEIGHT;
    // registers[0xF] = 0;
    // for (unsigned int row = 0; row < height; ++row) {
    //     uint8_t spriteByte = memory[index + row];
    //     for (unsigned int col = 0; col < 8; ++col) {
    //         uint8_t spritePixel = spriteByte & (0x80 >> col);
    //         uint32_t* screenPixel = &video[(yPos + row) * VIDEO_WIDTH + (xPos + col)];
    //         if (spritePixel) {
    //             if (*screenPixel == 0xFFFFFFFF) { registers[0xF] = 1; }
    //             *screenPixel ^= 0xFFFFFFFF;
    //         }
    //     }
    // }
}

// ============================================
// EXERCISE 11: Input and Timers
// ============================================
void Chip8::OP_Ex9E() {
    // TODO: Skip next instruction if key Vx is pressed
    // uint8_t Vx = GetX();
    // uint8_t key = registers[Vx];
    // if (keypad[key]) { pc += 2; }
}

void Chip8::OP_ExA1() {
    // TODO: Skip next instruction if key Vx is NOT pressed
    // uint8_t Vx = GetX();
    // uint8_t key = registers[Vx];
    // if (!keypad[key]) { pc += 2; }
}

void Chip8::OP_Fx0A() {
    // TODO: Wait for key press, store key in Vx
    // If no key is pressed, decrement PC by 2 to repeat this instruction
    // uint8_t Vx = GetX();
    // for (uint8_t i = 0; i < 16; ++i) {
    //     if (keypad[i]) { registers[Vx] = i; return; }
    // }
    // pc -= 2;
}

void Chip8::OP_Fx07() {
    // TODO: Set Vx = delay timer value
    // uint8_t Vx = GetX();
    // registers[Vx] = delayTimer;
}

void Chip8::OP_Fx15() {
    // TODO: Set delay timer = Vx
    // uint8_t Vx = GetX();
    // delayTimer = registers[Vx];
}

void Chip8::OP_Fx18() {
    // TODO: Set sound timer = Vx
    // uint8_t Vx = GetX();
    // soundTimer = registers[Vx];
}
