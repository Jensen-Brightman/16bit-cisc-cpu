.org 0xc000

b main

setup_mmu:
    ; Flush TLB so no leftover pages are still marked valid.
    mfl
    
    ; We map virutal page c to physical frame 48. 
    ; This preserves the ROM mapping at 0xc000 so 
    ; execution can continue seamlessly when the MMU
    ; is enabled.
    mov r0, 0xc ; virtual page c
    ; 0b0000000 1(U) 1(W) 1(V) 110000(Frame 48)
    mov r1, 0b0000000111110000
    pte r0, r1
    
    ; Map virtual page 0xf to physical frame 56 (0x38000),
    ; the first 4 KB page of MMIO.
    mov r0, 0xf ; virtual page f
    ; 0b0000000 1(U) 1(W) 1(V) 111000(Frame 56)
    mov r1, 0b0000000111111000
    pte r0, r1
        
    ret

main:  
    call setup_mmu
    
    mmuon
    
    ; Write 0xABCD to the first word of MMIO.
    ; virtual 0xF000 -> physical 0x38000.
    mov r0, 0xf000
    mov r2, 0xabcd
    mov [r0], r2

    hlt 