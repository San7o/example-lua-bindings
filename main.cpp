// SPDX-License-Identifier: MIT
// Author:  Giovanni Santini
// Mail:    giovanni.santini@proton.me
// Github:  @San7o
//
// Special thanks to:
//
//    https://www.codingwiththomas.com/blog/a-lua-c-api-cheat-sheet
//

#include <iostream>

extern "C" {

#include <lua/lua.h>
#include <lua/lualib.h>
#include <lua/lauxlib.h>

}

int multiply(lua_State *L);

int main(void)
{

  std::cout << "Hello, World!" << std::endl;

  lua_State* L = luaL_newstate();
  luaL_openlibs(L);

  //
  // Run script from file
  //
  
  if (luaL_dofile(L, "./example.lua") == LUA_OK)
  {
    std::cout << "[C] Executed example1.lua\n";
  }
  else
  {
    std::cout << "[C] Error reading script: " << lua_tostring(L, -1) << "\n";
  }

  //
  // Run script from string
  //

  const char *program_example =
    "print(\"[Lua] Hello form this string!\")";

  if (luaL_dostring(L, program_example) == LUA_OK)
  {
    std::cout << "[C] Executed string\n";
  }
  else
  {
    std::cout << "[C] Error running script: " << lua_tostring(L, -1) << "\n";
  }

  //
  // Access to lua variables
  //

  const char *program_variable =
    "foo = 99\n print(\"[Lua] foo = \"..foo)";

  if (luaL_dostring(L, program_variable) == LUA_OK)
  {
    lua_getglobal(L, "foo");
    lua_Number foo_in_c = lua_tonumber(L, -1);
    std::cout << "[C] foo = " << foo_in_c << "\n";
  }
  else
  {
    std::cout << "[C] Error running script: " << lua_tostring(L, -1) << "\n";
  }

  //
  // Pass variables to lua
  //

  int bar = 199;
  lua_pushnumber(L, bar);
  lua_setglobal(L, "bar");

  if (luaL_dostring(L, "print(\"[LUA] bar = \" .. bar)") == LUA_OK)
  {
    std::cout << "[C] passed variable to lua\n";
  }
  else
  {
    std::cout << "[C] Error runnin script: " << lua_tostring(L, -1) << "\n";
  }

  //
  // Access a Lua function
  //

  const char *program_function =
    "function add_numbers(v1, v2)\n"
    "   print(\"[Lua] \" .. v1 .. \" + \" .. v2 .. \" = \" .. v1 + v2)\n"
    "   return v1 + v2\n"
    "end";

  if (luaL_dostring(L, program_function) == LUA_OK)
  {
    lua_getglobal(L, "add_numbers");
    if (!lua_isfunction(L, -1))
    {
      std::cout << "[C] Error finding function\n";
      return 1;
    }

    lua_pushnumber(L, 55);
    lua_pushnumber(L, 17);

    const int arguments_count = 2;
    const int returnvalues_count = 1;

    lua_pcall(L, arguments_count, returnvalues_count, 0);
    lua_Number result = lua_tonumber(L, -1);

    std::cout << "[C] Result: " << static_cast<int>(result) << "\n";
  }
  else
  {
    std::cout << "[C] Error running script: " << lua_tostring(L, -1) << "\n";
  }

  //
  // Calling a C function from lua
  //

  const char* program_c_function =
    "result = multiply(3, 4)\n"
    "print(\"[Lua] Multiply result: \" .. result)";

  lua_pushcfunction(L, multiply);
  lua_setglobal(L, "multiply");

  if (luaL_dostring(L, program_c_function) == LUA_OK)
  {
    std::cout << "[C] Executed program\n";
  }
  else
  {
    std::cout << "[C] Error reading script: " << lua_tostring(L, -1) << "\n";
  }

  //
  // Access structs in Lua
  //

  const char *program_create_struct =
    "foo = create_foo()"
    "print(\"[Lua] Created userdata Foo\")";

  struct Foo {
    int x;
    int y;
  };

  auto create_foo = [](lua_State* L) {
    Foo *foo = static_cast<Foo*>(lua_newuserdata(L, sizeof(foo)));
    foo->x = 1;
    foo->y = 2;

    std::cout << "[C] Created foo struct\n";
    return 1;
  };

  lua_pushcfunction(L, create_foo);
  lua_setglobal(L, "create_foo");

  if (luaL_dostring(L, program_create_struct) == LUA_OK)
  {
    std::cout << "[C] Executed program_create_struct\n";
  }
  else
  {
    std::cout << "[C] Error reading script: " << lua_tostring(L, -1) << "\n";
  }
    
  //
  // Reloading a Lua table in C
  //

  const char *program_table =
    "foo = {"
    "  foo_number = 1,"
    "  bar_number = 2,"
    "  foo_string = \"foo\","
    "  bar_string = \"bar\","
    "}";

  if (luaL_dostring(L, program_table) == LUA_OK)
  {
    std::cout << "[C] Executed program table\n";

    lua_getglobal(L, "foo");
    if (!lua_istable(L, -1))
    {
      std::cout << "[C] Error reading table: " << lua_tostring(L, -1) << "\n";
      return 1;
    }

    lua_getfield(L, -1, "foo_number");
    auto foo_number = lua_tonumber(L, -1);

    lua_getfield(L, -2, "bar_number");
    auto bar_number = lua_tonumber(L, -1);

    lua_getfield(L, -3, "foo_string");
    auto foo_string = lua_tostring(L, -1);

    lua_getfield(L, -4, "bar_string");
    auto bar_string = lua_tostring(L, -1);

    std::cout << "[C] Read table:\n"
              << "foo_number = " << foo_number << "\n"
              << "bar_number = " << bar_number << "\n"
              << "foo_string = " << foo_string << "\n"
              << "foo_string = " << bar_string << "\n";
  }
  else
  {
    std::cout << "[C] Error running script: " << lua_tostring(L, -1) << "\n";
  }
  
  //
  // Reloading a Lua array in C
  //

  const char *program_array =
    "foo = {11, 22 ,33}\n"
    "print(\"[Lua] foo[1] = \" .. foo[1])"
    "print(\"[Lua] foo[2] = \" .. foo[2])"
    "print(\"[Lua] foo[3] = \" .. foo[3])";

  if (luaL_dostring(L, program_array) == LUA_OK)
  {
    std::cout << "[C] Executed program_array\n";
    lua_getglobal(L, "foo");

    lua_rawgeti(L, -1, 1);
    auto first = lua_tonumber(L, -1);

    lua_rawgeti(L, -2, 2);
    auto second = lua_tonumber(L, -1);

    lua_rawgeti(L, -3, 3);
    auto third = lua_tonumber(L, -1);

    std::cout << "[C] Got array with:\n"
              << "foo[1] = " << first << "\n"
              << "foo[2] = " << second << "\n"
              << "foo[3] = " << third << "\n";
  }
  else
  {
    std::cout << "[C] Error running script: " << lua_tostring(L, -1) << "\n";
  }

  //
  // Reload a lua table array in C
  //

  const char *program_table_array =
    "foo = {\n"
    "  [1] = {\n"
    "    bar = 123,\n"
    "    baz = \"baz\",\n"
    "  },\n"
    "  [2] = {\n"
    "    bar = 456,\n"
    "    baz = \"another baz\",\n"
    "  }\n"
    "}";

  if (luaL_dostring(L, program_table_array) == LUA_OK)
  {
    std::cout << "[C] Executed program_table_array\n";
    lua_getglobal(L, "foo");
    if (!lua_istable(L, -1))
    {
      std::cout << "[C] Error reading table\n";
      return 1;
    }

    lua_pushnumber(L, 1);
    lua_gettable(L, -2);
    if (!lua_istable(L, -1))
    {
      std::cout << "[C] Error reading table\n";
      return 1;
    }

    lua_getfield(L, -1, "bar");
    auto bar = lua_tonumber(L, -1);
    lua_getfield(L, -2, "baz");
    auto baz = lua_tostring(L, -1);

    std::cout << "[C] foo[1].bar = " << bar << "\n"
              << "[C] foo[1].baz = " << baz << "\n";

    lua_pushnumber(L, 2);
    lua_gettable(L, -5);
    if (!lua_istable(L, -1))
    {
      std::cout << "[C] Error reading table\n";
      return 1;
    }

    lua_getfield(L, -1, "bar");
    bar = lua_tonumber(L, -1);
    lua_getfield(L, -2, "baz");
    baz = lua_tostring(L, -1);

    std::cout << "[C] foo[2].bar = " << bar << "\n"
              << "[C] foo[2].baz = " << baz << "\n";
  }
  else
  {
    std::cout << "[C] Error running script: " << lua_tostring(L, -1) << "\n";
  }
  
  lua_close(L);
  
  return 0;
}

int multiply(lua_State *L)
{
  lua_Number arg2 = lua_tonumber(L, -1);
  lua_Number arg1 = lua_tonumber(L, -2);

  std::cout << "[C] Executing multiply with " << arg1 << " and " << arg2 << "\n";

  lua_Number result = arg1 * arg2;
  lua_pushnumber(L, result);
  return 1;
}
