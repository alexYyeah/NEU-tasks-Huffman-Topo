#pragma once
#include "frequency.h"

namespace a5 {
Bytes BitStringToBytes(const std::string& bits,int& pad);
std::string BytesToBitString(const Bytes& bytes,int pad);
}
