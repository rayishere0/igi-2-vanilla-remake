# Android NDK toolchain for IGI 2 ARM64 build
# Usage: cmake -B build/android -DCMAKE_TOOLCHAIN_FILE=cmake/AndroidToolchain.cmake -DIGI2_TARGET_ANDROID=ON -DCMAKE_ANDROID_NDK=<ndk-path> -DCMAKE_ANDROID_PLATFORM=android-24

set(CMAKE_SYSTEM_NAME Android)
set(CMAKE_ANDROID_NDK $ENV{ANDROID_NDK_HOME} CACHE PATH "Android NDK root")
set(CMAKE_ANDROID_ARCH_ABI arm64-v8a CACHE STRING "Android ABI")
set(CMAKE_ANDROID_PLATFORM android-24 CACHE STRING "Minimum Android API level")
set(CMAKE_ANDROID_STL_TYPE c++_shared)

# Find NDK
if(NOT CMAKE_ANDROID_NDK)
    message(FATAL_ERROR "ANDROID_NDK_HOME not set and CMAKE_ANDROID_NDK not provided")
endif()

# Set compiler
set(CMAKE_C_COMPILER_LAUNCHER "")
set(CMAKE_CXX_COMPILER_LAUNCHER "")

# Android-specific defines
add_compile_definitions(ANDROID __ANDROID__ __aarch64__)
