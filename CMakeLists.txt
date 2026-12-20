cmake_minimum_required(VERSION 3.16)
set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain")
project(spellsword_elf C ASM)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)
add_executable(spellsword_elf source/main.c source/so_util.c source/context.S source/abi_probe.S source/run_trace.S source/objc_probe.S source/category_probe.S source/image_probe.S source/lookup_probe.S source/sprite_probe.S source/dispatch_probe.S source/format_probe.S)
target_compile_options(spellsword_elf PRIVATE -marm -funwind-tables -O2)
set(VGL_DIR "$ENV{HOME}/SpellSword-Vita/tools/soloader-boilerplate/lib/vitagl")
target_include_directories(spellsword_elf PRIVATE "${VGL_DIR}/source")
target_link_libraries(spellsword_elf "${VGL_DIR}/libvitaGL.a" stdc++ vitashark SceShaccCgExt taihen_stub SceShaccCg_stub mathneon SceCommonDialog_stub SceGxm_stub SceAppMgr_stub SceKernelDmacMgr_stub ScePower_stub ScePgf_stub SceAppUtil_stub kubridge_stub_weak pthread SceAudio_stub SceDisplay_stub SceCtrl_stub SceTouch_stub SceIofilemgr_stub SceLibKernel_stub m z)
target_link_libraries(spellsword_elf "-Wl,--wrap=__gnu_Unwind_Find_exidx")
vita_create_self(eboot.bin spellsword_elf UNSAFE)
vita_create_vpk(Spell-Sword-1.0.0.vpk SPELL0110 eboot.bin VERSION 01.00 NAME "Spell Sword"
    FILE ${CMAKE_CURRENT_SOURCE_DIR}/sce_sys/icon0.png sce_sys/icon0.png
         ${CMAKE_CURRENT_SOURCE_DIR}/sce_sys/livearea/contents/bg0.png sce_sys/livearea/contents/bg0.png
         ${CMAKE_CURRENT_SOURCE_DIR}/sce_sys/livearea/contents/startup.png sce_sys/livearea/contents/startup.png
         ${CMAKE_CURRENT_SOURCE_DIR}/sce_sys/livearea/contents/template.xml sce_sys/livearea/contents/template.xml)

target_link_options(spellsword_elf PRIVATE "-Wl,-z,max-page-size=0x10000" "-Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/vita-padding.ld")
