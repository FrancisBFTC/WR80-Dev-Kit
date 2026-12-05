include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word numeros[8] = {170, 45, 75, 901, 820, 24, 2, 66};
byte RadixSort(byte size){
	word maior = numeros[0];
	word exp = 1;
	word saida[8] = {0,0,0,0,0,0,0,0};
	
	byte i = 1;
	while(i < size){
		if(numeros[i] > maior)
			maior = numeros[i];
		i = i + 1;
	}
	
	while((maior / exp) > 0){
		byte contagem[10] = {0,0,0,0,0,0,0,0,0,0};
		i = 0;
		while(i < size){
			word digito = (numeros[i] / exp) % 10;
			contagem[digito] = contagem[digito] + 1;
			i = i + 1;
		}
		
		i = 1;
		while(i < 10){
			contagem[i] = contagem[i] + contagem[i - 1];
			i = i + 1;
		}
		
		i = size;
		while(i > 0){
			i = i - 1;
			byte digito = (numeros[i] / exp) % 10;
			contagem[digito] = contagem[digito] - 1;
			byte pos = contagem[digito];
			saida[pos] = numeros[i];
		}

		i = 0;
		while(i < size){
			numeros[i] = saida[i];
			i = i + 1;
		}

		exp = exp * 10;
	}
}


byte ShowVector(byte size){
	byte i = 0;
	while(i < size){
		print("%wu ", numeros[i]);
		i = i + 1;
	}
	print("\n");
}


ShowVector(8);
RadixSort(8);
ShowVector(8);
