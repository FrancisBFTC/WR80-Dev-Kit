include "..\..\..\Libraries\SYS8\WRX\iosys.w"

byte show_change(auto byte v[]){
    byte a = v[0];
    byte b = v[1];

    print("A=%u B=%u\n", a, b);

    v[0] = v[0] + 50;
    v[1] = v[1] + 60;
}

byte globalv[2] = {10, 20};

if(1){
    byte localv[2] = {30, 40};

    show_change(&globalv);
    show_change(&localv);
	print("G=%u G=%u\n", globalv[0], globalv[1]);
	print("L=%u L=%u\n", localv[0], localv[1]);
}