.data
    v1: .double 34.2, 16.5, 2.3, 44.1, 25.7, 67.9, 80.6, 11.9
        .double 36.8, 29.5, 63.3, 46.8, 93.2, 56.3, 90.3, 13.9
        .double 60, 38, 73.8, 83.1, 68.7, 40.8, 94.3, 64.5
        .double 31.5, 61.1, 27.7, 42.4, 76.2, 71.2, 7, 92.2
        .double 23.5, 22.3, 28.5, 14.4, 37.8, 54.2, 67.6, 75.5
        .double 97.1, 28.9, 11.6, 24.9, 50.5, 97.5, 81.4, 26.9
        .double 48.1, 95.5, 55.3, 35.1, 42.4, 74.5, 65.5, 63.5
        .double 84.4, 12.2, 66.8, 82.8, 51.8, 28.5, 78.1, 49.3
    v2: .double 87.4, 71.8, 73.6, 86.2, 48.1, 82.5, 87.5, 15.4
        .double 72.7, 74.3, 2.8, 96.9, 17.4, 35.1, 10.8, 32.6
        .double 76.6, 16.9, 34.1, 79.8, 23.2, 73.6, 58.4, 4.1
        .double 91.5, 9.6, 31.1, 52.1, 50.2, 56.9, 4.1, 87
        .double 75.1, 99.4, 12, 86, 69.9, 3.4, 83.6, 53.9
        .double 91.6, 23.8, 62.1, 89.2, 81.9, 93.4, 5.7, 25.7
        .double 8.3, 76, 40.9, 45.3, 95.2, 90.9, 64.1, 71.9
        .double 58.6, 7.1, 51.5, 64.7, 92.8, 6.5, 95.6, 67.9
    v3: .double 97.7, 91.2, 52, 39, 65.1, 26.8, 93.1, 19.1
        .double 26.1, 57.3, 80.5, 85.3, 3.2, 31.6, 70.4, 37.6
        .double 26.8, 96.4, 48.8, 56.7, 57.8, 7.3, 83.6, 80.2
        .double 97.6, 19.3, 59.1, 51.2, 78, 42.5, 92.4, 9.1
        .double 19.3, 19, 91.9, 80.4, 52.5, 62, 86, 64.6
        .double 63, 50.2, 83.3, 19.1, 45.1, 49.9, 63.8, 92.3
        .double 28, 82.9, 8.1, 82.7, 97.2, 43.2, 71.2, 85.2
        .double 27.9, 36.7, 16.4, 97.9, 4.1, 75.9, 27.6, 7.3
    v4: .double 70.5, 24, 93.1, 56.6, 83.1, 47.8, 87.1, 47.3
        .double 52.8, 10.1, 79.1, 33, 76.2, 75.4, 38.5, 88.8
        .double 96.4, 98.5, 25.5, 42.7, 48.8, 13.9, 53.1, 57.1
        .double 34.6, 42.5, 69.7, 70.8, 31.8, 29.5, 53.3, 91.9
        .double 30.8, 26.3, 67.1, 88.5, 29.5, 92.1, 61.7, 92.2
        .double 19, 44.3, 87.5, 97.7, 73.4, 31.4, 42, 43.4
        .double 73, 86.3, 13.4, 81.1, 9.8, 45.7, 70.3, 67
        .double 26, 82.7, 49.2, 74.1, 68.3, 75, 88, 83.8
    v5: .space 512
    v6: .space 512
    v7: .space 512
.text

# R1: const condition of for cycle
# R10: m
# R2: index
# F1: shifted R5
# F2: p
# F7: k
# R3: value of comparison
# F3, F4, F5, F6 are the i-th value of vectors v1,...,v4
# R4: and result
# R5: temporary register for operations
# other used F8, R7, R8
# values for v5, v6, v7: F11, F12, F13

main: 
    daddi R1, R0, 64      
    daddi R10, R0, 1      
    daddi R2, R0, 0      
    daddi R3, R0, 1
    daddi R11, R0, 0
for: 
    l.d F3, v1(R11)
    l.d F4, v2(R11)
    l.d F5, v3(R11)
    l.d F6, v4(R11)
    and R4, R2, R3
    beqz R4, even

    dmul R5, R10, R2
    mtc1 R5, F1
    cvt.d.l F1, F1
    div.d F2, F3, F1
    daddi R5, R0, 2
    #dsllv R7, R7, R5
    cvt.l.d F8, F6
    mtc1 R8, F8
    #ddiv R8, R8, R7
    dsrav R8, R8, R2
    mfc1 R8, F7
    cvt.l.d F7, F7
    j next

even:
    dsllv R5, R10, R2
    mtc1 R5, F1
    cvt.d.l F1, F1
    mul.d F2, F1, F3
    cvt.l.d F1, F2
    mfc1 R10, F1

next:
    # v5 calc
    mul.d F11, F2, F4
    add.d F11, F11, F5
    add.d F11, F11, F6
    # v6 calc
    add.d F8, F7, F3
    div.d F12, F11, F8
    # v7 calc
    add.d F8, F4, F5
    mul.d F13, F12, F8 

    s.d F11, v5(R11)
    s.d F12, v6(R11)
    s.d F13, v7(R11)

    daddi R2, R2, 1
    daddi R11, R11, 8
    bne R2, R1, for 
    
HALT
# end