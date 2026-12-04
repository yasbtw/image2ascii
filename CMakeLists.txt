cmake_minimum_required(VERSION 3.10)
project(image_loader C)

add_executable(image_loader main.c)

if(UNIX)
    target_link_libraries(image_loader PRIVATE m)
endif()
