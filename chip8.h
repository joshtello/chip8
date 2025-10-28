#ifndef CHIP8_H
#define CHIP8_H

#include <cstdint>
#include <string>

class Chip8 {
public:
    // Constructor
    Chip8();

    // Public methods
    void loadROM(const std::string& path);
    void cycle();
    void clearDisplay();

    // Public member variables for easy access
    uint8_t memory[4096];
    uint8_t V[16];              // V registers (V0-VF)
    uint16_t I;                 // Index register
    uint16_t pc;                // Program counter
    uint16_t stack[16];         // Stack
    uint8_t sp;                 // Stack pointer
    uint8_t delayTimer;         // Delay timer
    uint8_t soundTimer;         // Sound timer
    uint8_t keypad[16];         // Keypad state
    uint32_t video[64 * 32];    // Video memory (64x32 pixels)

private:
    void opcodeDecode(uint16_t opcode);
};

#endif // CHIP8_H


