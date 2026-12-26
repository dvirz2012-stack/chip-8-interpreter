# CHIP-8 Interpreter

A minimal CHIP-8 interpreter written from scratch in pure C, implemented directly from [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM).

## Architecture

The virtual machine state lives inside `struct CpuState`:

| Component | Details |
| :--- | :--- |
| **Memory** | 4 KB RAM (`memory[4096]`), ROMs loaded at `0x200` |
| **Registers** | 16 × 8-bit general-purpose (`V0`–`VF`), 16-bit index (`reg_i`), 16-bit program counter (`reg_pc`) |
| **Stack** | 16 × 16-bit addresses with 8-bit stack pointer (`reg_sp`) |
| **Display** | 64 × 32 monochrome pixel buffer (`display[64 * 32]`) |

## Instruction Coverage

- **Implemented:** `00E0`, `00EE`, `1nnn`, `2nnn`, `3xkk`, `4xkk`, `5xy0`, `6xkk`, `8xy0`–`8xy7`, `8xyE`, `9xy0`, `Annn`, `Bnnn`, `Cxkk`
- **In progress:** `7xkk`, `Dxyn`, `Ex9E` / `ExA1`, `Fx*`

Edge cases like `x == 0xF` register collisions during arithmetic and bitshift operations (`8xy4`, `8xy5`, `8xy6`, `8xy7`, `8xyE`) are handled by capturing flags before mutating `Vx` / writing `VF` last.

## Building & Running

```bash
gcc -Wall -Wextra -std=c11 main.c parser.c -o chip8
./chip8 <path-to-rom>
```
## All code written completely alone, only me and my brain.
