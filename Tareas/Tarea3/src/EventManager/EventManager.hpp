#ifndef EVENTMANAGER_HPP
#define EVENTMANAGER_HPP

#include "Event.hpp"
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <iostream>
#include <typeindex>

class IEventCallback {
    private:
        virtual void Call(Event& e) = 0;

    public:
        virtual ~IEventCallback() = default;

        void Execute(Event& e) {
            Call(e);
        }
};

template <typename TOwner, typename TEvent>
class EventCallback : public IEventCallback {
    private:
        typedef void (TOwner::*CallbackFunction)(TEvent&);

        TOwner* ownerInstance;
        CallbackFunction callbackFunction;

        virtual void Call(Event& e) override {
            std::invoke(callbackFunction, 
                ownerInstance, static_cast<TEvent&>(e));
        }
    public:
        EventCallback(TOwner* ownerInstance, CallbackFunction callbackFunction) {
            this->callbackFunction = callbackFunction;
            this->ownerInstance = ownerInstance;
        }
};

typedef std::list<std::unique_ptr<IEventCallback>> HandlerList;
class EventManager {
    private:
        std:: map<std::type_index, std::unique_ptr<HandlerList>> suscribers;

    public:
        EventManager(){
            std::cout << "[EventManager] se ejecuta constructor" << std::endl;
        };
    
        void Reset() {
            suscribers.clear();
        }

        template <typename TEvent, typename TOwner>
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