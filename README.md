# 16-Bit CISC-Inspired CPU

A custom 16 bit CISC inspired CPU architecture with an MMU, interrupts and user access levels. The project features a C based emulator, a python assembler, and some components modelled in Logisim.

## Architecture Points

- The CPU's Registers are all 16 bit, while the physical address bus is 18 bit allowing for 256kb of total addressable space.
- The CPU has one bank of 16 registers that can be operated on with standard instructions, these registers include: `PC`, `SP`, `FP`, `LR`.
- The CPU has another bank of 5 control registers which cannot be directly operated on, but can be moved to/from the standard bank. This bank includes the vector base register, fault locations and flag backups.
- The ISA consists of 43 instructions, with an attribute driven flag system (`A0-A3`) which define immediate sign and size, specify whether to use carry or set flags, and whether to move a byte or word. The meaning of each of the four attribute bits varies by instruction category.
- The CPU has an MMU using 4kb pages, mapping a 64kb virtual address space (16 pages) to 64 physical pages
- The CPU features user and kernel level access modes with exception handling for invalid instructions, invalid privileges, segmentation faults and system calls. 


## Physical Memory Map

| Address Range | Size | Region |
| :--- | :--- | :--- |
| `0x00000` - `0x2FFFF` | 192kb | Physical RAM (MMU Page Frames) |
| `0x30000` - `0x37FFF` | 32kb | System ROM |
| `0x38000` - `0x3FFFF` | 32kb | Memory Mapped IO (MMIO) |

On reset, the MMU starts disabled and `PC` initializes to `0xC000`, mapping the upper 16kb of virtual address space directly to physical ROM at `0x30000`.

## Repository Structure

```text
├── README.md
├── docs/               # Architecture specifications (ISA, registers, interrupts, control signals)
├── emulator/           # C implementation of the CPU
├── assembler/          # Python assembler
└── hardware/           # Logisim circuit files (.circ)
```
[docs/ISA.md](docs/ISA.md)  
[docs/registers.md](docs/registers.md)  
[docs/interrupts.md](docs/interrupts.md)  
[docs/memory.md](docs/memory.md)  

## Building & Running
The emulator can be opened & built using Visual Studio by selecting `emulator/emulator.slnx`. The resulting executable will read a binary file named `rom.bin` under the same directory. 

## Assembler
Assemble an assembly source file into binary like such:
```bash
python assembler/assembler.py examples/interrupts_example.asm -o emulator/rom.bin
```
`-v` can be used to give a more verbose output and see some notes on how the assembly has been interpreted.