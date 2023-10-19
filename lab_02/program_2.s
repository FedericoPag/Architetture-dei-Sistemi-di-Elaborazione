# start
.data
vi:   .double   34.2, 16.5, 2.3, 44.1, 25.7, 67.9, 80.6, 11.9, 36.8, 29.5, 63.3
      .double   46.8, 93.2, 56.3, 90.3, 13.9, 60, 38, 73.8, 83.1, 68.7, 40.8
      .double   94.3, 64.5, 31.5, 61.1, 27.7, 42.4, 76.2, 71.2
vw:   .double   87.4, 71.8, 73.6, 86.2, 48.1, 82.5, 87.5, 15.4, 72.7, 74.3, 2.8
      .double   96.9, 17.4, 35.1, 10.8, 32.6, 76.6, 16.9, 34.1, 79.8, 23.2, 73.6
      .double   58.4, 4.1, 91.5, 9.6, 31.1, 52.1, 50.2, 56.9
b:    .double   0xab
y:    .space    8
.text
main:
    l.d F1, b(R0)            # F!: y sum counter
    dadd R1, R0, R0          # R1: index of loop
    daddi R2, R0, 240        # R2: n. of cycles
    
    loop:
        l.d F3, vi(R1)      # F3: (R1+1)-th value of i
        l.d F4, vw(R1)      # F4: (R1+1)-th value of w
        mul.d F5, F3, F4
        add.d F1, F1, F5
        daddi R1, R1, 8
        bne R1, R2, loop 

    s.d F1, y(R0)
    ld R6, y(R0)            # R6: y double value
    dsll R6, R6, 31
    daddi R1, R0, 0x7FF     # R1: constant it needs to be different
    dsll R6, R6, 21
    and R6, R6, R1
    bne R6, R1, end
    ld R0, y(R0)
    end:
        HALT
# end