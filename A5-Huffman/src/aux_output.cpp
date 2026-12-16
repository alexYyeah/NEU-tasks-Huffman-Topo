#include "aux_output.h"
#include "file_format.h"
#include <iomanip>
#include <sstream>
#include <locale>
#include <stdexcept>
namespace a5 {
void saveCodeTable(const std::string& path, const FrequencyTable& freq, const CodeTable& codes) {
    std::ostringstream text;
    text.imbue(std::locale::classic());
    text << "Symbol\tFrequency\tCode\tLength\n";
    for (std::size_t i = 0; i < freq.size(); ++i) {
        if (freq[i] == 0) continue;
        if (codes[i].empty() || codes[i].find_first_not_of("01") != std::string::npos) {
            throw std::invalid_argument("invalid code");
        }
        text << "0x" << std::hex << std::uppercase
             << std::setw(2) << std::setfill('0') << i
             << std::dec << '\t' << freq[i] << '\t'
             << codes[i] << '\t' << codes[i].size() << '\n';
    }
    if (!text) throw std::runtime_error("cannot format code table");
    const auto content = text.str();
    const std::vector<std::uint8_t> bytes(content.begin(), content.end());
    writeFile(path, bytes);
}
}
