include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte testar(auto word p){
    word valor = *p;

    byte low = valor & 0xFF;
    byte high = valor >> 8;

    print("HIGH = %x\n", high);
    print("LOW = %x\n", low);
}

word globalv = 511;

if(1){
	word localv = 1023;

	testar(&globalv);
	testar(&localv);
}