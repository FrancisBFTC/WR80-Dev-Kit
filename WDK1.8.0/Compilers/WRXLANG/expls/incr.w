include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte numeros[3] = {10, 20, 30};
if(1){

    print("ANTES: %u %u %u\n",
        numeros[0], numeros[1], numeros[2]);

    print("POSTFIX: %u\n", numeros[0]++);

    print("DEPOIS: %u\n", numeros[0]);

    print("PREFIX: %u\n", ++numeros[1]);

    print("DEPOIS: %u\n", numeros[1]);

    numeros[2]--;

    print("DECREMENTO: %u\n", numeros[2]);
}
