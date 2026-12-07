include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word a = 10;
word b = 0;

b = a++ + ++a;

print("A: %wu\n", a);
print("B: %wu\n", b);
