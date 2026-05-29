cmake_minimum_required(VERSION 3.10)

if(POLICY CMP0074)
    cmake_policy(SET CMP0074 NEW)
endif()

project(fastframe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV CONFIG REQUIRED)

set(FASTFRAME_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/videoToFrames.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/splitFramesInNOSW.cpp
)

foreach(source_file IN LISTS FASTFRAME_SOURCES)
    get_filename_component(target_name "${source_file}" NAME_WE)

    add_executable(${target_name} "${source_file}")
    target_link_libraries(${target_name} PRIVATE ${OpenCV_LIBS})

    if(OpenCV_INCLUDE_DIRS)
        target_include_directories(${target_name} PRIVATE ${OpenCV_INCLUDE_DIRS})
    endif()
endforeach()