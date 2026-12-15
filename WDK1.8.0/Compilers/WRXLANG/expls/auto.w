include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte testar(word p){
	*p = *p + 1;
}

word globalv = 100;

if(1){
    word localv = 100;

    testar(&localv);
    testar(&globalv);
	print("%wu\n", localv);
	print("%wu", globalv);
}
