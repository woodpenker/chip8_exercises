# CHIP-8 Emulator Development Exercises

This repository contains a structured learning path to help you master CHIP-8 emulator development. Each exercise builds upon the previous one, gradually introducing new concepts and implementations.

## Overview

The exercises are organized into 6 phases:

1. **Foundation (Exercises 1-3)**: Class structure, initialization, and fetch-decode-execute cycle
2. **Basic Opcodes (Exercises 4-6)**: CLS, RET, JP, CALL, SE, SNE, LD, ADD
3. **Arithmetic & Logic (Exercises 7-8)**: All arithmetic operations with carry/borrow flags
4. **Memory & Display (Exercises 9-10)**: Memory operations and sprite drawing
5. **Input & Timers (Exercises 11-12)**: Keyboard input and timer handling
6. **Integration (Exercises 13-14)**: Complete function pointer table and real ROM testing

## Files Structure

```
chip8_exercises/
├── README.md              # This file
├── PLAN.md                # Detailed learning plan
├── Makefile              # Build system
├── chip8.h               # Header file (complete)
├── chip8.cpp             # Implementation (with exercises)
├── main.cpp              # Simple test harness
└── tests/
    ├── test_all.cpp      # Complete test suite
    ├── test_exercise1.cpp
    ├── test_exercise2.cpp
    └── ... (more test files)
```

## How to Use

### Step 1: Understand the Exercise

Each exercise in `chip8.cpp` contains:
- A description of what to implement
- Commented-out code hints
- Expected behavior

### Step 2: Implement the Code

Uncomment and complete the code in `chip8.cpp` for each exercise. The hints are provided as comments.

### Step 3: Compile and Test

```bash
# Build the test suite
make test

# Or build individual tests
make test1  # Exercise 1
make test2  # Exercise 2
```

### Step 4: Verify Your Implementation

Run the tests to verify your implementation:
```bash
./chip8_tests
```

## Example Exercise

Here's how to complete Exercise 1:

1. Open `chip8.cpp`
2. Find the Exercise 1 section
3. Uncomment and complete the code:

```cpp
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
```

4. Compile and test:
```bash
make test1
```

## CHIP-8 Reference

### Registers
- **V0-VF**: 16 general-purpose 8-bit registers
- **I**: 16-bit index register
- **PC**: 16-bit program counter
- **SP**: 8-bit stack pointer

### Memory
- **0x000-0x1FF**: Reserved (interpreter)
- **0x050-0x0A0**: Font sprites
- **0x200-0xFFF**: Program ROM and work RAM

### Opcodes (34 total)
| Opcode | Description |
|--------|-------------|
| 00E0   | CLS - Clear display |
| 00EE   | RET - Return from subroutine |
| 1nnn   | JP addr - Jump to address |
| 2nnn   | CALL addr - Call subroutine |
| 3xkk   | SE Vx, byte - Skip if Vx == kk |
| 4xkk   | SNE Vx, byte - Skip if Vx != kk |
| 5xy0   | SE Vx, Vy - Skip if Vx == Vy |
| 6xkk   | LD Vx, byte - Set Vx = kk |
| 7xkk   | ADD Vx, byte - Set Vx = Vx + kk |
| 8xy0   | LD Vx, Vy - Set Vx = Vy |
| 8xy1   | OR Vx, Vy - Set Vx = Vx OR Vy |
| 8xy2   | AND Vx, Vy - Set Vx = Vx AND Vy |
| 8xy3   | XOR Vx, Vy - Set Vx = Vx XOR Vy |
| 8xy4   | ADD Vx, Vy - Set Vx = Vx + Vy, VF = carry |
| 8xy5   | SUB Vx, Vy - Set Vx = Vx - Vy, VF = NOT borrow |
| 8xy6   | SHR Vx - Set Vx = Vx >> 1, VF = LSB |
| 8xy7   | SUBN Vx, Vy - Set Vx = Vy - Vx, VF = NOT borrow |
| 8xyE   | SHL Vx - Set Vx = Vx << 1, VF = MSB |
| 9xy0   | SNE Vx, Vy - Skip if Vx != Vy |
| Annn   | LD I, addr - Set I = nnn |
| Bnnn   | JP V0, addr - Jump to V0 + nnn |
| Cxkk   | RND Vx, byte - Set Vx = random byte AND kk |
| Dxyn   | DRW Vx, Vy, n - Draw sprite |
| Ex9E   | SKP Vx - Skip if key Vx is pressed |
| ExA1   | SKNP Vx - Skip if key Vx is not pressed |
| Fx07   | LD Vx, DT - Get delay timer |
| Fx0A   | LD Vx, K - Wait for key press |
| Fx15   | LD DT, Vx - Set delay timer |
| Fx18   | LD ST, Vx - Set sound timer |
| Fx1E   | ADD I, Vx - Set I = I + Vx |
| Fx29   | LD F, Vx - Set I = font sprite address |
| Fx33   | LD B, Vx - Store BCD of Vx |
| Fx55   | LD [I], Vx - Store V0-Vx to memory |
| Fx65   | LD Vx, [I] - Load V0-Vx from memory |

## Resources

- [Austin Morlan's CHIP-8 Tutorial](https://austinmorlan.com/posts/chip8_emulator/)
- [Multigesture's CHIP-8 Guide](https://multigesture.net/articles/how-to-write-an-emulator-chip-8-interpreter/)
- [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [CHIP-8 Opcode List (Wikipedia)](https://en.wikipedia.org/wiki/CHIP-8#Opcode_table)

## Tips

1. **Start small**: Complete one exercise at a time
2. **Test frequently**: Run tests after each exercise
3. **Debug with cout**: Add print statements to see what's happening
4. **Use a debugger**: GDB or IDE debugger can help trace execution
5. **Compare with reference**: Use the test ROMs to verify your implementation

## Next Steps

After completing all exercises:
1. Add SDL2 for graphics display
2. Add keyboard input handling
3. Implement proper timing (~500 Hz)
4. Test with real CHIP-8 games
5. Consider adding Super CHIP-8 extensions

## License
GPL-3.0 license
