include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte show_change(auto word v[]){
    word a = v[0];
    word b = v[1];

    print("A=%wu B=%wu\n", a, b);

    ++v[0];
    ++v[1];
}

word globalv[2] = {100, 200};

if(1){
    word localv[2] = {300, 400};

    show_change(&globalv);
    show_change(&localv);
	print("G=%wu G=%wu\n", globalv[0], globalv[1]);
	print("L=%wu L=%wu\n", localv[0], localv[1]);
}