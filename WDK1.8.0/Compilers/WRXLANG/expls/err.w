include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte testar(auto word p){
	*p = 100;
	return *p;
}

byte globalv = 200;
if(1){
    byte localv = 0x8C;
	
    byte c0 = testar(&localv);
	print("BYTE = %u\n", c0);
	byte c1 = testar(&globalv);
	print("BYTE = %u\n", c1);
}