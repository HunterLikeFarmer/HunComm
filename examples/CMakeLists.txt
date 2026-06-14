file(GLOB EXAMPLE_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

add_executable(testserver ${EXAMPLE_SRCS})

# This command is used to link the testserver executable
# with the practice_muduo .so file (in lib directory) and the pthread library.
target_link_libraries(testserver practice_muduo ${LIBS})

# add compiler options for the testserver target, such as -std=c++11 and -Wall (enable all warnings).
target_compile_options(testserver PRIVATE -std=c++11 -Wall)

# This command is used to set the output directory of the testserver executable to the bin directory.
set_target_properties(testserver PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)