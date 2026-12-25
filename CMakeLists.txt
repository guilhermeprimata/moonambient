cmake_minimum_required(VERSION 3.20)
project(moonambient C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(MAB_BUILD_TESTS "Build unit tests" ON)
option(MAB_BUILD_TOOLS "Build offline render and verification tools" ON)
option(MAB_ENABLE_SANITIZERS "Enable ASan + UBSan (Linux GCC/Clang)" OFF)
option(MAB_BUILD_WEB "Build Emscripten WebAssembly module" OFF)

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Werror)
    if (MAB_ENABLE_SANITIZERS)
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    endif()
endif()

file(GLOB_RECURSE MAB_CORE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/core/*.c"
)

add_library(mab_core STATIC ${MAB_CORE_SOURCES})
target_include_directories(mab_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/core/include"
)
if (UNIX AND NOT EMSCRIPTEN)
    target_link_libraries(mab_core PUBLIC m)
endif()

if (MAB_BUILD_TESTS AND NOT EMSCRIPTEN)
    enable_testing()
    add_library(mab_hal_test STATIC
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/test/mab_hal_test.c"
    )
    target_include_directories(mab_hal_test PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/hal"
        "${CMAKE_CURRENT_SOURCE_DIR}/core/include"
    )

    function(mab_add_test name src)
        add_executable(${name} "${CMAKE_CURRENT_SOURCE_DIR}/${src}")
        target_include_directories(${name} PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/third_party/mab_test"
            "${CMAKE_CURRENT_SOURCE_DIR}/hal"
        )
        target_link_libraries(${name} PRIVATE mab_core mab_hal_test)
        if (UNIX AND NOT APPLE)
            target_link_libraries(${name} PRIVATE m)
        endif()
        add_test(NAME ${name} COMMAND ${name})
    endfunction()

    mab_add_test(test_moonambient_core tests/unit/test_moonambient_core.c)
endif()

if (MAB_BUILD_TOOLS AND NOT EMSCRIPTEN)
    add_executable(mab_verify "${CMAKE_CURRENT_SOURCE_DIR}/tools/verify_suite/mab_verify.c")
    target_link_libraries(mab_verify PRIVATE mab_core)
    if (UNIX AND NOT APPLE)
        target_link_libraries(mab_verify PRIVATE m)
    endif()
    set_target_properties(mab_verify PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tools")
endif()

if (EMSCRIPTEN OR MAB_BUILD_WEB)
    add_executable(moonambient_web "${CMAKE_CURRENT_SOURCE_DIR}/platform/web/main_web.c")
    target_include_directories(moonambient_web PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/hal")
    target_link_libraries(moonambient_web PRIVATE mab_core)
    set_target_properties(moonambient_web PROPERTIES OUTPUT_NAME "moonambient" SUFFIX ".js")
    target_link_options(moonambient_web PRIVATE
        "-sMODULARIZE=1"
        "-sEXPORT_NAME=MoonAmbientModule"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sEXPORTED_FUNCTIONS=['_malloc','_free','_mab_web_init','_mab_web_process','_mab_web_service','_mab_web_render','_mab_web_fb_rgba','_mab_web_button','_mab_web_key','_mab_web_encoder','_mab_web_btn_led','_mab_web_key_led']"
        "-sEXPORTED_RUNTIME_METHODS=['HEAPF32','HEAPU8']"
    )
endif()
