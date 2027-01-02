       LEA R1, LITERA
       LDR R0, R1, #0
       OUT
       JSR URMATOAREA
       OUT
       JSR URMATOAREA
       OUT
       HALT
URMATOAREA ADD R0, R0, #1
       RET
LITERA .FILL x41
