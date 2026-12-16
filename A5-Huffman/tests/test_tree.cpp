#include "query.h"
#include "test_support.h"
#include <limits>

int main(){
    a5::FrequencyTable freq{};
    a5::HuffmanTree tree{};
    auto codes=a5::rebuildCodeTable(freq,tree);
    assert(tree.root==-1 && a5::DeCode("",tree).empty());
    expect<std::invalid_argument>([&]{a5::DeCode("1",tree);});
    a5::CountFrequence(std::string("A\0A",3),freq);
    assert(freq[65]==2 && freq[0]==1);
    a5::CountFrequence("AAAABBC",freq);
    codes=a5::rebuildCodeTable(freq,tree);
    assert(codes[65]=="1" && codes[66]=="01" && codes[67]=="00");
    assert(a5::EnCode("AAAABBC",codes)=="1111010100");
    assert(a5::query_code(codes,66)=="01" && !a5::query_code(codes,68));
    assert(a5::query_frequency(freq,65)==4 && !a5::query(freq,codes,68));
    assert(a5::query(freq,codes,67)->code.size()==2);
    expect<std::invalid_argument>([&]{a5::DeCode("0",tree);});
    expect<std::invalid_argument>([&]{a5::DeCode("10x",tree);});
    expect<std::invalid_argument>([&]{a5::EnCode("D",codes);});

    auto changed=a5::update_frequency(freq,67,0,tree);
    assert(changed.changed && changed.codes[67].empty() && freq[67]==1);
    auto added=a5::increment_frequency(changed.frequencies,66,1,tree);
    assert(added.frequencies[66]==3);
    auto same=a5::increment_frequency(added.frequencies,66,0,tree);
    assert(!same.changed && same.codes==added.codes);
    auto one=a5::decrement_frequency(added.frequencies,66,3,tree);
    assert(one.codes[65]=="0" && a5::DeCode("0000",tree)=="AAAA");
    expect<std::invalid_argument>([&]{a5::DeCode("1",tree);});
    auto empty=a5::decrement_frequency(one.frequencies,65,4,tree);
    assert(tree.root==-1 && a5::query_all(empty.frequencies,empty.codes).empty());

    // 等权时先选编号小的结点，对 256 个等频符号逐位核对
    freq.fill(1);
    codes=a5::rebuildCodeTable(freq,tree);
    auto list=a5::query_all(freq,codes);
    assert(list.size()==256 && tree.nodecount==511);
    for(int i=0;i<256;i++){
        assert(list[i].ch==i && codes[i].size()==8);
        for(int j=0;j<8;j++){
            assert(codes[i][j]=='0'+((i>>(7-j))&1));
        }
    }

    // 叶子和合并出的父结点等权，叶子编号更小
    freq={1,1,2};
    codes=a5::rebuildCodeTable(freq,tree);
    assert(codes[2]=="0" && codes[0]=="10" && codes[1]=="11");
    const auto top=std::numeric_limits<std::uint64_t>::max();
    freq={top-1,1};
    codes=a5::rebuildCodeTable(freq,tree);
    assert(tree.nodes[tree.root].frequence==top);
    expect<std::overflow_error>([&]{a5::increment_frequency(freq,0,2,tree);});
    expect<std::overflow_error>([&]{a5::update_frequency(freq,1,2,tree);});
    expect<std::underflow_error>([&]{a5::decrement_frequency(freq,1,2,tree);});
    a5::CodeTable after{};
    a5::GenCode(tree,tree.root,"",after);
    assert(freq[0]==top-1 && freq[1]==1 && codes==after);
    assert(tree.nodes[tree.root].frequence==top);
}
