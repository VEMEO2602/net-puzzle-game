find . -name "*.c" -o -name "*.cpp" | xargs clang-format -i
mkdir build
cd build
cmake ..
make
make test
