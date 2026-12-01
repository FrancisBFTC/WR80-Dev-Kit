include "../../../Libraries/SYS8/WRX/float.w"

word A = 0x3C00;
word B = 0x3800;
word C = fadd(A, B);
word D = fsub(A, B);
print_float_16(fadd(fadd(C, D), B));


