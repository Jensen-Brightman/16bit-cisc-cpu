.org 0xc000

b main

nums:
    .word  10, 20, 30, 40, 50
count:
    .word 5
    
main:    
    mov r0, nums  ; r0 = pointer to current element
    mov r1, count 
    mov r1, [r1]  ; r1 = item count
    mov r2, 0     ; r2 = total
    
    b sum_loop
    
sum_loop:
    cmp r1, 0     ; check if we have reached end of array
    beq end
    
    mov r3, [r0]  ; dereference pointer
    add r2, r3, r2; Add to total
    
    add r0, r0, 2 ; inc pointer
    sub r1, r1, 1 ; dec counter
    
    b sum_loop
    
end:
    hlt
