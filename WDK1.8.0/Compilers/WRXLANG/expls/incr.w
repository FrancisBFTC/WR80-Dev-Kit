include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte a = 10;
byte b = 0;
byte c = 0;

b = a++;
c = ++a;

print("A: %u\n", a);
print("B: %u\n", b);
print("C: %u\n", c++);
print("C: %u\n", c);
