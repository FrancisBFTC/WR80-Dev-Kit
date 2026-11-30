byte func1() 0x1003 = 'A';
byte func2() 0x1003 = 'B';
byte func3() 0x1003 = 'C';

word i = 0;
word funcs[3] = {&func1, &func2, &func3};

if(1){
	while(1){
		(funcs[i % 3])();
		i = i + 1;
	}
}
