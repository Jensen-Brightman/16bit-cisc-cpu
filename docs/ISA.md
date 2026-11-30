# ISA
- Below is a table containing all 43 instructions, assembly format and how attributes `A0`-`A3` are used. Note that `A0` & `A1` are assigned by the user with `byte`, `flags` or `carry` depending on instruction. `A2` & `A3` are set by the assembler and they specify immediate/index sign and size.  
- Registers are denoted by `Rn` where `R` represents register and `n` is the register index `0-15`, in this case `a`, `b` and `c` are used to denote different registers although you can use the same register more than once in multi argument instructions. `[Rn]` represents accessing a memory location using an address stored in a register, while `[Rn + c]` represents the same except a constant immediate value is added to the register value.  
- Immediate values are denoted with `#` although the assembler doesn't use this form, rather using numbers with no prefix e.g. `123`, or with `0b`/`0x` to specify binary or hexadecimal immediate values. I.e. all of the following are valid immediate values to the assembler: `123`, `0x123`, `0b1101`.  
- Instructions that access memory do so relatively or absolutely. Absolute addressing uses a fixed address, while relative address are an offset from the current instruction. NOTE: all branching instructions that use an immediate are relative, while `CALL` with an immediate uses an absolute address, this is to make function pointers easier.

| Opcode | Kernel/User | Category | Name | ASM | A0 | A1 | A2 | A3 | Relative/Absolute addressing | Notes |
| :---- | :---------- | :--------- | :------------- | :------------------ | :---------------- | :--------- | :---------------- | :--------------------- | :---- | :----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 0 | U | Memory / Registers | OP_MOV_REG | MOV Ra, Rb | Word/Byte | - | - | - | - | The value from register b is moved into register a. If Word/Byte bit is low it will move a whole word, if its high, a byte will be moved, clearing the upper half of the register. |
| 1 | U | Memory / Registers | OP_MOV_IMM | MOV Ra, #b | - | - | Immediate Signed? | Immediate is byte/word | - | - |
| 2 | U | Memory / Registers | OP_LOAD | MOV Ra, [Rb] | Word/Byte | - | - | - | A | Rb is dereferenced and put loaded into Ra. Previous word/byte rules apply. |
| 3 | U | Memory / Registers | OP_LOAD_IDX | MOV Ra, [Rb + #c] | Word/Byte | - | Index Signed? | Index is byte/word? | A | - |
| 4 | U | Memory / Registers | OP_STORE | MOV [Ra], Rb | Word/Byte | - | - | - | A | Rb's value is stored into the dereferenced Ra. Previous word/byte rules apply. |
| 5 | U | Memory / Registers | OP_STORE_IDX | MOV [Ra + #b], Rc | Word/Byte | - | Index Signed? | Index is byte/word? | A | - |
| 6 | U | Memory / Registers | OP_MEM2MEM | MOV [Ra], [Rb] | Word/Byte | - | - | - | A | Rb is dereferenced and loaded, Ra is dereferenced and given this value. Previous word/byte rules apply. |
| 7 | U | Memory / Registers | OP_MEM2MEM_IDX | MOV [Ra], [Rb + #c] | Word/Byte | - | Index Signed? | Index is byte/word? | A | - |
| 8 | K | Control | OP_MTC | MTC CRb, Ra | - | - | - | - | - | Copies the value of Ra into control register "b" |
| 9 | K | Control | OP_MFC | MFC Ra, CRb | - | - | - | - | - | Copies the value of control register "b" into Ra |
| 10 | U | Arithmetic | OP_ADD | ADD Ra, Rb, Rc | Update CPU Flags? | Use Carry? | - | - | - | The sum of Rb, and Rc is calculated, then put in Ra. If word/byte is low, Rb and Rc will be added as words, if high, they will be added as bytes, and stored accordingly, setting the upper half of the register to 0 if bytes are used. Update CPU flags, if not set, will not update CPU flags. Use carry, if high, will add 1 to the first bit in addition if the CPU carry flag is set. |
| 11 | U | Arithmetic | OP_ADD_IMM | ADD Ra, Rb, #c | Update CPU Flags? | Use Carry? | Sign Extension | Immediate is byte/word | - | The sum of Rb, and #c is calculated, then put in Ra. If word/byte is low, Rb and #c will be added as words, if high, they will be added as bytes, and stored accordingly, setting the upper half of the register to 0 if bytes are used. Other flags function the same as previously described |
| 12 | U | Arithmetic | OP_SUB | SUB Ra, Rb, Rc | Update CPU Flags? | Use Carry? | - | - | - | - |
| 13 | U | Arithmetic | OP_SUB_IMM | SUB Ra, Rb, #c | Update CPU Flags? | Use Carry? | Sign Extension | Immediate is byte/word | - | - |
| 14 | U | Arithmetic | OP_AND | AND Ra, Rb, Rc | Update CPU Flags? | - | - | - | - | - |
| 15 | U | Arithmetic | OP_AND_IMM | AND Ra, Rb, #c | Update CPU Flags? | - | Sign Extension | Immediate is byte/word | - | - |
| 16 | U | Arithmetic | OP_OR | OR Ra, Rb, Rc | Update CPU Flags? | - | - | - | - | - |
| 17 | U | Arithmetic | OP_OR_IMM | OR Ra, Rb, #c | Update CPU Flags? | - | Sign Extension | Immediate is byte/word | - | - |
| 18 | U | Arithmetic | OP_NOT | NOT Ra, Rb | Update CPU Flags? | - | - | - | - | - |
| 19 | U | Arithmetic | OP_LSR | LSR Ra, #b | Update CPU Flags? | - | - | - | - | Logical shift right on a register n times given an immediate value **WARNING!** the assembler will accept a 2 byte immediate, however the CPU assumes immediate values here are 1 byte, this WILL cause an error |
| 20 | U | Arithmetic | OP_LSL | LSL Ra, #b | Update CPU Flags? | - | - | - | - | Logical shift left on a register n times given an immediate value **WARNING!** the assembler will accept a 2 byte immediate, however the CPU assumes immediate values here are 1 byte, this WILL cause an error |
| 21 | U | Arithmetic | OP_CMP | CMP Ra, Rb | - | - | - | - | - | Effectively performs `Ra-Rb` without storing the result, but it does update flags regardless, thus `CMP` has no attributes |
| 22 | U | Arithmetic | OP_CMP_IMM | CMP Ra, #b | - | - | Sign Extension | Immediate is byte/word | - | - |
| 23 | U | Interrupt | OP_SYS | SYS | - | - | - | - | - | Saves PC, flags, switches to kernel mode and jumps to the interrupt handler |
| 24 | K | Interrupt | OP_ERET | ERET | - | - | - | - | - | Restores program's PC, flags and switches back to user mode. Preserving and returning register is the responsibility of a software implemented interrupt handler using `VBR + (cause*2)` |
| 25 | K | Interrupt | OP_CLI | CLI | - | - | - | - | - | Disables CPU interrupts |
| 26 | K | Interrupt | OP_STI | STI | - | - | - | - | - | Enables CPU interrupts |
| 27 | K | MMU | OP_MMU_ON | MMUON | - | - | - | - | - | Enable MMU |
| 28 | K | MMU | OP_MMU_OFF | MMUOFF | - | - | - | - | - | Disable MMU |
| 29 | K | MMU | OP_MMU_PTE | PTE Ra, Rb | - | - | - | - | - | Creates a page table entry *(see memory docs)* |
| 30 | K | MMU | OP_MMU_FLUSH | MFL | - | - | - | - | - | Flush the translation look aside buffer (list of page table entries) |
| 31 | U | Branching | OP_BRANCH | B Ra | - | - | - | - | A | Unconditional jump given an absolute address in a register |
| 32 | U | Branching | OP_BRANCH_IMM | B #offset | - | - | Sign Extension | Immediate is byte/word | R | Unconditional jump given a relative immediate offset |
| 33 | U | Branching | OP_BEQ_IMM | BEQ #offset | - | - | Sign Extension | Immediate is byte/word | R | Relative jump IF equal |
| 34 | U | Branching | OP_BNE_IMM | BNE #offset | - | - | Sign Extension | Immediate is byte/word | R | Relative jump IF not equal |
| 35 | U | Branching | OP_BLT_IMM | BLT #offset | - | - | Sign Extension | Immediate is byte/word | R | Relative jump IF less than |
| 36 | U | Branching | OP_BGT_IMM | BGT #offset | - | - | Sign Extension | Immediate is byte/word | R | Relative jump IF greater than |
| 37 | U | Stack | OP_PUSH | PUSH Ra | - | - | - | - | - | Push item onto stack. Stack grows down & writes data before decrementing |
| 38 | U | Stack | OP_POP | POP Ra | - | - | - | - | - | Increases stack pointer, then take item from top of stack and place it in a register |
| 39 | U | Subroutines | OP_CALL | CALL Ra | - | - | - | - | A | Save `PC` to the `LR` (link register) then jump to absolute address in a register |
| 40 | U | Subroutines | OP_CALL_IMM | CALL #a | - | - | - | Immediate is byte/word | A | Save `PC` to the `LR` (link register) then jump to absolute immediate address (**NOT RELATIVE**, useful for function pointers) |
| 41 | U | Subroutines | OP_RET | RET | - | - | - | - | - | Restore `LR` to `PC` |
| 42 | K | Other | OP_HLT | HLT | - | - | - | - | - | Stops the CPU. In the emulator this ends the emulation rather than waiting for a hardware interrupt |
