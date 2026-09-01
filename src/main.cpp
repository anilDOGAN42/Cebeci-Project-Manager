#include <cstring>
#include <git2/common.h>
#include <git2/global.h>
#include <help.hpp>
#include <init.hpp>
#include <repository_managerent.hpp>

int main(int argc,char** argv){

    git_libgit2_init();

    if(argc<2){
        printHelp();
        return 0;
    }
    if(argc>=2){
        if(!strcmp(argv[1], "help") || !strcmp(argv[1], "h")){
            printHelp();
            return 0;
        }
        if(!strcmp(argv[1], "init")){
            initCebeciEngine();
            return 0;
        }
    }
    
    printHelp();
    return 0;
}