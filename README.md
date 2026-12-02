# Sinibin
This is a simple incbin-like implimentation that allows you to embed files into an executable and access them easily

## Usage
CMakeLists.txt:
```cmake
cmake_minimum_required(VERSION 4.0)

project(sinibin-example)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

fetchcontent_declare(
    sinibin
    GIT_REPOSITORY https://github.com/Sinislosion/Sinibin
)

fetchcontent_makeavailable(sinibin)

# The first argument is the file path
# relative to the root source directory.
#
# The second argument is the name
# that will be both used as the header name
# and the variable name referenced by your src
sinibin_add("example.txt" "testData")
sinibin_add_txt("global.vert" "globalVertShader")

add_executable(sinibin-example main.c)

# Tell CMake to link sinibin's generated headers against your target
# and make your project regenerate headers if the files are modified
target_link_libraries(sinibin-example PRIVATE sinibin_headers)
add_dependencies(sinibin-example sinibin_gen)

```
Source Code:
```c
#include <globalVertShader.h>
#include <testData.h>
#include <stdio.h>

int main(int argc, char** argv) {
    printf("Size of testData: %zu\n\n", testData_Size);
    printf("%s\n", globalVertShader);
    return 0;
}
```
