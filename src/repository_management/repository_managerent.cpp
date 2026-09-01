#include "repository_managerent.hpp"
#include <git2.h>
#include <git2/clone.h>
#include <iostream>

int getCebeciEngine(){
    git_repository *repo = nullptr;
    int error = git_clone(&repo,"https://github.com/anilDOGAN42/Cebeci-Engine","./Engine",nullptr);

    if (error < 0) {
        const git_error *e = git_error_last();
        std::cerr << "Error: " << (e ? e->message : "Unknown error!") << std::endl;
    } else {
        git_repository_free(repo);
    }

    git_libgit2_shutdown();
    return 0;

}