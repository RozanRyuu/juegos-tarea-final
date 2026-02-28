#ifndef DAMAGESYSTEM_HPP
#define DAMAGESYSTEM_HPP

#include <memory>
#include <iostream>

#include "../ECS/ECS.hpp"
#include "../Components/CircleColliderComponent.hpp"
#include "../Components/LifeCountComponent.hpp"
#include "../Components/ScriptComponent.hpp"

#include "../EventManager/EventManager.hpp"
#include "../Events/CollisionEvent.hpp"

/**
* @brief Sistema encargado de manejar los eventos de da;o
* @details Hereda publicamente de System
* @see System
*/
class DamageSystem : public System {

    public:

        /**
        * @brief Constructor de la clase
        * @details Especifica las componentes que necesita tener una entidad 
        * para que pueda ser utilizada por el sistema
        */
        DamageSystem() {
            RequiredComponent<CircleColliderComponent>();
        };
        
        /**
        * @brief funcion encargadad de suscribirse al evento de colision
        * @param std::unique_ptr<EventManager>& eventManager, sirve para suscri
        * birse al evento
        */
        void SubscribeToCollisionEvent(std::unique_ptr<EventManager>& 
            eventManager) {
            eventManager->SuscribersToEvent<CollisionEvent, DamageSystem>
                (this, &DamageSystem::OnCollision);
        };

        /**
        * @brief funcion encargadad de resolver las colisiones
        * @param CollisionEvent& e, trae los datos del evento
        */
        void OnCollision(CollisionEvent& e){
            if (e.a.GetComponent<TagComponent>().tag == "Bullet" && 
                e.b.GetComponent<TagComponent>().tag == "Bullet") {
                return;
            }  else if ((e.a.GetComponent<TagComponent>().tag == "Bullet" && 
                e.b.GetComponent<TagComponent>().tag == "Bullet_enemy") ||( 
                e.b.GetComponent<TagComponent>().tag == "Bullet" && 
                e.a.GetComponent<TagComponent>().tag == "Bullet_enemy")) {
                return;
            } else if (e.a.GetComponent<TagComponent>().tag == "Enemy" && 
                e.b.GetComponent<TagComponent>().tag == "Enemy") {
                return;
            } else if ((e.a.GetComponent<TagComponent>().tag == "Enemy" && 
                e.b.GetComponent<TagComponent>().tag == "Bullet_enemy") || (
                e.b.GetComponent<TagComponent>().tag == "Enemy" && 
                e.a.GetComponent<TagComponent>().tag == "Bullet_enemy")) {
                return;
            } else if ((e.a.GetComponent<TagComponent>().tag == "Bullet" && 
                e.b.GetComponent<TagComponent>().tag == "Enemy") || (
                e.b.GetComponent<TagComponent>().tag == "Bullet" && 
                e.a.GetComponent<TagComponent>().tag == "Enemy")) {
                if (e.a.HasComponent<LifeCountComponent>()) {
                    if (e.a.GetComponent<LifeCountComponent>().lifeCount > 0) {
                        e.a.GetComponent<LifeCountComponent>().lifeCount -= 1;
                        e.b.Kill();
                        return;
                    } else {
                        e.a.GetComponent<ScriptComponent>().onClick();
                        e.a.Kill();
                        return;
                    }
                }
                if (e.b.HasComponent<LifeCountComponent>()) {
                    if (e.b.GetComponent<LifeCountComponent>().lifeCount < 0) {
                        e.b.GetComponent<LifeCountComponent>().lifeCount -= 1;
                        e.a.Kill();
                        return;
                    } else {
                        e.b.Kill();
                        return;
                    }
                }
                e.a.Kill();
                e.b.Kill();

            } else if ((e.a.GetComponent<TagComponent>().tag == "Bullet_enemy" && 
                e.b.GetComponent<TagComponent>().tag == "player") || (
                e.b.GetComponent<TagComponent>().tag == "Bullet_enemy" &&
                e.a.GetComponent<TagComponent>().tag == "player") || 
                (e.a.GetComponent<TagComponent>().tag == "Enemy" && 
                e.b.GetComponent<TagComponent>().tag == "player") || (
                e.b.GetComponent<TagComponent>().tag == "Enemy" &&
                e.a.GetComponent<TagComponent>().tag == "player")) {
                
                
                if (e.a.GetComponent<TagComponent>().tag == "player"){
                    e.a.GetComponent<ScriptComponent>().onClick();
                } else {
                    e.b.GetComponent<ScriptComponent>().onClick();
                }
                e.a.Kill();
                e.b.Kill();

            } else if ((e.a.GetComponent<TagComponent>().tag == "PowerUp" && 
                e.b.GetComponent<TagComponent>().tag == "player") || (
                e.b.GetComponent<TagComponent>().tag == "PowerUp" &&
                e.a.GetComponent<TagComponent>().tag == "player")) {
                return;

            } else if ((e.a.GetComponent<TagComponent>().tag == "level_2" && 
                e.b.GetComponent<TagComponent>().tag == "player") || (
                e.b.GetComponent<TagComponent>().tag == "level_2" &&
                e.a.GetComponent<TagComponent>().tag == "player")) {

                if (e.a.GetComponent<TagComponent>().tag == "level_2"){
                    e.a.GetComponent<ScriptComponent>().onClick();
                } else {
                    e.b.GetComponent<ScriptComponent>().onClick();
                }
                e.a.Kill();
                e.b.Kill();

            } else if ((e.a.GetComponent<TagComponent>().tag == "level_3" && 
                e.b.GetComponent<TagComponent>().tag == "player") || (
                e.b.GetComponent<TagComponent>().tag == "level_3" &&
                e.a.GetComponent<TagComponent>().tag == "player")) {

                if (e.a.GetComponent<TagComponent>().tag == "level_3"){
                    e.a.GetComponent<ScriptComponent>().onClick();
                } else {
                    e.b.GetComponent<ScriptComponent>().onClick();
                }
                e.a.Kill();
                e.b.Kill();

            } else if ((e.a.GetComponent<TagComponent>().tag == "level_menu" && 
                e.b.GetComponent<TagComponent>().tag == "player") || (
                e.b.GetComponent<TagComponent>().tag == "level_menu" &&
                e.a.GetComponent<TagComponent>().tag == "player")) {

                if (e.a.GetComponent<TagComponent>().tag == "level_menu"){
                    e.a.GetComponent<ScriptComponent>().onClick();
                } else {
                    e.b.GetComponent<ScriptComponent>().onClick();
                }
                e.a.Kill();
                e.b.Kill();

            }    
        };
};

#endif  //  DAMAGESYSTEM_HPP