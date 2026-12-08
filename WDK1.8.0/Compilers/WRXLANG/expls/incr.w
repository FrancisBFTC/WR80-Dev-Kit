include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word vector[5] = {500, 400, 300, 200, 100};
if(1){
	byte i = 5;
	while(i != 0){
		print("%wu ", vector[--i]);
	}
}
