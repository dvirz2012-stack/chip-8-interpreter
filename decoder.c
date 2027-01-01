#include "parser.h"
#include <stdlib.h>
#include <string.h>
#define FONT_START_ADDRESS 0x050

struct CpuState {
    uint16_t reg_i;
    uint16_t reg_pc;
    uint8_t reg_sp;
    uint8_t reg_dt;
    uint8_t reg_st;
    uint16_t stack[16];
    uint8_t memory[4096];
    uint8_t display[64 * 32];
    uint8_t V[16];
    uint8_t keypad[16];
};

static const uint8_t hex_sprites[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0,
    0x20, 0x60, 0x20, 0x20, 0x70,
    0xF0, 0x10, 0xF0, 0x80, 0xF0,
    0xF0, 0x10, 0xF0, 0x10, 0xF0,
    0x90, 0x90, 0xF0, 0x10, 0x10,
    0xF0, 0x80, 0xF0, 0x10, 0xF0,
    0xF0, 0x80, 0xF0, 0x90, 0xF0,
    0xF0, 0x10, 0x20, 0x40, 0x40,
    0xF0, 0x90, 0xF0, 0x90, 0xF0,
    0xF0, 0x90, 0xF0, 0x10, 0xF0,
    0xF0, 0x90, 0xF0, 0x90, 0x90,
    0xE0, 0x90, 0xE0, 0x90, 0xE0,
    0xF0, 0x80, 0x80, 0x80, 0xF0,
    0xE0, 0x90, 0x90, 0x90, 0xE0,
    0xF0, 0x80, 0xF0, 0x80, 0xF0,
    0xF0, 0x80, 0xF0, 0x80, 0x80
};

void init_cpu(struct CpuState *cpu) {
    memset(cpu, 0, sizeof(struct CpuState));
    cpu->reg_pc = 0x200;
    memcpy(cpu->memory + FONT_START_ADDRESS, hex_sprites, sizeof(hex_sprites));
}

void op_00E0(struct CpuState *cpu) {
    for (int i = 0; i < 2048; i++) {
        cpu->display[i] = 0;
    }
}

void op_00EE(struct CpuState *cpu) {
    cpu->reg_pc = cpu->stack[cpu->reg_sp];
    cpu->reg_sp--;
}

void op_1nnn(uint16_t opcode, struct CpuState *cpu) {
    uint16_t nnn = opcode & 0x0FFF;

    cpu->reg_pc = nnn;
}

void op_2nnn(uint16_t opcode, struct CpuState *cpu) {
    uint16_t nnn = opcode & 0x0FFF;

    cpu->reg_sp++;
    cpu->stack[cpu->reg_sp] = cpu->reg_pc;
    cpu->reg_pc = nnn;
}

void op_3xkk(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t kk = opcode & 0x00FF;

    if (cpu->V[x] == kk) {
        cpu->reg_pc += 2;
    }
}

void op_4xkk(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t kk = opcode & 0x00FF;

    if (cpu->V[x] != kk) {
        cpu->reg_pc += 2;
    }
}

void op_5xy0(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    if (cpu->V[x] == cpu->V[y]) {
        cpu->reg_pc += 2;
    }
}

void op_6xkk(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t kk = opcode & 0x00FF;

    cpu->V[x] = kk; 
}

void op_7xkk(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t kk = opcode & 0x00FF;

    cpu->V[x] += kk;
}
  
void op_8xy0(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    cpu->V[x] = cpu->V[y];
}

void op_8xy1(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    cpu->V[x] = cpu->V[x] | cpu->V[y];
}

void op_8xy2(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    cpu->V[x] = cpu->V[x] & cpu->V[y];
}

void op_8xy3(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    cpu->V[x] = cpu->V[x] ^ cpu->V[y];
}

void op_8xy4(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint16_t sum = cpu->V[x] + cpu->V[y];

    cpu->V[0xF] = (sum > 255) ? 1 : 0;
    cpu->V[x] = sum & 0xFF;
}

void op_8xy5(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t not_borrow = (cpu->V[x] > cpu->V[y]) ? 1 : 0;
    
    cpu->V[x] = cpu->V[x] - cpu->V[y];
    cpu->V[0XF] = not_borrow;
}

void op_8xy6(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t lsb = cpu->V[x] & 1;

    cpu->V[x] >>= 1;
    cpu->V[0xF] = lsb;
}

void op_8xy7(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t not_borrow = (cpu->V[y] > cpu->V[x]) ? 1 : 0;

    cpu->V[x] = cpu->V[y] - cpu->V[x];
    cpu->V[0xF] = not_borrow;
}

void op_8xyE(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t msb = (cpu->V[x] >> 7) & 1;

    cpu->V[x] <<= 1;
    cpu->V[0xF] = msb;
}

void op_9xy0(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    if (cpu->V[x] != cpu->V[y]) {
        cpu->reg_pc += 2;
    }
}

void op_Annn(uint16_t opcode, struct CpuState *cpu) {
    uint16_t nnn = opcode & 0x0FFF;

    cpu->reg_i = nnn;
}

void op_Bnnn(uint16_t opcode, struct CpuState *cpu) {
    uint16_t nnn = opcode & 0x0FFF;

    cpu->reg_pc = nnn + cpu->V[0];
}

void op_Cxkk(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t kk = opcode & 0x00FF;
    uint8_t r = rand() % 256;

    cpu->V[x] = kk & r;
}

void op_Dxyn(uint16_t opcode, struct CpuState *cpu) {
    uint8_t n = opcode & 0x000F;
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t start_x = cpu->V[x] % 64;
    uint8_t start_y = cpu->V[y] % 32;
    
    cpu->V[0xF] = 0;

    for (int row = 0; row < n; row++) {
        uint8_t sprite_byte = cpu->memory[cpu->reg_i + row];
        for (int col = 0; col < 8; col++) {
            uint8_t pixel = (sprite_byte & (0x80 >> col)) != 0;
            if (pixel == 1) {
                uint16_t idx = ((start_y + row) % 32) * 64 + ((start_x + col) % 64);
                if (cpu->display[idx] == 1) {
                    cpu->V[0xF] = 1;
                } 
                cpu->display[idx] ^= 1;
            }
        }
    }
}

void op_Ex9E(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t key = cpu->V[x];

    if (cpu->keypad[key] != 0) {
        cpu->reg_pc += 2;
    }
}

void op_ExA1(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t key = cpu->V[x];

    if (cpu->keypad[key] == 0) {
        cpu->reg_pc += 2;
    }
}

void op_Fx07(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;

    cpu->V[x] = cpu->reg_dt;
}

void op_Fx0A(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t key_pressed = 0;

    for (int i = 0; i < 16; i++) {
        if (cpu->keypad[i] != 0) {
            cpu->V[x] = i;
            key_pressed = 1;
            break;
        }
    }

    if (!key_pressed) {
        cpu->reg_pc -= 2;
    }
}

void op_Fx15(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;

    cpu->reg_dt = cpu->V[x];
}

void op_Fx18(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;

    cpu->reg_st = cpu->V[x];
}

void op_Fx1E(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;

    cpu->reg_i += cpu->V[x];
}

void op_Fx29(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;

    cpu->reg_i = FONT_START_ADDRESS + (cpu->V[x] & 0x0F) * 5;
}

void op_Fx33(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t val = cpu->V[x];

    cpu->memory[cpu->reg_i] = val / 100;
    cpu->memory[cpu->reg_i + 1] = (val / 10) % 10;
    cpu->memory[cpu->reg_i + 2] = val % 10;
}

void op_Fx55(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;

    for (int i = 0; i <= x; i++) {
        cpu->memory[cpu->reg_i + i] = cpu->V[i];
    }
}

void op_Fx65(uint16_t opcode, struct CpuState *cpu) {
    uint8_t x = (opcode & 0x0F00) >> 8;

    for (int i = 0; i <= x; i++) {
        cpu->V[i] = cpu->memory[cpu->reg_i + i];
    }
}