include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word numeros[3] = {1000, 2000, 3000};
byte i = 0;

print("POST: %wu\n", numeros[i++]++);
print("VAL: %wu\n", numeros[0]);

print("PRE: %wu\n", ++numeros[++i]);
print("VAL: %wu\n", numeros[2]);
