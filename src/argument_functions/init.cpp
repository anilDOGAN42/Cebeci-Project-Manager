#include "init.hpp"
#include "repository_managerent.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <git2.h>

namespace fs = std::filesystem;

int initCebeciEngine() {
    if (!fs::exists("./Engine/")) {
        getCebeciEngine();
        std::cout << "Engine downloaded!\n";
    }
    fs::create_directories("./Engine/build");

    if (fs::exists("./Engine/Dependencies.cmake")) {
        fs::remove("./Engine/Dependencies.cmake");
    }
    fs::copy("./Engine/Build Configuration Files/Dependencies.cmake", "./Engine/Dependencies.cmake");

    if (!fs::exists("./Engine/CMakeLists.txt")) {
        fs::copy("./Engine/Build Configuration Files/Library Generating CMake/LibGeneratingCmake.cmake", "./Engine/CMakeLists.txt");
    }

    if (!fs::exists("./Temp/Glfw/")) {
        git_repository *glfw = nullptr;
        git_clone(&glfw, "https://github.com/glfw/glfw.git", "./Temp/Glfw", nullptr);
    }
    if (!fs::exists("./Temp/Glm/")) {
        git_repository *glm = nullptr;
        git_clone(&glm, "https://github.com/g-truc/glm.git", "./Temp/Glm", nullptr);
    }
    if (!fs::exists("./Temp/Stb/")) {
        git_repository *stb = nullptr;
        git_clone(&stb, "https://github.com/nothings/stb.git", "./Temp/Stb", nullptr);
    }

    fs::create_directories("./Temp/Glfw/build");
    int glfw_res = std::system("cd ./Temp/Glfw/build && cmake .. -DBUILD_SHARED_LIBS=OFF && make -j4");
    if (glfw_res != 0) {
        std::cerr << "GLFW derlemesi başarısız oldu!" << std::endl;
        return -1;
    }

    fs::create_directories("./Temp/GladOut");
    if (!fs::exists("./Temp/.venv")) {
        std::system("python -m venv ./Temp/.venv");
    }

    std::string glad_cmd = 
        "./Temp/.venv/bin/python -m pip install glad && "
        "./Temp/.venv/bin/python -m glad --generator c --api gl=4.3 --profile core --out-path ./Temp/GladOut";

    int glad_res = std::system(glad_cmd.c_str());
    if (glad_res != 0) {
        std::cerr << "GLAD 1 üretimi başarısız oldu!" << std::endl;
        return -1;
    }

    fs::create_directories("./Engine/Dependencies/include");
    fs::create_directories("./Engine/Dependencies/libs");
    fs::create_directories("./Engine/Dependencies/src");

    // GLAD 1 Dosyaları
    fs::copy("./Temp/GladOut/include/glad", "./Engine/Dependencies/include/glad", 
             fs::copy_options::recursive | fs::copy_options::overwrite_existing);
    fs::copy("./Temp/GladOut/include/KHR", "./Engine/Dependencies/include/KHR", 
             fs::copy_options::recursive | fs::copy_options::overwrite_existing);
    fs::copy("./Temp/GladOut/src/glad.c", "./Engine/Dependencies/src/glad.c", 
             fs::copy_options::overwrite_existing);

    // GLFW
    fs::copy("./Temp/Glfw/build/src/libglfw3.a", "./Engine/Dependencies/libs/libglfw3.a", 
             fs::copy_options::overwrite_existing);
    fs::copy("./Temp/Glfw/include/GLFW", "./Engine/Dependencies/include/GLFW", 
             fs::copy_options::recursive | fs::copy_options::overwrite_existing);

    // GLM 
    fs::copy("./Temp/Glm/glm", "./Engine/Dependencies/include/glm", 
             fs::copy_options::recursive | fs::copy_options::overwrite_existing);

    // STB
    fs::copy("./Temp/Stb", "./Engine/Dependencies/include/stbi_load", 
             fs::copy_options::recursive | fs::copy_options::overwrite_existing);

    std::ifstream inDeps("./Engine/Dependencies.cmake");
    if (!inDeps.is_open()) {
        std::cerr << "Dependencies.cmake okunamadı!" << std::endl;
        return -1;
    }

    std::string DepsCmakeSrc((std::istreambuf_iterator<char>(inDeps)), std::istreambuf_iterator<char>());
    inDeps.close();

    size_t inc_pos = DepsCmakeSrc.find("dependencies_include");
    if (inc_pos != std::string::npos) {
        DepsCmakeSrc.insert(inc_pos + 21, "\t${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include\n");
    }

    size_t lib_pos = DepsCmakeSrc.find("dependencies_libs");
    if (lib_pos != std::string::npos) {
        DepsCmakeSrc.insert(lib_pos + 18, "\t${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/libs\n");
    }

    std::ofstream outDeps("./Engine/Dependencies.cmake", std::ios::trunc);
    outDeps << DepsCmakeSrc;
    outDeps.close();

    int engine_res = std::system("cmake -S ./Engine -B ./Engine/build && make -C ./Engine/build");
    if (engine_res != 0) {
        std::cerr << "Engine derlemesi başarısız oldu!" << std::endl;
        return -1;
    }

    fs::remove_all("./Temp");

    return 0;
}