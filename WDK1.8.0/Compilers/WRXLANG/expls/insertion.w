include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte vector[5] = {50, 40, 30, 20, 10};
byte InsertionSort(byte size){
	byte i = 1;
	byte j = 0;
	byte key = 0;
	while(i < size){
		key = vector[i];
		j = i;
		
		while(j > 0 && vector[j - 1] > key){
			vector[j] = vector[j - 1];
			j = j - 1;
		}
		
		vector[j] = key;
		i = i + 1;
	}
}


byte ShowVector(byte size){
	byte i = 0;
	while(i < 5){
		print("%d ", vector[i]);
		i = i + 1;
	}
	print("\n");
}


ShowVector(5);
InsertionSort(5);
ShowVector(5);
