## Memory & Byte Ordering

Byte ordering deicdes the order in which multi byte values are laid out in byte-addressable memory, while CPU registers
hold numeric values logically without changing their meaning.

Note: You can also call Byte ordering endianness.

## Memory addressing basics

Byte-addressable memory:
 - Each address points to 1 byte, which is standard on modern CPUs.
Mutli-byte values:
 - A 16 bit opcode, 32 bit int, or 64 bit pointer spans consecutive addresses, so byte order matters whenever 
 you read or write raw bytes, parse file formats or inspect memory dumps.

## Little endian vs big endian

Let's look at an example:
 - using a 32 bit value `0x12345678` starting at address `0x00`:

Little endian order (least significant byte at lowest address):
 - `0x00` holds `78`.
 - `0x01` holds `56`.
 - `0x02` holds `34`.
 - `0x03` holds `12`.
We see little endian in x_86, x_86-64, RISC-V and default ARM.

Big endian order (most significant byte at the lowest address):
 - `0x00` holds `12`.
 - `0x01` holds `34`.
 - `0x02` holds `56`.
 - `0x03` holds `78`.