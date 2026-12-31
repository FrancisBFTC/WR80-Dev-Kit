byte RadixSort(auto word vec[], byte size){
	word maior = vec[0];
	word exp = 1;
	word saida[8] = {0,0,0,0,0,0,0,0};
	
	byte i = 1;
	while(i < size){
		if(vec[i] > maior)
			maior = vec[i];
		i = i + 1;
	}
	
	while((maior / exp) > 0){
		byte contagem[10] = {0,0,0,0,0,0,0,0,0,0};
		i = 0;
		while(i < size){
			word digito = (vec[i] / exp) % 10;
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
			byte digito = (vec[i] / exp) % 10;
			contagem[digito] = contagem[digito] - 1;
			byte pos = contagem[digito];
			saida[pos] = vec[i];
		}

		i = 0;
		while(i < size){
			vec[i] = saida[i];
			i = i + 1;
		}

		exp = exp * 10;
	}
}


byte ShowVector(auto word vec[], byte size){
	byte i = 0;
	while(i < size){
		print("%wu ", vec[i]);
		i = i + 1;
	}
	print("\n");
}