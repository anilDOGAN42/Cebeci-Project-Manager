install:
	git clone https://github.com/libgit2/libgit2.git
	cd libgit2

	mkdir build && cd build

	cmake ../libgit2/ \
	-DCMAKE_BUILD_TYPE=Release \
	-DBUILD_SHARED_LIBS=OFF \
	-DUSE_SSH=ON \
	-DUSE_HTTPS=OpenSSL \
	-DBUILD_CLI=OFF \
	-DBUILD_TESTS=OFF

	cmake --build . --config Release
	sudo cmake --install .