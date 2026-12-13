cmake_minimum_required(VERSION 3.22)
project(gamemode CXX)
set(CMAKE_CXX_STANDARD 23)
include(FetchContent)
FetchContent_Declare(preloader_android
  GIT_REPOSITORY https://github.com/LiteLDev/preloader-android.git
  GIT_TAG main)
FetchContent_MakeAvailable(preloader_android)
file(READ "${preloader_android_SOURCE_DIR}/include/pl/ModMenu.hpp" menu_header)
if(NOT menu_header MATCHES "onKeybind")
  message(FATAL_ERROR "SDK is too old: ModuleInfo has no onKeybind")
endif()
add_library(gamemode SHARED main.cpp)
target_link_libraries(gamemode PRIVATE preloader)
