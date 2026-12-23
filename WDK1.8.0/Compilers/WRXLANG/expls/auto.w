include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte testar(auto word p){
	*p = *p + 101;
}

word globalv = 100;
if(1){
    word localv = 300;

    testar(&globalv);
    testar(&localv);

    print("GLOBAL = %wu\n", globalv);
    print("LOCAL = %wu\n", localv);
}