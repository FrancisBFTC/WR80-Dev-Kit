include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte escrever(local byte p){
	(*p)++;
}

if(1){
	byte var = 0xFF;
	print("PRE: %u\n", var);
	escrever(&var);
	print("POS: %u\n", var);
}