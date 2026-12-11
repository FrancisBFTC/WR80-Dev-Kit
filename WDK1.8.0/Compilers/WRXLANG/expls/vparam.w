include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word ler(global word p){
	word q = *p;
    return q;
}

//byte executar(){
    word externo = 4096;
	word resultado = ler(&externo);

    print("%wu\n", resultado);
//    return 0;
//}

//executar();