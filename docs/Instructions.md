## Chip-8 Instructions

 - `nnn` or `addr` - A 12-bit value, the lowest 12 bits of the instruction
 - `n` or `nibble` - A 4-bit value, the lowest 4 bits of the instruction
 - `x` - A 4-bit value, the lower 4 bits of the high byte of the instruction
 - `y` - A 4-bit value, the upper 4 bits of the low byte of the instruction
 - `kk` or `byte` - An 8-bit value, the lowest 8 bits of the instruction

## Standard Chip-8 Instructions

 - `0nnn - SYS addr` - Jump to a machine code routine at `nnn`. This instruction is only used on the old computers which Chip-8 was originally implemented. It is ignored by modern interpreters.
 - `00E0 - CLS` - Clear the display.
 - `00EE - RET` - Return from a subroutine.
 - `1nnn - JP addr` - Jump to location nnn.
 - `2nnn - CALL addr` - Call subroutine at nnn.
 - `3xkk - SE Vx, byte` - Skip next instruction if Vx = kk.
 - `4xkk - SNE Vx, byte` - Skip next instruction if Vx != kk.
 - `5xy0 - SE Vx, Vy` - Skip next instruction if Vx = Vy
 - `6xkk - LD Vx, byte` - Set Vx = kk.
 - `7xkk - ADD Vx, byte` - Set Vx = Vx + kk.
 - `8xy0 - LD Vx, Vy` - Set Vx = Vy.
 - `8xy1 - OR Vx, Vy` - Set Vx = Vx OR Vy.
 - `8xy2 - AND Vx, Vy` - Set Vx = Vx AND Vy. 
 - `8xy3 - XOR Vx, Vy` - Set Vx = Vx XOR Vy.
 - `8xy4 - ADD Vx, Vy` - Set Vx = Vx + Vy, set VF = carry.
 - `8xy5 - SUB Vx, Vy` - Set Vx = Vx - Vy, set VF = NOT borrow.
 - `8xy6 - SHR Vx {, Vy}` - Set Vx = Vx SHR 1.
 - `8xy7 - SUBN Vx, Vy` - Set Vx = Vy - Vx, set VF = NOT borrow.
 - `8xyE - SHL Vx {, Vy}` - Set Vx = Vx SHL 1.