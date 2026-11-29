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

if(1){
	word i = 0;
	word numeros[3] = {512, 1024, 2048};
	while(i < 3){
		print("NUM %d: %wu\n", i, numeros[i]);
		i = i + 1;
	}
}

/*
byte i = 8;
word j = 3 << i;
print("Shift: %wu\n", j);
*/