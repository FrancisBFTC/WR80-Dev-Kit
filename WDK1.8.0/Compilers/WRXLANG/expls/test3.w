include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word i = 0;
if(1){
	word vector[3] = {10, 40, 50};
	vector[i] = 1000 + vector[i] + vector[i+1] + vector[i+2];
	print("valor: %wu\n", vector[i]);
}

asm {"ED"}