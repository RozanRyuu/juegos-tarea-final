#ifndef TAGCOMPONENT_HPP
#define TAGCOMPONENT_HPP

#include <string>

/**
* @brief estructura que contiene los componentes para el manejo de los identifi-
* cadores de las entidades
*/
struct TagComponent {

    std::string tag;

    /**
    * @brief Constructor de la clase
    * @param const std::string& tag = ""
    */
    TagComponent(const std::string& tag = "") {
        this->tag = tag;
    }
};


#endif  //  TAGCOMPONENT_HPP