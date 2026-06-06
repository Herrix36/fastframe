cmake_minimum_required(VERSION 3.10)
project(findDoubles LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(findDoubles ${CMAKE_SOURCE_DIR}/src/findDoubles.cpp)

if(WIN32)
    set(FFMPEG_FILE ${CMAKE_SOURCE_DIR}/src/ffmpeg.exe)
else()
    set(FFMPEG_FILE ${CMAKE_SOURCE_DIR}/ffmpeg)
endif()

add_custom_command(TARGET findDoubles POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${FFMPEG_FILE}
            $<TARGET_FILE_DIR:findDoubles>
    COMMENT "Copying ffmpeg to target directory")