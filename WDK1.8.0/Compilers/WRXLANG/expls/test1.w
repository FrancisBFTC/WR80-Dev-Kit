/*
byte func1() 0x1003 = 'A';
byte func2() 0x1003 = 'B';
byte func3() 0x1003 = 'C';

word funcs[3] = {&func1, &func2, &func3};
byte i = 0;

while(1){
	(funcs[i % 3])();
	i = i + 1;
}
*/

include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte i = 0;
if(1){
	word numeros[3] = {512, 1024, 2048};
	print("NUM 0: %wu\n", numeros[i]);
	print("NUM 1: %wu\n", numeros[1]);
	print("NUM 2: %wu\n", numeros[2]);
}
