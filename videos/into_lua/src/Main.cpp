#include <iostream>
#include <sol/sol.hpp>
#include <string>

int Pow (int a, int b) {
    int result = 1;
    for (int i = 0; i < b; i++) {
        result *= a;
    }
    return result;
}

void LuaTest() {
    sol::state lua;
    lua.open_libraries(sol::lib::base);
    lua["pow"] = Pow;

    lua.script_file("./src/scripts/script1.lua");

    std::string nombre = lua["var_nombre"];
    int edad = lua["var_edad"];
    std::cout << "[C++] Nombre: " << nombre << std::endl;
    
    std::cout << "[C++] Edad: "<< edad << std::endl;
    
    sol::table config = lua["config"];
    std::string title = config["title"];
    std::cout << "[C++] Title: " << title << std::endl;
    
    bool fullscreen = config["fullscreen"];
    std::cout << "[C++] fullscreen: " << fullscreen << std::endl;
    
    int width = config["resolution"]["width"];
    std::cout << "[C++] width: " << width << std::endl;
    
    int heigth = config["resolution"]["heigth"];
    std::cout << "[C++] heigth: " << heigth << std::endl;

    sol::function factorial = lua["factorial"];
    int resultadoFact = factorial(5);
    std::cout << "[C++] 5! = " << resultadoFact << std::endl;

}

int main(int argc, char const *argv[]) {
    (void)argc;
    (void)argv;

    //std::cout << "Sol y Lua"<< std::endl;
    LuaTest();
    return 0;
}
