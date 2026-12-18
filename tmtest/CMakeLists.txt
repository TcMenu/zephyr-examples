cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(tmtest)

set(BUILD_FOR_ZEPHYR_WEST "ON" CACHE PATH "Enables the zephyr environment in our build")
set(TCMENU_LIBS_DIR "/Users/dave/source/tcLibraryDev/cmakeProject/lib" CACHE PATH "Path to TcMenu libraries")
set(TCMENU_MBED_LIBS_DIR "/Users/dave/source/tcLibraryDev/cmakeProject/mbed_lib" CACHE PATH "Path to TcMenu libraries")

add_subdirectory(${TCMENU_LIBS_DIR}/TcMenuLog/cmake TcMenuLog)
add_subdirectory(${TCMENU_LIBS_DIR}/TaskManagerIO/cmake TaskManagerIO)
add_subdirectory(${TCMENU_LIBS_DIR}/IoAbstraction/cmake IoAbstraction)
add_subdirectory(${TCMENU_LIBS_DIR}/tcUnicodeHelper/cmake tcUnicodeHelper)
add_subdirectory(${TCMENU_LIBS_DIR}/tcMenu/cmake tcMenu)
add_subdirectory(${TCMENU_MBED_LIBS_DIR}/Adafruit-GFX-mbed-fork/cmake AdafruitGFXNativePort)

target_link_libraries(app PRIVATE
    TcMenuLog
    TaskManagerIO
    IoAbstraction
    tcUnicodeHelper
    tcMenu
        AdafruitGFXNativePort
)

target_sources(app PRIVATE
    src/main.cpp src/zephyrOled_menu.cpp
)
