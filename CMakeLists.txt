cmake_minimum_required(VERSION 3.0)
project(practice_muduo)

# set is how to define a variable in CMake, and the variable name is CMAKE_CXX_STANDARD, and the value is 11.
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)

# add pthread into the LIBS variable, which will be used to link the testserver executable with the pthread library.
set(LIBS
    pthread

)

# These two are usually in the root dir CMakeLists.txt
# They will tell the CMake to look for the CMakeLists.txt in the subdirectories src and examples
add_subdirectory(src)
add_subdirectory(examples)

