# Interrupts

## Interrupt Types
| Index | Name | Explanation |
| --- | --- | --- |
| 0 | Invalid Instruction | When instruction opcode is unknown |
| 1 | Invalid Privileges | When a kernel level instruction runs in user mode |
| 2 | Segmentation Fault | When a program accesses a page without permission, or when a page doesn't exist |
| 3 | System Call | When a program calls `sys` |

## Interrupt Handling
1. Flags saved (`EFB`), PC saved (`EPC`) & fault address if the interrupt is a segmentation fault (`FAR`).
2. Cause saved (`CAUSE`).
3. Kernel mode enabled.
4. MMU disabled.
5. Hardware jumps to the address stored at `VBR + (CAUSE * 2)` (VBR: vector base register).

Each of these locations hold a 2 byte function pointer to their respective interrupt handler.

Because `VBR` is 16-bit we cannot point to anywhere in the addressable memory space. Instead an exception disables the MMU, allowing for the `VBR` to point to the first 48kb of RAM or the first 16kb of ROM, setting the `VBR` to somewhere after `0xc000` is usual practice as this is where the ROM sits. Note that any user programs that yield to a kernel level routine must be careful when occupying the first 48kb of RAM, as this region may be altered while the MMU is disabled for interrupt handling.