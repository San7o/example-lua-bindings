cmake_minimum_required(VERSION 3.12)
project(lua
  VERSION 5.5.0
  DESCRIPTION "Lua build"
  LANGUAGES C CXX)

option(BUILD_SHARED_LIBS "Build as shared library" ON)

set(LUA_DIR lua)
set(LUA_FILES ${LUA_DIR}/lapi.c ${LUA_DIR}/lauxlib.c
  ${LUA_DIR}/lbaselib.c ${LUA_DIR}/lcode.c ${LUA_DIR}/lcorolib.c
  ${LUA_DIR}/lctype.c ${LUA_DIR}/ldblib.c ${LUA_DIR}/ldebug.c
  ${LUA_DIR}/ldo.c ${LUA_DIR}/ldump.c ${LUA_DIR}/lfunc.c
  ${LUA_DIR}/lgc.c ${LUA_DIR}/linit.c ${LUA_DIR}/liolib.c
  ${LUA_DIR}/llex.c ${LUA_DIR}/lmathlib.c ${LUA_DIR}/lmem.c
  ${LUA_DIR}/loadlib.c ${LUA_DIR}/lobject.c ${LUA_DIR}/lopcodes.c
  ${LUA_DIR}/loslib.c ${LUA_DIR}/lparser.c ${LUA_DIR}/lstate.c
  ${LUA_DIR}/lstring.c ${LUA_DIR}/lstrlib.c ${LUA_DIR}/ltable.c
  ${LUA_DIR}/ltablib.c ${LUA_DIR}/ltests.c ${LUA_DIR}/ltm.c
  ${LUA_DIR}/lundump.c ${LUA_DIR}/lutf8lib.c ${LUA_DIR}/lvm.c
  ${LUA_DIR}/lzio.c)
file(GLOB LUA_HEADERS "${LUA_DIR}/*.h")
set(LUA_COMPILE_OPTIONS -Wextra -Wshadow -Wsign-compare -Wundef
  -Wwrite-strings -Wredundant-decls -Wdisabled-optimization
  -Waggregate-return -Wdouble-promotion -Wdeclaration-after-statement
  -Wmissing-prototypes -Wnested-externs -Wstrict-prototypes
  -Wc++-compat -Wold-style-definition)
set(LUA_INCLUDE_DIR ${CMAKE_CURRENT_BINARY_DIR}/include)

add_library(lua
  ${LUA_FILES})
target_compile_definitions(lua PRIVATE
  $<$<PLATFORM_ID:Linux>:LUA_USE_LINUX>)
target_compile_options(lua PRIVATE
  $<$<OR:$<C_COMPILER_ID:AppleClang>,$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:GNU>>:
  ${LUA_COMPILE_OPTIONS}>)

# -------------------------------------------------------------------

add_executable(main main.cpp)
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_include_directories(main PRIVATE .)
target_link_libraries(main PRIVATE lua)
