#include "TargetListManager.hpp"
#include "TargetList.hpp"
#include <cstddef>

namespace Language {
TargetListManager& TargetListManager::instance(){
    static TargetListManager instance;
    return instance;
}

TargetList* TargetListManager::createTargetList(){
    TargetList* list=new TargetList{};

    for(size_t i;i<TargetLists.size();i++){
        if(TargetLists[i]==nullptr){
            TargetLists[i]=list;
            return list;
        }
    }

    TargetLists.push_back(list);

    return list;
}

TargetList* TargetListManager::getTargetList(size_t id){
    for(TargetList* list:TargetLists)
        if(list->getId()==id)
            return list;

    return nullptr;
}

}