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
 PUSHB
 PUSHS
 POPB
 STD 8
 SBP
 POPB
 PUSHD
 STL R0
 STD globalv::8
 PUSHD
 STD globalv::0
 PUSHD
 CALL testar
 LD R0
 STD -2
 SSP
 PUSHB
 PUSHS
 POPB
 STD 8
 SBP
 POPB
 PUSHD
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

 STD 0::8
 LD R2
 STD 0
 JP __testar_end

__testar_end:
 LD R0
 STD 4
 SBW
 STL R0

 POP R0

 POPB
 RET

__end:

The file 'auto.hex' was compiled successfully with 310 bytes!