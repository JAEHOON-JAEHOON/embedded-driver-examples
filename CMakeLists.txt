cmake_minimum_required(VERSION 3.20)
project(embedded_driver_examples LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(spi STATIC modules/spi/spi.c)
target_include_directories(spi PUBLIC modules/spi)

add_library(tmp102 STATIC modules/tmp102/tmp102.c)
target_include_directories(tmp102 PUBLIC modules/tmp102)

add_library(mcp3202 STATIC modules/mcp3202/mcp3202.c)
target_include_directories(mcp3202 PUBLIC modules/mcp3202)
target_link_libraries(mcp3202 PUBLIC spi)

include(CTest)
if(BUILD_TESTING)
    foreach(driver IN ITEMS spi tmp102 mcp3202)
        add_executable(test_${driver} modules/${driver}/test_${driver}.c)
        target_link_libraries(test_${driver} PRIVATE ${driver})
        add_test(NAME ${driver} COMMAND test_${driver})
    endforeach()
endif()
