#ifndef EVENTMANAGER_HPP
#define EVENTMANAGER_HPP

#include "Event.hpp"
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <iostream>
#include <typeindex>

/**
* @brief Clase interfaz para los callbacks de los eventos
*/
class IEventCallback {
    private:
        /**
        * @brief Constructor virtual de la clase
        * @param Event& e
        */
        virtual void Call(Event& e) = 0;

    public:
        /**
        * @brief Destructor virtual de la clase
        * @param Event& e
        */
        virtual ~IEventCallback() = default;

        /**
        * @brief Funcion que ejecuta la funcion callback
        * @param Event& e
        */
        void Execute(Event& e) {
            Call(e);
        }
};

template <typename TOwner, typename TEvent>
/**
* @brief Clase encargada del manejo de los callbacks
* @details hereda de IEventCallback
* @see IEventCallback
*/
class EventCallback : public IEventCallback {
    private:
        typedef void (TOwner::*CallbackFunction)(TEvent&);

        TOwner* ownerInstance;
        CallbackFunction callbackFunction;

        /**
        * @brief Funcion que sobreescribe el metodo call heredado
        * @param Event& e
        */
        virtual void Call(Event& e) override {
            std::invoke(callbackFunction, 
                ownerInstance, static_cast<TEvent&>(e));
        }
    public:
        
        /**
        * @brief Constructor de la clase
        * @param TOwner* ownerInstance,
        * @param CallbackFunction callbackFunction
        */
        EventCallback(TOwner* ownerInstance, CallbackFunction callbackFunction) {
            this->callbackFunction = callbackFunction;
            this->ownerInstance = ownerInstance;
        }
};

typedef std::list<std::unique_ptr<IEventCallback>> HandlerList;
/**
* @brief Clase encargada del manejo de los eventos del juego
*/
class EventManager {
    private:
        std:: map<std::type_index, std::unique_ptr<HandlerList>> suscribers;

    public:

        /**
        * @brief Constructor de la clase
        */
        EventManager(){
            std::cout << "[EventManager] se ejecuta constructor" << std::endl;
        };

        /**
        * @brief funcion encargada de limpiar las subscripciones
        */
        void Reset() {
            suscribers.clear();
        }

        template <typename TEvent, typename TOwner>
        /**
        * @brief funcion encargada de subscribirse a un evento
        * @param TOwner* ownerInstance 
        * @param void (TOwner::*callbackFunction)(TEvent&)
        */
        void SuscribersToEvent(TOwner* ownerInstance
            , void (TOwner::*callbackFunction)(TEvent&)){
            if(!suscribers[typeid(TEvent)].get()) {
                suscribers[typeid(TEvent)] = std::make_unique<HandlerList>();
            }
            auto suscriber = std::make_unique<EventCallback<TOwner, TEvent>>(
                ownerInstance, callbackFunction);
            suscribers[typeid(TEvent)]->push_back(std::move(suscriber));
        }

        template <typename TEvent, typename... TArgs>
        /**
        * @brief funcion encargada de emitir los eventos necesarios
        * @param TArgs&&... args
        */
        void EmitEvent(TArgs&&... args) {
            auto handlers = suscribers[typeid(TEvent)].get();
            if (handlers) {
                for (auto it = handlers->begin(); it != handlers->end(); it++) {
                    auto handler = it->get();
                    TEvent event(std::forward<TArgs>(args)...);
                    handler->Execute(event);
                }
            }
        }

};

#endif  //  EVENTMANAGER_HPP