#ifndef ENTITY_H
#define ENTITY_H

#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <glm/glm.hpp>

#include <string> 

class Entity{

    public:

        int fontSize = 0;
        SDL_Color fontColor= {0, 0, 0};
        std::string message = "";
        glm::vec2 txtPos = glm::vec2();
        size_t txtWidth = 0;
        size_t txtHeigth = 0;
        double txtAngle = 0.0;
        SDL_Texture* txtTexture = nullptr;

        std::string label = "";
        std::string directory = "";
        SDL_Texture* imgTexture = nullptr;
        glm::vec2 pos = glm::vec2();
        glm::vec2 imgVel = glm::vec2();
        size_t imgWidth = 0;
        size_t imgHeigth = 0;
        SDL_Rect srcRect = {0, 0, 0, 0};
        double angle = 0.0;

        Entity();
        ~Entity();
};
#endif // !ENTITY_H