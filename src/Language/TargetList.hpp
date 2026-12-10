#pragma once
#include <cstddef>
#include <filesystem>
#include <vector>

namespace Language {
class TargetListManager;
class TargetList{
public:

    bool addFile(const char* path);

    std::vector<std::filesystem::path> getFiles();

    size_t getId();

    void print();

private:
    friend class TargetListManager;
    TargetList()=default;

    std::vector<std::filesystem::path> files; 

    size_t id;
};

}