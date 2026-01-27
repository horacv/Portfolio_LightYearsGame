project(lua)

file(GLOB_RECURSE LUA_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
list(REMOVE_ITEM LUA_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/lua.c" "${CMAKE_CURRENT_SOURCE_DIR}/src/luac.c")

add_library(lua SHARED ${LUA_SOURCES})
target_include_directories(lua PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# If building for Windows, define the export macro during compilation
if(WIN32)
    target_compile_definitions(lua PRIVATE LUA_BUILD_AS_DLL)
endif()

# Link math library on LINUX
if(LINUX)
    target_link_libraries(lua PUBLIC m)
endif()

# Lua interpreter (lua.exe) LUA_SOURCES + lua.c
add_executable(lua_interpreter "src/lua.c" ${LUA_SOURCES})
target_link_libraries(lua_interpreter PRIVATE lua)

# Lua compiler (luac.exe) LUA_SOURCES + luac.c
add_executable(lua_compiler "src/luac.c" ${LUA_SOURCES})
target_link_libraries(lua_compiler PRIVATE lua)
