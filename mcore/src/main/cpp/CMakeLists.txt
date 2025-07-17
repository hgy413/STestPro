cmake_minimum_required(VERSION 3.4.1)


if (${CMAKE_ANDROID_ARCH_ABI} STREQUAL "arm64-v8a")
    set(LIBRARY_NAME "scpro64")
    set(ARCH "arm64")
else ()
    set(LIBRARY_NAME "scpro")
    set(ARCH "arm")
endif ()

add_definitions("-DCORE_SO_NAME=\"lib${LIBRARY_NAME}.so\"")

# 包含头文件目录
set(INCLUDE_DIRS
        .
        aes
        zip
        tss
        Jni
        cheto
        cheto_normal
        tpstl
        libcurl/include/curl
        Substrate
        JniHook
        #core // 不能加，不然会和sandhook的log.h路径冲突
        core/syscall
        core/xdl
        core/xdl/include
        core/xunwind
        core/xunwind/include
        core/sh
        core/sh/common
        core/sh/lss
        core/sh/bsd
        core/sh/include
        core/sh/arch/${ARCH}
        core/jnitrace
        core/jnitrace/includes
        hashlibrary
        initarray
)
include_directories(${INCLUDE_DIRS})


set(CMAKE_ANDROID_STL_TYPE c++_static)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++14")
#set(CMAKE_C_VISIBILITY_PRESET hidden)
#set(CMAKE_CXX_VISIBILITY_PRESET hidden)
## adb logcat | C:\Users\80718\AppData\Local\Android\Sdk\ndk\21.4.7075529\ndk-stack -sym engine\build\intermediates\cmake\debug\obj\arm64-v8a
SET(CMAKE_BUILD_TYPE "Debug")

# 源文件
file(GLOB JNI_SRC       Jni/*.cpp)
file(GLOB CHETO_SRC     cheto/*.cpp)
file(GLOB AES_SRC       aes/*.cpp)
file(GLOB ZIP_SRC       zip/*.cpp)
file(GLOB TSS_SRC       tss/*.cpp)
file(GLOB TPSTL_SRC     tpstl/*.cpp)
file(GLOB SUBSTRATE_SRC Substrate/*.cpp Substrate/*.c)
file(GLOB JNIHOOK_SRC   JniHook/*.cpp)
file(GLOB CORE_SRC      core/*.cpp core/*.c core/syscall/*.cpp)
file(GLOB XDL_SRC       core/xdl/*.c)
file(GLOB XUNWIND_SRC 		core/xunwind/*.c)
file(GLOB SH_SRC        core/sh/arch/${ARCH}/*.c core/sh/*.c core/sh/common/*.c)
file(GLOB HASHLIB_SRC   hashlibrary/*.cpp)

add_library(
        ${LIBRARY_NAME}
        SHARED
        ${JNI_SRC}
        ${AES_SRC}
        ${ZIP_SRC}
        ${TSS_SRC}
        ${TPSTL_SRC}
        ${JNIHOOK_SRC}
        ${HASHLIB_SRC}
        ${CORE_SRC}

        ${CHETO_SRC}
        ${SUBSTRATE_SRC}
        ${XDL_SRC}
        ${XUNWIND_SRC}
        ${SH_SRC}
)

find_library(liblog log)
target_link_libraries(${LIBRARY_NAME} ${liblog})

