#ifndef PHYSICSSYSTEM_HPP
#define PHYSICSSYSTEM_HPP

#include "../ECS/ECS.hpp"
#include "../Components/RigidBodyComponent.hpp"

class PhysicsSystem : public System {
    public:
        PhysicsSystem() {
            RequiredComponent<RigidBodyComponent>();
        }

        void Update() {
            for (auto entity : GetSystemEntities()) {
                auto& rigidbody = entity.GetComponent<RigidBodyComponent>();

                if (rigidbody.isDynamic) {
                    rigidbody.sumForces += glm::vec2(0.0f, 9.8 * rigidbody.mass
                    * 64);
                }
            }
        }
};

#endif  //  PHYSICSSYSTEM_HPP