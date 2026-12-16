word testar(global word p){
    return 0;
}

word globalv = 100;

if(1){
    word localv = 200;

    testar(&localv);
    testar(&globalv);
}