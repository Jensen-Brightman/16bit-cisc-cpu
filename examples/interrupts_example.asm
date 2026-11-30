.org 0xc000

b main

interupt_base:
    .word handle_invalid_instr
    .word handle_invalid_priv
    .word handle_segfault
    .word handle_syscall

handle_invalid_instr:
    hlt

handle_invalid_priv:
    hlt

handle_segfault:
    hlt

handle_syscall:
    ; sys call performs r1+r2 and stores it in r3
    add r3, r1, r2

    eret
    
setup_mmu:
    mfl   ; flush TLB 
    mov r0, 0xc ; virtual page 0xc
    mov r1, 0b0000000111110000 ; phsical page 0x30 (ROM)
    pte r0, r1
    ret

setup_control:
    ; set EPC to the LR so we can return to the caller in user mode
    mtc r0, r12 ; r0 represents EPC not GPR0, r12 is the LR
    mov r0, interupt_base
    ; set the VBR
    mtc r4, r0  ; r4 represents VBR mpt GPR4
    
    ; return to the caller in user mode
    eret

main:
    call setup_mmu ; we must setup the MMU as its enabled by eret
    call setup_control
    
    ; we are now in user mode
    mov r1, 3
    mov r2, 4
    sys
    ; r3 now contains 7
    
    hlt ; throws an invalid privilage exception