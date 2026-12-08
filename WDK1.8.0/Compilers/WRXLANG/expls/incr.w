include "..\..\..\Libraries\SYS8\WRX\iosys.w"

if(1){
    word numeros[3] = {0x12FE, 0x34FF, 0xAB00};

    print("ANTES: %wu %wu %wu\n",
        numeros[0], numeros[1], numeros[2]);

    print("POSTFIX: %wu\n", numeros[0]++);

    print("DEPOIS: %wu\n", numeros[0]);

    print("PREFIX: %wu\n", ++numeros[1]);

    print("DEPOIS: %wu\n", numeros[1]);

    numeros[2]--;

    print("DECREMENTO: %wu\n", numeros[2]);
}
