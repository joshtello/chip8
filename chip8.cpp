#include "chip8.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <random>

// CHIP-8 fontset (each character is 5 bytes, representing 0-F)
const uint8_t FONTSET[80] = {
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

const uint16_t FONTSET_START_ADDRESS = 0x50;
const uint16_t ROM_START_ADDRESS = 0x200;

Chip8::Chip8() {
    // Initialize all memory to zero
    std::memset(memory, 0, sizeof(memory));
    std::memset(V, 0, sizeof(V));
    std::memset(stack, 0, sizeof(stack));
    std::memset(keypad, 0, sizeof(keypad));
    std::memset(video, 0, sizeof(video));

    // Initialize registers
    I = 0;
    pc = ROM_START_ADDRESS;  // Programs start at 0x200
    sp = 0;
    delayTimer = 0;
    soundTimer = 0;

    // Load fontset into memory
    for (unsigned int i = 0; i < 80; ++i) {
        memory[FONTSET_START_ADDRESS + i] = FONTSET[i];
    }
}

void Chip8::loadROM(const std::string& path) {
    // Open the ROM file
    std::ifstream file(path, std::ios::binary | std::ios::ate);

    if (!file.is_open()) {
        std::cerr << "Failed to open ROM file: " << path << std::endl;
        return;
    }

    // Get file size and allocate buffer
    std::streampos size = file.tellg();
    file.seekg(0, std::ios::beg);

    char* buffer = new char[size];

    // Read file into buffer
    file.read(buffer, size);
    file.close();

    // Load ROM into memory starting at 0x200
    for (long i = 0; i < size; ++i) {
        memory[ROM_START_ADDRESS + i] = buffer[i];
    }

    delete[] buffer;

    std::cout << "Loaded ROM: " << path << " (" << size << " bytes)" << std::endl;
}

void Chip8::cycle() {
    // Fetch opcode (2 bytes, big-endian)
    uint16_t opcode = (memory[pc] << 8) | memory[pc + 1];

    // Increment program counter
    pc += 2;

    // Decode and execute opcode
    opcodeDecode(opcode);
}

void Chip8::opcodeDecode(uint16_t opcode) {
    // Extract common opcode components
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t n = opcode & 0x000F;
    uint8_t kk = opcode & 0x00FF;
    uint16_t nnn = opcode & 0x0FFF;

    // Decode based on first nibble
    switch (opcode & 0xF000) {
        case 0x0000:
            switch (opcode & 0x00FF) {
                case 0x00E0:  // 00E0 - CLS - Clear display
                    clearDisplay();
                    break;

                case 0x00EE:  // 00EE - RET - Return from subroutine
                    --sp;
                    pc = stack[sp];
                    break;

                default:
                    // 0NNN - SYS addr (ignored in modern interpreters)
                    break;
            }
            break;

        case 0x1000:  // 1NNN - JP addr - Jump to location nnn
            pc = nnn;
            break;

        case 0x2000:  // 2NNN - CALL addr - Call subroutine at nnn
            stack[sp] = pc;
            ++sp;
            pc = nnn;
            break;

        case 0x3000:  // 3XNN - SE Vx, byte - Skip next instruction if Vx == NN
            if (V[x] == kk) {
                pc += 2;
            }
            break;

        case 0x4000:  // 4XNN - SNE Vx, byte - Skip next instruction if Vx != NN
            if (V[x] != kk) {
                pc += 2;
            }
            break;

        case 0x5000:  // 5XY0 - SE Vx, Vy - Skip next instruction if Vx == Vy
            if (V[x] == V[y]) {
                pc += 2;
            }
            break;

        case 0x6000:  // 6XNN - LD Vx, byte - Set Vx = NN
            V[x] = kk;
            break;

        case 0x7000:  // 7XNN - ADD Vx, byte - Set Vx = Vx + NN
            V[x] += kk;
            break;

        case 0x8000:
            switch (opcode & 0x000F) {
                case 0x0000:  // 8XY0 - LD Vx, Vy - Set Vx = Vy
                    V[x] = V[y];
                    break;

                case 0x0001:  // 8XY1 - OR Vx, Vy - Set Vx = Vx OR Vy
                    V[x] |= V[y];
                    break;

                case 0x0002:  // 8XY2 - AND Vx, Vy - Set Vx = Vx AND Vy
                    V[x] &= V[y];
                    break;

                case 0x0003:  // 8XY3 - XOR Vx, Vy - Set Vx = Vx XOR Vy
                    V[x] ^= V[y];
                    break;

                case 0x0004: {  // 8XY4 - ADD Vx, Vy - Set Vx = Vx + Vy, set VF = carry
                    uint16_t sum = V[x] + V[y];
                    V[0xF] = (sum > 0xFF) ? 1 : 0;
                    V[x] = sum & 0xFF;
                    break;
                }

                case 0x0005:  // 8XY5 - SUB Vx, Vy - Set Vx = Vx - Vy, set VF = NOT borrow
                    V[0xF] = (V[x] > V[y]) ? 1 : 0;
                    V[x] -= V[y];
                    break;

                case 0x0006:  // 8XY6 - SHR Vx - Set Vx = Vx SHR 1
                    V[0xF] = V[x] & 0x1;
                    V[x] >>= 1;
                    break;

                case 0x0007:  // 8XY7 - SUBN Vx, Vy - Set Vx = Vy - Vx, set VF = NOT borrow
                    V[0xF] = (V[y] > V[x]) ? 1 : 0;
                    V[x] = V[y] - V[x];
                    break;

                case 0x000E:  // 8XYE - SHL Vx - Set Vx = Vx SHL 1
                    V[0xF] = (V[x] & 0x80) >> 7;
                    V[x] <<= 1;
                    break;

                default:
                    std::cerr << "Unknown 8XYN opcode: 0x" << std::hex << opcode << std::endl;
                    break;
            }
            break;

        case 0x9000:  // 9XY0 - SNE Vx, Vy - Skip next instruction if Vx != Vy
            if (V[x] != V[y]) {
                pc += 2;
            }
            break;

        case 0xA000:  // ANNN - LD I, addr - Set I = nnn
            I = nnn;
            break;

        case 0xB000:  // BNNN - JP V0, addr - Jump to location nnn + V0
            pc = nnn + V[0];
            break;

        case 0xC000: {  // CXNN - RND Vx, byte - Set Vx = random byte AND NN
            static std::random_device rd;
            static std::mt19937 gen(rd());
            static std::uniform_int_distribution<> dis(0, 255);
            V[x] = dis(gen) & kk;
            break;
        }

        case 0xD000: {  // DXYN - DRW Vx, Vy, nibble - Display n-byte sprite
            uint8_t xPos = V[x] % 64;
            uint8_t yPos = V[y] % 32;
            uint8_t height = n;

            V[0xF] = 0;  // Reset collision flag

            for (uint8_t row = 0; row < height; ++row) {
                uint8_t spriteByte = memory[I + row];

                for (uint8_t col = 0; col < 8; ++col) {
                    uint8_t spritePixel = spriteByte & (0x80 >> col);
                    uint32_t* screenPixel = &video[(yPos + row) * 64 + (xPos + col)];

                    // Sprite pixel is on
                    if (spritePixel) {
                        // Collision detection
                        if (*screenPixel == 0xFFFFFFFF) {
                            V[0xF] = 1;
                        }

                        // XOR the pixel
                        *screenPixel ^= 0xFFFFFFFF;
                    }
                }
            }
            break;
        }

        case 0xE000:
            switch (opcode & 0x00FF) {
                case 0x009E:  // EX9E - SKP Vx - Skip next instruction if key with value Vx is pressed
                    if (keypad[V[x]]) {
                        pc += 2;
                    }
                    break;

                case 0x00A1:  // EXA1 - SKNP Vx - Skip next instruction if key with value Vx is not pressed
                    if (!keypad[V[x]]) {
                        pc += 2;
                    }
                    break;

                default:
                    std::cerr << "Unknown EXNN opcode: 0x" << std::hex << opcode << std::endl;
                    break;
            }
            break;

        case 0xF000:
            switch (opcode & 0x00FF) {
                case 0x0007:  // FX07 - LD Vx, DT - Set Vx = delay timer value
                    V[x] = delayTimer;
                    break;

                case 0x000A: {  // FX0A - LD Vx, K - Wait for a key press, store the value of the key in Vx
                    bool keyPressed = false;
                    for (uint8_t i = 0; i < 16; ++i) {
                        if (keypad[i]) {
                            V[x] = i;
                            keyPressed = true;
                            break;
                        }
                    }
                    // If no key is pressed, repeat this instruction
                    if (!keyPressed) {
                        pc -= 2;
                    }
                    break;
                }

                case 0x0015:  // FX15 - LD DT, Vx - Set delay timer = Vx
                    delayTimer = V[x];
                    break;

                case 0x0018:  // FX18 - LD ST, Vx - Set sound timer = Vx
                    soundTimer = V[x];
                    break;

                case 0x001E:  // FX1E - ADD I, Vx - Set I = I + Vx
                    I += V[x];
                    break;

                case 0x0029:  // FX29 - LD F, Vx - Set I = location of sprite for digit Vx
                    I = 0x50 + (V[x] * 5);
                    break;

                case 0x0033:  // FX33 - LD B, Vx - Store BCD representation of Vx in memory locations I, I+1, I+2
                    memory[I] = V[x] / 100;
                    memory[I + 1] = (V[x] / 10) % 10;
                    memory[I + 2] = V[x] % 10;
                    break;

                case 0x0055:  // FX55 - LD [I], Vx - Store registers V0 through Vx in memory starting at location I
                    for (uint8_t i = 0; i <= x; ++i) {
                        memory[I + i] = V[i];
                    }
                    break;

                case 0x0065:  // FX65 - LD Vx, [I] - Read registers V0 through Vx from memory starting at location I
                    for (uint8_t i = 0; i <= x; ++i) {
                        V[i] = memory[I + i];
                    }
                    break;

                default:
                    std::cerr << "Unknown FXNN opcode: 0x" << std::hex << opcode << std::endl;
                    break;
            }
            break;

        default:
            std::cerr << "Unimplemented opcode: 0x" << std::hex << opcode << std::endl;
            break;
    }
}

void Chip8::clearDisplay() {
    std::memset(video, 0, sizeof(video));
}

