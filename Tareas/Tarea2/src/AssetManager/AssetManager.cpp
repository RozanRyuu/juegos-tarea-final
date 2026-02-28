#include "AssetManager.hpp"

#include <SDL2/SDL_image.h>
#include <iostream>

/**
* @brief Constructor de la clase
*/
AssetManager::AssetManager() {
    std::cout << "[ASSETMANAGER] se ejecuta constructor" << std::endl;
}

/**
* @brief Destructor de la clase
*/
AssetManager::~AssetManager() {
    std::cout << "[ASSETMANAGER] se ejecuta destructor" << std::endl;
}

/**
* @brief funcion encargada de limpiar todos los assets
*/
void AssetManager::ClearAssets() {
    for (auto texture : textures) {
        SDL_DestroyTexture(texture.second);
    }
    textures.clear();

    for (auto font : fonts) {
        TTF_CloseFont(font.second);
    }
    fonts.clear();
    
}

/**
* @brief funcion encargada de agregar nuevas texturas
* @param SDL_Renderer* renderer
* @param const std::string& textureId, 
* @param const std::string& filePath
*/
void AssetManager::AddTexture(SDL_Renderer* renderer
    , const std::string& textureId, const std::string& filePath) {
    SDL_Surface* surface = IMG_Load(filePath.c_str());
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    textures.emplace(textureId, texture);
}

/**
* @brief funcion encargada de retornar una textura
* @param const std::string& textureId
* @return SDL_Texture*
*/
SDL_Texture* AssetManager::GetTexture(const std::string& textureId) {
    return textures[textureId];
}

/**
* @brief funcion encargada de agregar una nueva fuente
* @param const std::string& fontId, 
* @param const std::string& filePath,
* @param int fontSize
*/
void AssetManager::AddFont(const std::string& fontId, const std::string& filePath,
    int fontSize) {
    TTF_Font* font = TTF_OpenFont(filePath.c_str(), fontSize);
    if (font == NULL) {
        std::string error = TTF_GetError();
        std::cerr << "[ASSETMANAGER] " << error << std::endl;
        return;
    }
    fonts.emplace(fontId,font);
}

/**
* @brief funcion encargada de retornar una fuente
* @param const std::string& fontId, 
* @return TTF_Font*
*/
TTF_Font* AssetManager::GetFont(const std::string& fontId) {
    return fonts[fontId];
}