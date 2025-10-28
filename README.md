# CHIP-8 Emulator

A CHIP-8 emulator written in C++ using SDL2.

## Requirements

- CMake 3.10 or higher
- C++17 compatible compiler
- SDL2 library

## Installing SDL2

### Windows (MSYS2)
```bash
pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-cmake
```

### Linux (Ubuntu/Debian)
```bash
sudo apt-get install libsdl2-dev cmake
```

### macOS
```bash
brew install sdl2 cmake
```

## Building

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Running

After building, you can run the emulator in several ways:

### Command-line with ROM file

#### Windows
```bash
./chip8-emulator.exe path/to/rom.ch8
```

#### Linux/macOS
```bash
./chip8-emulator path/to/rom.ch8
```

### Drag and Drop
Simply drag a `.ch8` ROM file onto the emulator window while it's running.

### No ROM (just window)
```bash
./chip8-emulator
```

## Controls

The CHIP-8 keypad is mapped to your keyboard:

```
CHIP-8 Keypad:      Keyboard:
1 2 3 C             1 2 3 4
4 5 6 D             Q W E R
7 8 9 E             A S D F
A 0 B F             Z X C V
```

## Features

- ✅ Full CHIP-8 CPU implementation
- ✅ 640×320 window (64×32 pixels scaled 10×)
- ✅ Display rendering with sprite drawing
- ✅ Keyboard input (16-key keypad)
- ✅ Command-line ROM loading
- ✅ Drag-and-drop ROM loading
- ✅ 700 Hz CPU cycle rate
- ✅ 60 Hz timer system (delay and sound timers)
- ✅ Audio beep when sound timer is active
- ✅ Collision detection (VF register)

## Implemented Opcodes

**Complete CHIP-8 instruction set (35 opcodes):**

### Control Flow
- `00E0` - Clear screen
- `00EE` - Return from subroutine
- `1NNN` - Jump to address NNN
- `2NNN` - Call subroutine at NNN
- `BNNN` - Jump to address NNN + V0

### Conditional Skip
- `3XNN` - Skip next if VX == NN
- `4XNN` - Skip next if VX != NN
- `5XY0` - Skip next if VX == VY
- `9XY0` - Skip next if VX != VY

### Register Operations
- `6XNN` - Set VX = NN
- `8XY0` - Set VX = VY
- `8XY1` - Set VX = VX OR VY
- `8XY2` - Set VX = VX AND VY
- `8XY3` - Set VX = VX XOR VY
- `8XY4` - Set VX = VX + VY (with carry flag)
- `8XY5` - Set VX = VX - VY (with borrow flag)
- `8XY6` - Set VX = VX >> 1 (shift right)
- `8XY7` - Set VX = VY - VX (with borrow flag)
- `8XYE` - Set VX = VX << 1 (shift left)
- `7XNN` - Add NN to VX

### Memory and Index Register
- `ANNN` - Set I = NNN
- `FX1E` - Add VX to I
- `FX29` - Set I to font sprite location for digit VX
- `FX33` - Store BCD representation of VX at I, I+1, I+2
- `FX55` - Store V0-VX in memory starting at I
- `FX65` - Load V0-VX from memory starting at I

### Random
- `CXNN` - Set VX = random byte AND NN

### Display
- `DXYN` - Draw 8xN sprite at (VX, VY)

### Input
- `EX9E` - Skip next if key VX is pressed
- `EXA1` - Skip next if key VX is not pressed
- `FX0A` - Wait for key press, store in VX

### Timers
- `FX07` - Set VX = delay timer
- `FX15` - Set delay timer = VX
- `FX18` - Set sound timer = VX


