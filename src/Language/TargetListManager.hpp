#pragma once

#include "TargetList.hpp"
#include <vector>
namespace Language {

class TargetListManager{
public:
    static TargetListManager& instance();

    [[nodiscard]]TargetList* createTargetList();

    [[nodiscard]]TargetList* getTargetList(size_t id);

private:

    std::vector<TargetList*> TargetLists;

};

}