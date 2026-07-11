.section .text
.global main

main:
    li a0, 1            
    la a1, message      
    li a2, 6            
    li a7, 16           
    ecall               

    li a0, 0            
    li a7, 2            
    ecall

.section .rodata
message:
    .string "Hello\n"
