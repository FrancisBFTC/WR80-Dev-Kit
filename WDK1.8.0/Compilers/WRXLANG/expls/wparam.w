include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte escrever(local byte p){
	word q = 4097;
	*p = q;
}

if(1){
	word var = 1000;
	print("PRE: %wu\n", var);
	escrever(&var);
	print("POS: %wu\n", var);
}