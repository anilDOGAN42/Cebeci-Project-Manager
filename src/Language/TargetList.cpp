#include "TargetList.hpp"
#include <cstddef>
#include <filesystem>
#include <iostream>
#include <vector>

namespace Language {

bool TargetList::addFile(const char* path){
    if(std::filesystem::exists(path)){
        if(std::filesystem::is_directory(path)){
            return false;
        }

        this->files.push_back(path);

        return true;
    }else {
        return false;
    }
}

void TargetList::print(){
    for(std::filesystem::path path : files)
        std::cout<<"[C++ TargetList::print] "<<path.c_str()<<'\n';
}

size_t TargetList::getId(){
    return this->id;
}

std::vector<std::filesystem::path> TargetList::getFiles(){
    std::vector<std::filesystem::path> ret=files;
    return ret;
}

}