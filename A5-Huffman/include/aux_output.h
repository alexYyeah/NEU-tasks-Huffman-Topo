#pragma once
#include "frequency.h"
#include "huffman_tree.h"
#include <string>
namespace a5 {
void saveCodeTable(const std::string& path,
                   const FrequencyTable& freq,
                   const CodeTable& codes);
}
