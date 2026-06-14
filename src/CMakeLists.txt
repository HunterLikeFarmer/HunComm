# file is an operation for file system, it contains file(READ) and file(GLOB)...
# file(GLOB) is used to get all the files in a directory with a pattern, and it can be used to get all the .cpp files in a directory.
file(GLOB SRC_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

# add_library(<target_name> <type> <source_files>) creates a library .so file
add_library(practice_muduo SHARED ${SRC_FILES})

# target_include_directories(<target_name> <INTERFACE|PUBLIC|PRIVATE> <include_directories>) 
# is used to specify the header file directories 
target_include_directories(practice_muduo PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

