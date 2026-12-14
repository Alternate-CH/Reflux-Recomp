cmake_minimum_required(VERSION 3.20)

project(RefluxRecomp VERSION 0.1.0 LANGUAGES CXX)



set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_EXTENSIONS OFF)



set(SOURCES

    src/main.cpp

    src/byoa_gate.cpp

    src/platform_paths.cpp

    src/video_player.cpp

)



if(NINTENDO_SWITCH)

    add_executable(RefluxRecomp ${SOURCES})

    target_compile_definitions(RefluxRecomp PRIVATE REFLUX_PLATFORM_NX=1)

elseif(ANDROID)

    # SDL2 on Android loads the native app as libmain.so

    add_library(main SHARED ${SOURCES})

    target_compile_definitions(main PRIVATE REFLUX_PLATFORM_ANDROID=1)

else()

    add_executable(RefluxRecomp ${SOURCES})

    target_compile_definitions(RefluxRecomp PRIVATE REFLUX_PLATFORM_LINUX=1)

endif()



set(TARGET_NAME RefluxRecomp)

if(ANDROID)

    set(TARGET_NAME main)

endif()



target_include_directories(${TARGET_NAME} PRIVATE src)



if(NINTENDO_SWITCH)

    find_package(PkgConfig REQUIRED)

    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)

    pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET libavformat libavcodec libavutil libswscale)



    target_link_libraries(${TARGET_NAME} PRIVATE

        PkgConfig::SDL2

        PkgConfig::FFMPEG

        nx

    )

elseif(ANDROID)

    if(NOT TARGET SDL2::SDL2)

        find_package(SDL2 REQUIRED)

    endif()



    if(DEFINED FFMPEG_ROOT)

        target_include_directories(${TARGET_NAME} PRIVATE "${FFMPEG_ROOT}/include")

        target_link_directories(${TARGET_NAME} PRIVATE "${FFMPEG_ROOT}/lib/${ANDROID_ABI}")

    endif()



    target_link_libraries(${TARGET_NAME} PRIVATE

        SDL2::SDL2

        $<$<TARGET_EXISTS:SDL2::SDL2main>:SDL2::SDL2main>

        avformat

        avcodec

        avutil

        swscale

        android

        log

    )

else()

    find_package(SDL2 REQUIRED)

    find_package(PkgConfig REQUIRED)

    pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET libavformat libavcodec libavutil libswscale)



    target_link_libraries(${TARGET_NAME} PRIVATE

        SDL2::SDL2

        PkgConfig::FFMPEG

    )

endif()