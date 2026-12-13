include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word incrementar(local byte p){
    (*p)++;
}

if(1){
	word numero = 0xFF;

	incrementar(&numero);

	print("RESULTADO: %wu\n", numero);
}