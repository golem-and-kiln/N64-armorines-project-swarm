cmake_minimum_required(VERSION 3.24)
project(ArmorinesPort LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

get_filename_component(GOLEM_TOOLCHAIN_ROOT "${CMAKE_SOURCE_DIR}/../../toolchain" ABSOLUTE)
set(N64MODERNRUNTIME_DIR "${GOLEM_TOOLCHAIN_ROOT}/n64/n64modernruntime")
set(N64MODERNRUNTIME_BUILD "${N64MODERNRUNTIME_DIR}/build_check")
set(RT64_DIR "${GOLEM_TOOLCHAIN_ROOT}/n64/rt64")
set(RT64_BUILD "${RT64_DIR}/build_check")
set(SDL2_DIR "${GOLEM_TOOLCHAIN_ROOT}/shared/sdl2/x86_64-w64-mingw32")

file(GLOB RECOMP_FUNC_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/recomp/generated/funcs_*.c")
list(SORT RECOMP_FUNC_SOURCES)

add_library(armorines_recomp OBJECT ${RECOMP_FUNC_SOURCES})
target_include_directories(armorines_recomp PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/recomp/generated"
    "${N64MODERNRUNTIME_DIR}/N64Recomp/include"
    "${N64MODERNRUNTIME_DIR}/librecomp/include"
    "${N64MODERNRUNTIME_DIR}/ultramodern/include"
    "${N64MODERNRUNTIME_DIR}/thirdparty"
)
target_compile_options(armorines_recomp PRIVATE
    -O2
    -fno-strict-aliasing
    -Wno-unused-variable
    -Wno-unused-but-set-variable
    -Wno-unused-function
    -Wno-int-conversion
)

add_executable(ArmorinesPort
    port/main.cpp
    port/armorines_overlays.cpp
    port/armorines_libultra_shims.cpp
    port/rt64_context.cpp
    port/audio_sdl.cpp
    port/input_bridge.cpp
    port/cursor.cpp
    port/menu_mouse.cpp
    port/hotkeys.cpp
    port/input/controls.c
    port/overlay/settings.c
    port/overlay/savestate.cpp
    port/overlay/bug_media.c
    port/overlay/bug_report.c
    port/overlay/overlay.cpp
    recomp/generated/rsp_aspmain.cpp
    recomp/generated/lookup.cpp
    third_party/cjson/cJSON.c
    "${RT64_DIR}/src/contrib/imgui/backends/imgui_impl_sdl2.cpp"
    "${RT64_DIR}/src/contrib/imgui/backends/imgui_impl_sdlrenderer2.cpp"
    $<TARGET_OBJECTS:armorines_recomp>
)

set(GOLEM_OVERLAY_BUILD_IMGUI OFF CACHE BOOL "" FORCE)
set(GOLEM_OVERLAY_BUILD_PREVIEW OFF CACHE BOOL "" FORCE)
set(GOLEM_IMGUI_DIR "${RT64_DIR}/src/contrib/imgui" CACHE PATH "" FORCE)
set(GOLEM_SDL2_ROOT "${SDL2_DIR}" CACHE PATH "" FORCE)
add_subdirectory("${GOLEM_TOOLCHAIN_ROOT}/bundled/golem-overlay" "${CMAKE_CURRENT_BINARY_DIR}/golem_overlay")

target_include_directories(ArmorinesPort PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/port"
    "${CMAKE_CURRENT_SOURCE_DIR}/port/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/recomp/generated"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cjson"
    "${RT64_DIR}/src/contrib/imgui"
    "${RT64_DIR}/src/contrib/imgui/backends"
    "${N64MODERNRUNTIME_DIR}/N64Recomp/include"
    "${N64MODERNRUNTIME_DIR}/librecomp/include"
    "${N64MODERNRUNTIME_DIR}/ultramodern/include"
    "${N64MODERNRUNTIME_DIR}/thirdparty"
    "${N64MODERNRUNTIME_DIR}/thirdparty/miniz"
    "${N64MODERNRUNTIME_BUILD}/librecomp/miniz"
    "${N64MODERNRUNTIME_DIR}/thirdparty/concurrentqueue"
    "${RT64_DIR}/src"
    "${RT64_DIR}/src/contrib"
    "${RT64_DIR}/src/contrib/plume"
    "${RT64_DIR}/src/contrib/hlslpp/include"
    "${SDL2_DIR}/include"
    "${SDL2_DIR}/include/SDL2"
)

target_compile_definitions(ArmorinesPort PRIVATE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    SDL_MAIN_HANDLED
    HLSL_CPU
    HLSLPP_FEATURE_TRANSFORM
    IMGUI_DISABLE_OBSOLETE_FUNCTIONS
)
set_source_files_properties(recomp/generated/rsp_aspmain.cpp PROPERTIES
    COMPILE_OPTIONS "-msse4.1"
)

target_link_libraries(ArmorinesPort PRIVATE
    golem_overlay
    "${N64MODERNRUNTIME_BUILD}/librecomp/liblibrecomp.a"
    "${N64MODERNRUNTIME_BUILD}/ultramodern/libultramodern.a"
    "${N64MODERNRUNTIME_BUILD}/librecomp/N64Recomp/libLiveRecomp.a"
    "${N64MODERNRUNTIME_BUILD}/librecomp/N64Recomp/libN64Recomp.a"
    "${N64MODERNRUNTIME_BUILD}/librecomp/N64Recomp/librabbitizer.a"
    "${N64MODERNRUNTIME_BUILD}/librecomp/N64Recomp/libSymbolLists.a"
    "${N64MODERNRUNTIME_BUILD}/librecomp/miniz/libminiz.a"
    "${N64MODERNRUNTIME_BUILD}/librecomp/N64Recomp/lib/fmt/libfmt.a"
    "${RT64_BUILD}/rt64.a"
    "${RT64_BUILD}/src/contrib/plume/libplume.a"
    "${RT64_BUILD}/src/contrib/re-spirv/libre-spirv.a"
    "${RT64_BUILD}/src/contrib/nativefiledialog-extended/src/libnfd.a"
    "${RT64_BUILD}/src/contrib/zstd/build/cmake/lib/libzstd.a"
    "${SDL2_DIR}/lib/libSDL2.dll.a"
    user32 gdi32 shell32 ole32 oleaut32 uuid comdlg32 imm32 version winmm setupapi
    d3d12 dxgi dxguid shlwapi shcore dwmapi ws2_32 advapi32 dbghelp bcrypt
)

target_link_options(ArmorinesPort PRIVATE
    -static-libstdc++
    -static-libgcc
    -Wl,-Bstatic
    -lc++
    -lunwind
    -Wl,-Bdynamic
)

set_target_properties(ArmorinesPort PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/out"
)

add_custom_command(TARGET ArmorinesPort POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SDL2_DIR}/bin/SDL2.dll"
        "${CMAKE_CURRENT_SOURCE_DIR}/out/SDL2.dll"
)

add_executable(test_controls
    tests/test_controls.c
    port/input/controls.c
    port/menu_mouse.cpp
)
target_include_directories(test_controls PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/port/include"
)
target_compile_definitions(test_controls PRIVATE
    ARMORINES_CONTROLS_NO_SDL
)
