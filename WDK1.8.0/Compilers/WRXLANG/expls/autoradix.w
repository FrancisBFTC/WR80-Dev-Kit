include "..\..\..\Libraries\SYS8\WRX\iosys.w"
include "..\..\..\Libraries\SYS8\WRX\sort.w"

word numeros[8] = {170, 45, 75, 901, 820, 24, 2, 66};

ShowVector(&numeros, 8);
RadixSort(&numeros, 8);
ShowVector(&numeros, 8);
