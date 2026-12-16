FrequencyTable count_frequency(const bytes& data) {
    FrequencyTable freq{};         
    for (unsigned char c : data) {  
        ++freq[c];                 
    }
    return freq;                   
}
