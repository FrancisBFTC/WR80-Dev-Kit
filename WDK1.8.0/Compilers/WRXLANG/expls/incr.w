include "..\..\..\Libraries\SYS8\WRX\iosys.w"

word test(word a){
    return a++;
}

word b = 101;
b = test(b);

print("RESULT: %wu\n", b);