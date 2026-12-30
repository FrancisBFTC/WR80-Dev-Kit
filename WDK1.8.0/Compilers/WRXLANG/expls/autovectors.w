include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte testar(global word v[]){
    word a = v[0];
    word b = v[1];

    print("%wu %wu\n", a, b);
}

word globalv[2] = {100, 200};

if(1){
    word localv[2] = {300, 400};

    testar(&globalv);
    //testar(&localv);
}