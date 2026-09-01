git clone https://github.com/libgit2/libgit2.git
cd libgit2

mkdir build && cd build

cmake -S .. -B . \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=OFF \
    -DUSE_HTTPS=OpenSSL \
    -DUSE_SSH=ON \
    -DBUILD_CLI=OFF \
    -DBUILD_TESTS=OFF

cmake --build . --config Release
sudo cmake --install .