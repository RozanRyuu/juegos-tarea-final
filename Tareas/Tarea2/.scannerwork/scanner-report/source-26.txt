#ifndef ASSETMANAGER_HPP
#define ASSETMANAGER_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include <map>
#include <string>


/**
* @brief Clase encargada de manejar los assets de los juegos
*/
class AssetManager {
    private:
        std::map<std::string, SDL_Texture*> textures;
        std::map<std::string, TTF_Font*> fonts;

    public:
        /**
        * @brief Constructor de la clase
        */
        AssetManager();

        /**
        * @brief Destructor de la clase
        */
        ~AssetManager();

        /**
        * @brief funcion encargada de limpiar todos los assets
        */
        void ClearAssets();

        /**
        * @brief funcion encargada de agregar nuevas texturas
        * @param SDL_Renderer* renderer
        * @param const std::string& textureId, 
        * @param const std::string& filePath
        */
        void AddTexture(SDL_Renderer* renderer, const std::string& textureId
            , const std::string& filePath);
        
        /**
        * @brief funcion encargada de retornar una textura
        * @param const std::string& textureId
        * @return SDL_Texture*
        */
        SDL_Texture* GetTexture(const std::string& textureId);

        /**
        * @brief funcion encargada de agregar una nueva fuente
        * @param const std::string& fontId, 
        * @param const std::string& filePath,
        * @param int fontSize
        */
        void AddFont(const std::string& fontId, const std::string& filePath,
            int fontSize);
        
        /**
        * @brief funcion encargada de retornar una fuente
        * @param const std::string& fontId, 
        * @return TTF_Font*
        */
        TTF_Font* GetFont(const std::string& fontId);
};

#endif  //  ASSETMANAGER_HPP