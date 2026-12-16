bool compress(const string& srcPath, const string& hufPath){
  
    vector<uint8_t> bytes;
    try{
        bytes=a5::readFileBytes(srcPath);
    }catch(const exception& e){
        cerr<<"源文件打开失败："<<e.what()<<endl;
        return false;
    }
    string raw(bytes.begin(),bytes.end());

    int freq[256]={0};
    CountFrequence(raw,freq);

    HuffmanTree tree=BuildHuffmanT(freq);         
    string codes[256];
    for(int i=0;i<256;i++){codes[i]="";}
    GenCode(tree,tree.root,"",codes);

    // 编码得到01串
    string bitStr=EnCode(raw,codes);
    int pad=0;
    vector<uint8_t> packData=BitStringToBytes(bitStr,pad);

    // 用乙的 HufHeader + writeHufFile（overwrite=true 对接原覆盖语义）
    a5::HufHeader header;
    for(int i=0;i<256;i++){header.freq[i]=freq[i];}
    header.pad=pad;
    header.dataSize=packData.size();
    try{
        a5::writeHufFile(hufPath,header,packData,true);
    }catch(const exception& e){
        cerr<<"压缩输出失败："<<e.what()<<endl;
        return false;
    }

    cout<<"压缩完成，输出："<<hufPath<<endl;
    return true;
}

// 解压
bool decompress(const string& hufPath, const string& outPath){
    // 模块6：改用乙的 readHufFile 读头+数据+校验
    a5::HufHeader header;
    vector<uint8_t> packBytes;
    try{
        a5::readHufFile(hufPath,header,packBytes);
    }catch(const exception& e){
        cerr<<"huf 文件读取失败："<<e.what()<<endl;
        return false;
    }

    int freq[256];
    for(int i=0;i<256;i++){freq[i]=header.freq[i];}
    HuffmanTree tree=BuildHuffmanT(freq);
    string text="";
    if(tree.root!=-1){
        string bits=BytesToBitString(packBytes,header.pad);
        text=DeCode(bits,tree);
    }
    ofstream fout(outPath,ios::binary);
    if(!fout.is_open()){
        cerr<<"解压输出文件打开失败"<<endl;
        return false;
    }
    fout.write(text.data(),text.size());
    fout.close();

    cout<<"解压完成，输出："<<outPath<<endl;
    return true;
}
