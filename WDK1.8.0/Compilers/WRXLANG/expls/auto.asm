 JP __main

globalv:
 DW 100

__main:
 PUSHB
 PUSHS
 POPB

 PUSH R0
 STD 0x01
 JZ endif_0
 STD 2
 SSP
 STD 0xC8
 LD R0
 CDR
 PUSHD
 STL R0
 LD R2
 STD 3
 SBW
 POPD
 LD R2
 STD 2
 SBW
 STD 0x80
 PUSHD
 STD 2
 PUSHD
 CALL testar
 LD R0
 STD -2
 SSP
 STL R0
 STD -2
 SSP
endif_0:
 JP __end

testar:
 PUSHB
 PUSHS
 POPB

 PUSH R0

 STD 5
 ABP
 PUSHD
 STD 4
 ABP
 STD 0x80
 LD R1
 POPD
 AND R1
 JZ @+7
 ED
 STD 2
 JP @+5
 ED
 STD 1
 JP __testar_end

__testar_end:

 POP R0

 POPB
 RET

__end:

The file 'auto.hex' was compiled successfully with 257 bytes!