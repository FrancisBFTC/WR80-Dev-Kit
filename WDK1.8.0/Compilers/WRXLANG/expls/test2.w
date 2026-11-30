include "..\..\..\Libraries\SYS8\WRX\iosys.w"

if(1){
	word i = 0;
	word numeros[3] = {512, 1024, 2048};
	while(i < 3){
		print("NUM %wu: %wu\n", i, numeros[i]);
		i = i + 1;
	}
}

byte x = 8;
word j = 3 << x;
print("Shift: %wu\n", j);