include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word i = 0;
byte vector[5] = {50, 40, 30, 20, 10};
if(1){
	vector[i] = 10 + vector[i] + vector[i+1] + vector[i+2];
	print("valor: %u\n", vector[i]);
	
	i = 0;
	while(i < 5){
		print("%u ", vector[i]);
		i = i + 1;
	}
}
