#include "help.hpp"
#include <iostream>

static char helpMessage[]=
"\
help h:\n\
\tOpens help menu.\n\n\
init:\n\
\tInitializes Cebeci-Engine for current folder.\n\n\
";

int printHelp(){
    std::cout<<helpMessage;
    return 0;
}