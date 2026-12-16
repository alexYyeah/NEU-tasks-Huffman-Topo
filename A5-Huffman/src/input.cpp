#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <fstream>
#include <filesystem>
#include <random>
#include <optional>

#include "input.h"

//函数在命名空间 a5 中，调用函数示例 a5::textToBytes(text)
namespace a5{

    void checkFileSize(
        std::uintmax_t size,
        std::uintmax_t limit
    ){
        if(size > limit){
            throw std::length_error("超过应用层大小限制");
        }
    }

    //人工输入模块
    Bytes textToBytes(
        const std::string& text
    ){
        Bytes data;

        checkFileSize(text.size());
        data.reserve(text.size());

        for (unsigned char c : text) {
            data.push_back(c);
        }
        return data;
    }

    
    //文件输入模块
    Bytes readFile(
        const std::string& path,
        std::uintmax_t limit
    ){
        if(path.find('\0') != std::string::npos){
            throw std::invalid_argument("路径含空字符");
        }
        //1.采用二进制模式读取文件内容
        std::ifstream file(std::filesystem::u8path(path), std::ios::binary);

        if(!file){
            throw std::runtime_error(
                "无法打开文件" + path
            );
        }

        //2.定位文件末尾
        file.seekg(0,std::ios::end);

        if (!file){
            throw std::runtime_error(
                "无法定位文件末尾" + path
            );
        }

        //3.获取文件大小
        const std::streamoff size {file.tellg()};

        if (size < 0){
            throw std::runtime_error(
                "无法获取文件大小" + path
            );
        }

        //4.检查文件大小是否超出可表示范围
        Bytes data;

        const auto byteCount {
            static_cast<std::uintmax_t> (size)
        };

        checkFileSize(byteCount,limit);

        if (byteCount > data.max_size() ||
            byteCount > static_cast<std::uintmax_t>(
                std::numeric_limits<std::streamsize>::max()
            )
        ){
            throw std::length_error(
                "文件过大" + path
            );
        }

        //5.移动回到文件开头
        file.seekg(0,std::ios::beg);

        if (!file){
            throw std::runtime_error(
                "无法定位文件开头" + path
            );
        }

        //6.创建对应长度的 vector
        data.resize(
            static_cast<std::size_t> (byteCount)
        );

        if(data.empty()){
            return data;
        }

        //7.批量读取
        const auto count {
            static_cast<std::streamsize>(byteCount)
        };

        file.read(
            reinterpret_cast<char*>(data.data()),
            count
        );

        //8.检查读取结果，返回字节数组
        if(!file || file.gcount() != count){
            throw std::runtime_error(
                "文件读取不完整" + path
            );
        }

        return data;

    }

    
        //随机数字模块
        Bytes generateRandomData(
        std::size_t length,
        const std::string& charset,
        std::optional<std::uint32_t> seed
    ) {
        // 1. 检查字符池是否合法
        if (charset.empty()) {
            throw std::invalid_argument("字符集不能为空");
        }
    
        // 2. 创建动态顺序存储容器
        Bytes data;
    
        // 3. 检查长度范围
        checkFileSize(length);
        if (length > data.max_size()) {
            throw std::length_error("生成长度过大");
        }
    
        // 4. 处理空数据
        if (length == 0) {
            return data;
        }
    
        // 5. 确定随机种子
        const std::uint32_t actualSeed = seed
            ? *seed
            : static_cast<std::uint32_t>(
                std::random_device{}()
            );
    
        // 6. 创建随机数引擎
        std::mt19937 engine{actualSeed};
    
        // 7. 创建随机下标分布
        std::uniform_int_distribution<std::size_t> dist(
            0, charset.size() - 1
        );
    
        // 8. 建立指定长度的顺序存储空间
        data.resize(length);
    
        // 9. 遍历顺序结构并赋值
        for (std::size_t i = 0; i < length; ++i) {
    
            const std::size_t index = dist(engine);
    
            data[i] = static_cast<std::uint8_t>(
                charset[index]
            );
        }
    
        return data;
    }

}
