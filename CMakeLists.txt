cmake_minimum_required(VERSION 3.24)
project(igi2 LANGUAGES C)

# Target platform: WINDOWS (MSVC) or ANDROID (ARM64 via NDK)
# For Android: cmake -B build/android -DCMAKE_SYSTEM_NAME=Android -DCMAKE_ANDROID_NDK=<path> -DCMAKE_ANDROID_ARCH_ABI=arm64-v8a -DCMAKE_ANDROID_PLATFORM=android-24
set(IGI2_TARGET_ANDROID OFF CACHE BOOL "Build for Android ARM64 instead of Windows")
if(IGI2_TARGET_ANDROID)
    message(STATUS "IGI 2: building for Android ARM64")
else()
    message(STATUS "IGI 2: building for Windows (MSVC)")
endif()

# the IDE's code analysis (clangd) gets this checkout's include path
configure_file(.clangd.in ${CMAKE_SOURCE_DIR}/.clangd @ONLY)

file(GLOB_RECURSE IGI2_SOURCES CONFIGURE_DEPENDS src/*.c data/*.c runtime/*.c)

# dx8_stubs.c is only a placeholder for the Windows (no DX8 SDK) build.  On
# Android it pulls in a conflicting prototype set, so keep it out of the ARM64
# source list even though the glob above picks it up.
if(IGI2_TARGET_ANDROID)
    list(REMOVE_ITEM IGI2_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/runtime/dx8_stubs.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/runtime/fallback.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/data/fallback_crt.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/data/fallback_gen.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/runtime/replay_host.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/data/data_init.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/app.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/b/0/pc/pc_debug.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/b/0/pc/pc_exceptionhandler.c"
        # Windows-only platform backends: DirectSound/DirectInput/telnet host.
        # Android uses mss_*/touch abstractions or stubs; Windows still compiles these.
        "${CMAKE_CURRENT_SOURCE_DIR}/src/b/2/pc/pc_sound.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/b/2/pc/pc_joypad.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/b/2/pc/pc_telnethost.c"
    )
endif()

if(NOT IGI2_TARGET_ANDROID AND NOT IGI2_HAS_DX8_SDK)
    list(APPEND IGI2_SOURCES runtime/dx8_stubs.c)
endif()

if(IGI2_TARGET_ANDROID)
    add_library(igi2 SHARED ${IGI2_SOURCES})
    target_include_directories(igi2 PRIVATE include third_party/wgpu/include)
    # The decompiled sources use MSVC's __int8/__int16/__int32/__int64 spellings
    # (`unsigned __int16 v;`): clang parses them only with Microsoft extensions.
    # Keep this on the target so a re-configure of CMAKE_C_FLAGS cannot drop it.
    # Decompiled game-data format strings trigger -Wformat-security as errors;
    # MSVC never flagged these, so keep them as warnings on Android.
    target_compile_options(igi2 PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-fms-extensions>
        $<$<COMPILE_LANGUAGE:C>:-Wno-error=format-security>)
else()
    add_executable(igi2 WIN32 ${IGI2_SOURCES} res/igi2.rc)
    target_include_directories(igi2 PRIVATE include)
endif()

# A debugging heap: every game allocation ends at an inaccessible page (runtime/guardheap.c)
option(IGI2_GUARD_HEAP "Catch heap overruns where they happen" OFF)
if(IGI2_GUARD_HEAP)
    target_compile_definitions(igi2 PRIVATE IGI2_GUARD_HEAP)
endif()
set_target_properties(igi2 PROPERTIES C_STANDARD 17 C_STANDARD_REQUIRED ON)

if(NOT IGI2_TARGET_ANDROID)
    target_compile_options(igi2 PRIVATE
        $<$<COMPILE_LANGUAGE:C>:/arch:IA32>   # x87 floating point, as the original
        $<$<COMPILE_LANGUAGE:C>:/fp:precise>
        $<$<COMPILE_LANGUAGE:C>:/Oy->         # keep frame pointers: easier side-by-side debugging
        $<$<COMPILE_LANGUAGE:C>:/permissive>
        $<$<COMPILE_LANGUAGE:C>:/W1>
        $<$<COMPILE_LANGUAGE:C>:/Zi>          # a PDB in every configuration: crashes name the function
        $<$<COMPILE_LANGUAGE:C>:/MP>          # one project of ~500 files: compile them in parallel
    )
endif()

# every generated file includes igi2.h (2.9 MB of types, prototypes and globals): parse it once.
# guardheap.c is the allocator igi2.h redirects malloc to, so it must not see that header
target_precompile_headers(igi2 PRIVATE include/igi2.h)
set_source_files_properties(runtime/guardheap.c PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
if(IGI2_TARGET_ANDROID)
    set_source_files_properties(
        runtime/android_native_app_glue.c
        runtime/android_entry.c
        runtime/wgpu_backend.c
        runtime/android_d3d8_wgpu.c
        PROPERTIES SKIP_PRECOMPILE_HEADERS ON
    )
endif()

# Retail fallback is Windows-only (x86 machine code). On Android, no fallback exists.
if(NOT IGI2_TARGET_ANDROID)
    option(IGI2_FALLBACK "Let IGI2_FALLBACK send chosen functions to the retail code" ON)
    if(IGI2_FALLBACK)
        target_compile_definitions(igi2 PRIVATE IGI2_FALLBACK)
        target_compile_options(igi2 PRIVATE $<$<COMPILE_LANGUAGE:C>:/hotpatch> $<$<COMPILE_LANGUAGE:C>:/Ob0>)
        target_link_options(igi2 PRIVATE /FUNCTIONPADMIN:5 /OPT:NOICF)
    endif()
    set_source_files_properties(runtime/fallback.c data/fallback_crt.c runtime/replay_host.c runtime/fpu.c runtime/qtask_asm.c PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
else()
    set(IGI2_FALLBACK OFF)
endif()

# the retail image the globals live in (build/image.bin, made by tools/pipeline/export_data.py)
if(NOT IGI2_TARGET_ANDROID AND EXISTS "${DX8_SDK}/lib/d3d8.lib")
    set(IGI2_HAS_DX8_SDK ON)
else()
    set(IGI2_HAS_DX8_SDK OFF)
    message(STATUS "DirectX 8.1 SDK not found — using d3d8_stub.lib placeholder")
endif()

if(NOT IGI2_TARGET_ANDROID AND EXISTS "${CMAKE_SOURCE_DIR}/build/image.bin")
    set_source_files_properties(res/igi2.rc PROPERTIES OBJECT_DEPENDS ${CMAKE_SOURCE_DIR}/build/image.bin)
endif()

if(NOT IGI2_TARGET_ANDROID)
    if(IGI2_HAS_DX8_SDK)
        target_link_libraries(igi2 PRIVATE
            kernel32 user32 gdi32 advapi32 ole32 winmm version wsock32 wininet
            dinput8 dsound dxguid
            ${DX8_SDK}/lib/d3d8.lib
            ${DX8_SDK}/lib/d3dx8.lib
            ${CMAKE_SOURCE_DIR}/third_party/lib/mss32.lib
            legacy_stdio_definitions   # d3dx8.lib was built against the old C runtime's stdio
        )
    else()
        target_link_libraries(igi2 PRIVATE
            kernel32 user32 gdi32 advapi32 ole32 winmm version wsock32 wininet
            dinput8 dsound dxguid
            ${CMAKE_SOURCE_DIR}/dx8_stub.lib
            ${CMAKE_SOURCE_DIR}/dx8_stub.lib   # d3dx8.lib placeholder
            legacy_stdio_definitions
        )
    endif()
    # The retail image goes back to its own addresses, 0x400000 and up (data/data_init.c): the exe
    # is based below it, at a fixed address, so its code ends before 0x400000 and the reserved
    # section that follows covers the retail range.
    target_link_options(igi2 PRIVATE /SAFESEH:NO /LARGEADDRESSAWARE:NO /BASE:0x10000 /FIXED /DYNAMICBASE:NO
        /DEBUG /OPT:REF)
    if(NOT IGI2_FALLBACK)
        target_link_options(igi2 PRIVATE /OPT:ICF)  # identical functions share code: only without the fallback
    endif()
else()
    # Android links against platform libs + wgpu-native
    target_link_libraries(igi2 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/wgpu/lib/arm64-v8a/libwgpu_native.a
        android
        log
        EGL
        GLESv3
        dl
        m
    )
    target_link_options(igi2 PRIVATE -Wl,--error-limit=0)

    # Package debug APK from libigi2.so
    add_custom_target(apk ALL
        COMMAND powershell.exe -ExecutionPolicy Bypass -File "${CMAKE_SOURCE_DIR}/tools/package_apk.ps1" -BuildDir "${CMAKE_CURRENT_BINARY_DIR}" -SourceDir "${CMAKE_SOURCE_DIR}"
        DEPENDS igi2
        COMMENT "Packaging igi2.apk"
    )
endif()
