#include "SceneLoader.hpp"

#include <iostream>
#include <glm/glm.hpp>
#include <sol/sol.hpp>

#include "../Components/AnimationComponent.hpp"
#include "../Components/CircleColliderComponent.hpp"
#include "../Components/RigidBodyComponent.hpp"
#include "../Components/ScriptComponent.hpp"
#include "../Components/SpriteComponent.hpp"
#include "../Components/TextComponent.hpp"
#include "../Components/TrasnformComponent.hpp"
#include "../Components/ClickableComponent.hpp"
#include "../Components/CameraFollowComponent.hpp"
#include "../Components/BoxColliderComponent.hpp"
#include "../Components/TagComponent.hpp"
#include "../Components/ShootingComponent.hpp"
#include "../Components/LifeCountComponent.hpp" 
#include "../Components/ScoreComponent.hpp"


/**
* @brief Constructor de la clase
*/
SceneLoader::SceneLoader(){
    std::cout << "[SCENELOADER] se ejecuta constructor" << std::endl;
}

/**
* @brief Destructor de la clase
*/       
SceneLoader::~SceneLoader() {
    std::cout << "[SCENELOADER] se ejecuta destructor" << std::endl;
}

/**
* @brief Funcion encargada de hacer la carga de las escenas desde los 
* archivos de configuracion de lua 
* @param const std::string& scenePath, 
* @param sol::state& lua,
* @param std::unique_ptr<AssetManager>& assetManager,
* @param std::unique_ptr<ControllerManager>& controllerManager,
* @param std::unique_ptr<Registry>& registry, SDL_Renderer* renderer
*/ 
void SceneLoader::LoadScene(const std::string& scenePath, sol::state& lua,
    std::unique_ptr<AssetManager>& assetManager,
    std::unique_ptr<ControllerManager>& controllerManager,
    std::unique_ptr<Registry>& registry, SDL_Renderer* renderer) {

    std::cout << scenePath << std::endl;
    sol::load_result script_result = lua.load_file(scenePath);
    if (!script_result.valid()) {
        sol::error err = script_result;
        std::string errMesssage = err.what();
        std::cerr << "[SCENELOADER]" << errMesssage << std::endl;
        return;
    }
    lua.script_file(scenePath);
    sol::table scene = lua["scene"];

    sol::table sprites = scene["sprites"];
    LoadSprites(renderer, sprites, assetManager);

    sol::table fonts = scene["fonts"];
    LoadFonts(fonts, assetManager);

    sol::table buttons = scene["buttons"];
    LoadButtons(buttons, controllerManager);

    sol::table keys = scene["keys"];
    LoadKeys(keys, controllerManager);

    sol ::table entities = scene["entities"];
    LoadEntities(lua, entities, registry);
}


/**
* @brief Funcion encargada de hacer la carga de los sprites de los archivos de
* lua
* @param SDL_Renderer* renderer
* @param const sol::table& sprites
* @param std::unique_ptr<AssetManager>& assetManager,
*/ 
void SceneLoader::LoadSprites(SDL_Renderer* renderer, const sol::table& sprites,
    std::unique_ptr<AssetManager>& AssetManager){
    int index = 0;
    while (true) {
        sol::optional<sol::table> hasSprite = sprites[index];
        if (hasSprite == sol::nullopt) {
            break;
        }
        sol::table sprite = sprites[index];

        std::string assetId = sprite["assetId"];
        std::string filePath = sprite["filePath"];

        AssetManager->AddTexture(renderer, assetId, filePath);

        index++;
    }
     
}

/**
* @brief Funcion encargada de hacer la carga de los las teclas directo del 
* archivo de lua
* @param const sol::table& keys, 
* @param std::unique_ptr<ControllerManager>& controllerManager
*/ 
void SceneLoader::LoadKeys(const sol::table& keys, 
    std::unique_ptr<ControllerManager>& controllerManager) {
    int index = 0;
    while (true) {
        sol::optional<sol::table> hasKey = keys[index];
        if (hasKey == sol::nullopt) {
            break;
        }
        sol::table key = keys[index];

        std::string name = key["name"];
        int keyCode = key["key"];

        controllerManager->AddActionKey(name, keyCode);
        index++;
    }
}

/**
* @brief Funcion encargada de hacer la carga de los las entidades directo del 
* archivo de lua
* @param sol::state& lua, const sol::table& entities, 
* @param std::unique_ptr<Registry>& registry
*/    
void SceneLoader::LoadEntities(sol::state& lua, const sol::table& entities,
    std::unique_ptr<Registry>& registry) {
    int index = 0;
    while (true) {
        sol::optional<sol::table> hasEntity = entities[index];
        if (hasEntity == sol::nullopt) {
            break;
        }
        sol::table entity = entities[index];

        Entity newEntity = registry->CreateEntity();

        sol::optional<sol::table> hasComponents = entity["components"];
        if (hasComponents != sol::nullopt) {
            sol::table components = entity["components"];

            sol::optional<sol::table> hasAnimation = components["animation"];
            if (hasAnimation != sol::nullopt) {
                newEntity.AddComponent<AnimationComponent>(
                    components["animation"]["num_frames"],
                    components["animation"]["speed_rate"],
                    components["animation"]["is_loop"]
                );
            }

            sol::optional <sol::table> hasBoxCollider = 
                components["box_collider"];
            if (hasBoxCollider != sol::nullopt) {
                newEntity.AddComponent<BoxColliderComponent>(
                    components["box_collider"]["width"],
                    components["box_collider"]["height"],
                    glm::vec2(
                        components["box_collider"]["offset"]["x"],
                        components["box_collider"]["offset"]["y"]
                    )
                );
            }

            sol::optional<sol::table> hasCameraFollow = 
                components["camera_follow"];
            if (hasCameraFollow != sol::nullopt) {
                newEntity.AddComponent<CameraFollowComponent>();
            }

            sol::optional<sol::table> hasClickeable = components["clickable"];
            if (hasClickeable != sol::nullopt) {
                newEntity.AddComponent<ClickableComponent>(
                    
                );
            }

            sol::optional<sol::table> hasCircleCollider = 
                components["circle_collider"];
            if (hasCircleCollider != sol::nullopt) {
                newEntity.AddComponent<CircleColliderComponent>(
                    components["circle_collider"]["radius"],
                    components["circle_collider"]["width"],
                    components["circle_collider"]["height"]
                );
            }

            sol::optional<sol::table> hasRigidbody = components["rigidbody"];
            if (hasRigidbody != sol::nullopt) {
                newEntity.AddComponent<RigidBodyComponent>(
                    glm::vec2(
                        components["rigidbody"]["velocity"]["x"],
                        components["rigidbody"]["velocity"]["y"]
                    )
                );
            }

            sol::optional<sol::table> hasScript = components["script"];
            if (hasScript != sol::nullopt) {
                lua["on_collision"] = sol::nil;
                lua["update"] = sol::nil;
                lua["on_click"] = sol::nil;

                std::string path = components["script"]["path"];
                lua.script_file(path);

                sol::optional<sol::function> hasOnCollision = lua ["on_collision"];
                sol::function onCollision = sol::nil;
                if (hasOnCollision != sol::nullopt) {
                    onCollision = lua["on_collision"];
                }

                sol::optional<sol::function> hasOnClick = lua["on_click"];
                sol::function onClick = sol::nil;

                if(hasOnClick != sol::nullopt) {
                    onClick = lua["on_click"];
                }

                sol::optional<sol::function> hasUpdate = lua["update"];
                sol::function update = sol::nil;

                if (hasUpdate != sol::nullopt) {
                    update = lua["update"];
                } 
                
                newEntity.AddComponent<ScriptComponent>(onCollision, update, onClick);
            }
            
            sol::optional<sol::table> hasSprite = components["sprite"];
            if (hasSprite != sol::nullopt) {
                newEntity.AddComponent<SpriteComponent>(
                    components["sprite"]["assetId"],
                    components["sprite"]["width"],
                    components["sprite"]["height"],
                    components["sprite"]["src_rect"]["x"],
                    components["sprite"]["src_rect"]["y"]
                );
            }

            sol::optional<sol::table> hasText = components["text"];
            if (hasText != sol::nullopt) {
                newEntity.AddComponent<TextComponent>(
                    components["text"]["text"],
                    components["text"]["fontId"],
                    components["text"]["r"],
                    components["text"]["g"],
                    components["text"]["b"],
                    components["text"]["a"]
                );
            }
            
            sol::optional <sol::table> hasTag = components["tag"];
            if (hasTag != sol::nullopt) {
                std::string tag = components["tag"]["tag"];
                newEntity.AddComponent<TagComponent>(tag);
            }
            
            sol::optional<sol::table> hasTransform = components["transform"];
            if (hasTransform != sol::nullopt) {
                newEntity.AddComponent<TransformComponent>(
                    glm::vec2(
                        components["transform"]["position"]["x"],
                        components["transform"]["position"]["y"]
                    ),
                    glm::vec2(
                        components["transform"]["scale"]["x"],
                        components["transform"]["scale"]["y"]
                    ),
                    components["transform"]["rotation"]
                );
            }

            sol::optional <sol::table> hasShooting = components["shooting"];
            if (hasShooting != sol::nullopt) {
                newEntity.AddComponent<ShootingComponent>(
                    components["shooting"]["cooldown"],
                    components["shooting"]["bulletLifeTime"]
                );
            }


            sol::optional<sol::table> hasLifeCount = components["life_count"];
            if (hasLifeCount != sol::nullopt) {
                int lifes = components["life_count"]["lifes"];
                newEntity.AddComponent<LifeCountComponent>(
                    lifes
                );
            }

            sol::optional<sol::table> hasScore = components["score"];
            if (hasScore != sol::nullopt) {
                newEntity.AddComponent<ScoreComponent>();
            }

        }
        index++;
    }
}

/**
* @brief Funcion encargada de hacer la carga de los las fuentes directo del 
* archivo de lua
* @param const sol::table& fonts
* @param std::unique_ptr<AssetManager>& assetManager
*/
void SceneLoader::LoadFonts(const sol::table& fonts
    ,std::unique_ptr<AssetManager>& assetManager) {
    int index = 0;
    while (true) {
        sol::optional<sol::table> hasFont = fonts[index];
        if (hasFont == sol::nullopt) {
            break;
        }
        sol::table font = fonts[index];
        std::string fontId = font["fontId"];
        std::string filePath = font["filePath"];
        int size = font["fontSize"];
        assetManager->AddFont(fontId, filePath, size);
        index++;
    }
    
}

/**
* @brief Funcion encargada de hacer la carga de los botones directo del 
* archivo de lua
* @param const sol::table& buttons, 
* @param std::unique_ptr<ControllerManager>& controllerManager
*/
void SceneLoader::LoadButtons(const sol::table& buttons, 
    std::unique_ptr<ControllerManager>& controllerManager) {
    int index = 0;
    while (true) {
        sol::optional<sol::table> hasButtons = buttons[index];
        if (hasButtons == sol::nullopt) {
            break;
        }
        sol::table button = buttons[index];

        std::string name = button["name"];
        int buttonCode = button["button"];

        controllerManager->AddMouseButton(name, buttonCode);
        index++;
    }
}