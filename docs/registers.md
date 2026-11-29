# Registers

## Standard Registers

All standard and control registers in this CPU are **16 bits wide**.

| Index | Name | Short Hand | Explanation / Notes |
| --- | --- | --- | --- |
| 0-11 | General Purpose Register | `R0`-`R11` | General purpose registers for arithmetic, logic and temporary storage |
| 12 | Link Register | `LR` | Copies return address into `LR`. Very efficient for leaf functions. If the function being called contains leaf functions, then simply `push LR` before calling it, and `pop LR` before returning. |
| 13 | Frame Pointer | `FP` | *Useful for compilers, but otherwise can be used as a GPR*  |
| 14 | Stack Pointer | `SP` | Points to the top of the stack in memory. Grows downward by two bytes on each `push`. **Writes and then decrements `SP`**. |
| 15 | Program Counter | `PC` | Holds memory address of current instruction. Increments by instruction size automatically. |

## Control Registers

Control registers are **inaccessible** with instructions that use standard registers, like `mov`, `add`, for example. To interact with these registers you can use move from control `mfc` and move to control `mtc` while in **kernel** mode to move them to a standard register.

| Index | Name | Short Hand | Explanation |
| --- | --- | --- | --- |
| 0 | Exception Program Counter | `EPC` | `PC` copied into `EPC` on interrupt, exception or syscall. When OS is done `ERET` is called, copying `EPC` back into `PC` |
| 1 | Exception Flags Backup | `EFB` | Flags copied into `EFB` on interrupt, exception or syscall. When OS is done `ERET` is called, restoring the CPU flags |
| 2 | Exception Cause Register | `CAUSE` | Holds an error code as to why the interrupt happened e.g. syscall, illegal instruction, page fault or segmentation fault |
| 3 | Fault Address Register | `FAR` | Captures target memory address from a memory related fault |
| 4 | Vector Base Register | `VBR` | Points to the physical address at which the interrupt vector table starts (`IVT`) in RAM. This is a list of function pointers to interrupt handlers, where during interrupts or exceptions the hardware calculates `VBR + (cause*2)` to find which to call. |

## Flags

Arithmetic and logic instructions only update flags when the `flags` attribute (`A0`) is set e.g. `add flags r1, r2, 0xff`.

| Name | Short Hand | Explanation |
| --- | --- | --- |
| Zero | `Z` | Set if result of arithmetic or logic operation is zero |
| Negative | `N` | Reflects most significant bit (Bit 15) |
| Carry | `C` | If unsigned addition overflows or if subtraction requires a borrow |
| Overflow | `V` | Set when signed arithmetic exceeds the valid signed range (`-32,768` to `+32,767`) |