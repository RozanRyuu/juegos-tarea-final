#ifndef TEXTCOMPONENT_HPP
#define TEXTCOMPONENT_HPP

#include <SDL2/SDL.h>

#include <string>

/**
* @brief estructura que contiene los componentes para el manejo de los textos
*/
struct TextComponent {

    std::string text;
    std::string fontId;
    SDL_Color color;
    int width;
    int height;

    /**
    * @brief Constructor de la clase
    * @param const std::string& text = "", 
    * @param const std::string& fontId = "",
    * @param u_char r = 0, 
    * @param u_char g = 0, 
    * @param u_char b = 0, 
    * @param u_char a = 0
    */
    TextComponent(const std::string& text = "", const std::string& fontId = "",
        u_char r = 0, u_char g = 0, u_char b = 0, u_char a = 0){
        this->text = text;
        this->fontId = fontId;
        this->color.r = r;
        this->color.g = g;
        this->color.b = b;
        this->color.a = a;
        this->height = 0;
        this->width = 0;
    }
};


#endif  //  TEXTCOMPONENT_HPP