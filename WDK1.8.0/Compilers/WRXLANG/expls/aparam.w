include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word increment_local(local byte p){
    (*p)++;
}

word increment_global(global word p){
	(*p)++;
}

if(1){
	word number = 255;
	increment_local(&number);
	print("RESULT 1: %wu\n", number);
}

word number = 255;
increment_global(&number);
print("RESULT 2: %wu\n", number);