     ADD R0, R0, #15
     ADD R0, R0, #15
     ADD R0, R0, #15
     ADD R0, R0, #15
     ADD R0, R0, #5    ; R0 = 'A'
     ADD R1, R1, #5    ; de cate ori
LOOP OUT
     ADD R0, R0, #1
     ADD R1, R1, #-1
     BRp LOOP
     HALT
