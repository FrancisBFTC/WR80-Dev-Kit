include "..\..\..\Libraries\SYS8\WRX\iosys.w"

if(1){

    byte numeros[4] = {10, 20, 30, 40};
    byte i = 0;

    print("RESULTADO: %u\n", numeros[i++]++);

    print("INDICE: %u\n", i);
    print("VALOR: %u\n", numeros[0]);
}
