#pragma once
#include <cassert>
#include <chrono>
#include <filesystem>
#include <stdexcept>
#include <string>

template<class Error, class F>
void expect(F fn){
    try{
        fn();
    }catch(const Error&){
        return;
    }
    throw std::runtime_error("未按预期拒绝非法输入");
}

struct TempDir {
    std::filesystem::path path;
    explicit TempDir(const std::string& name){
        auto stamp=std::chrono::steady_clock::now().time_since_epoch().count();
        path=std::filesystem::temp_directory_path()/(name+std::to_string(stamp));
        if(!std::filesystem::create_directory(path)){
            throw std::runtime_error("测试目录已存在");
        }
    }
    std::string file(const std::string& name) const{
        return (path/name).string();
    }
    ~TempDir(){
        std::error_code ec;
        std::filesystem::remove_all(path,ec);
    }
};
