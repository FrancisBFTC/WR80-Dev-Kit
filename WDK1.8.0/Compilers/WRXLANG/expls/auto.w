//include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte testar(auto word p){
	return *p;
}

word globalv = 100;

if(1){
    word localv = 200;

    testar(&localv);
    testar(&globalv);
	//print("Val: %wu\n", localv);
}