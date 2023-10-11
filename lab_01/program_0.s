; start
.data
    v1: .byte 1, 2, 6, -3, 11, 9, 10, -1, 10, 9, 11, -3, 6, 2, 1
    v2: .byte 4, 7, -10, 3, 11, 9, 7, 6, 4, 7, -3, 11, 9 ,11, -3
    v3: .byte 17, 7, -1, 9, 22, 5, -1, 9, -1, 5, 22, 9, -1, 7, 17
    f1: .space 1
    f2: .space 1
    f3: .space 1
    v4: .space 15
.text
main:
    dadd R1, R0, R0     ; R1 = $t0
    daddi R6, R0, 15    ; R6 = $t7
    for:
        sb R0, v4(R0)
        daddi R1, R1, 1
        bne R1, R6, for

    daddi R7, R0, v1    ; R7 = $a0
    jal isPalindrome
    sb R8, f1(R0)           ; R8 = $v0
    
    beqz R8, next1
    dadd R1, R0, R0 
    for1:
        lb R9, 0(R7)
        sb R9, v4(R1)
        daddi R7, R7, 1
        daddi R1, R1, 1
        bne R1, R6, for1

    next1:
    daddi R7, R0, v2
    jal isPalindrome
    sb R8, f2(R0)

    beqz R8, next2
    for2:
        lb R9, 0(R7)
        lb R10, v4(R1)
        dadd R9, R9, R10
        sb R9, v4(R1)
        daddi R7, R7, 1
        daddi R1, R1, 1
        bne R1, R6, for2

    next2:
    daddi R7, R0, v3
    jal isPalindrome
    sb R8, f3(R0)

    beqz R8, next3
    dadd R1, R0, R0
    for3:
        lb R9, 0(R7)
        lb R10, v4(R1)
        dadd R9, R9, R10
        sb R9, v4(R1)
        daddi R7, R7, 1
        daddi R1, R1, 1
        bne R1, R6, for3

    next3:

HALT        ; end main


isPalindrome:
    daddi R8, R0, 1
    dadd R2, R7, R0     ; R2 = $t1
    daddi R3, R7, 14    ; R3 = $t2

    loop:
        lb R4, 0(R2)    ; R4 = $t3    
        lb R5, 0(R3)    ; R5 = $t4
        daddi R2, R2, 1       ; increment pointer to vector
        daddi R3, R3, -1      ; decrement inverse pointer to vector
        beq R2, R3, finish
        beq R4, R5, loop
    
    daddi R8, R8, -1
    finish:
    jr $ra

; end