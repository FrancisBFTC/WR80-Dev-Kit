include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte testar(local byte v[]){
    byte a = v[0];
    byte b = v[1];
    byte c = v[2];

    print("%u %u %u\n", a, b, c);
}

byte alterar_b(local byte v[], byte i){
    v[0] = v[0] + 50;
    v[1] = v[1] + 60;
	v[2] = 4;
	return v[i + 1] * 2;
}

word alterar_w(global word v[], byte i){
    v[0] = v[0] + 10;
    v[1] = v[1] + 10;
	v[2] = 4;
	return v[i + 1] * 2;
}

word words[3] = {100, 200, 300};
if(1){
    byte bytes[3] = {10, 20, 30};
	print("BYTE: %u\n", alterar_b(&bytes, -1));
	print("WORD: %wu\n", alterar_w(&words, 0));
    testar(&bytes);
}