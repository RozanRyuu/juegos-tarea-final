#ifndef CLICKABLECOMPONENT_HPP
#define CLICKABLECOMPONENT_HPP

/**
* @brief estructura que contiene los componentes para los elementos que son 
* clickeables dentro del juego
*/
struct ClickableComponent {
    bool isClicked;
    
    /**
    * @brief Constructor de la clase
    */
    ClickableComponent() {
        isClicked = false;
    }
};


#endif  //  CLICKABLECOMPONENT_HPP