#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <iomanip>
#include <cstddef>
#include <limits>
#include <fstream>
#include <stdexcept>

#include "input.h"

//函数在命名空间 a5 中，调用函数示例 a5::textToBytes(text)
namespace a5{

    //人工输入模块
    std::vector<std::uint8_t> textToBytes(
        const std::string& text
    ){
        std::vector<std::uint8_t> data;

        data.reserve(text.size());

        for (unsigned char c : text) {
            data.push_back(c);
        }
        return data;
    }

    
    //文件输入模块
    std::vector<std::uint8_t> readFile(
        const std::string& path
    ){
        //1.采用二进制模式读取文件内容
        std::ifstream file(path, std::ios::binary); 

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
        std::vector<std::uint8_t> data;

        const auto byteCount {
            static_cast<std::uintmax_t> (size)
        };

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
    std::vector<std::uint8_t> generateRandomData(
        const std::string& charset
    );

}
