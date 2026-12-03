include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte numeros[2] = {170, 66};

byte TestNestedVector(){
	byte exp = 1;
	byte i = 1;
    byte valor = numeros[i];
	byte divisao = valor / exp;
	byte resto = divisao;
	resto = resto % 10;
	print("Resto: %u\n", resto);
}

TestNestedVector();