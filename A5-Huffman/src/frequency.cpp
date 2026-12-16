void CountFrequence(const string &text,int freq[]){
    for(int i=0;i<256;i++){
        freq[i]=0;
    }
    for(unsigned char c:text){
        freq[c]++;
    }
}
