#include "frequency.h"
namespace a5 {
FrequencyTable count_frequency(const Bytes& data){
    FrequencyTable freq{};   /
    for(Byte c : data) ++freq[c];
    return freq;
}
} // namespace a5
