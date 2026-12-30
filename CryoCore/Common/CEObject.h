#ifndef BEOBJECT_H
#define BEOBJECT_H

// STD
#include <memory>
#include <unordered_map>

// GLM
#include <glm/gtc/matrix_transform.hpp>

// CryoCore
#include "CEModel.h"

namespace CryoEngine::Common
{
    // TODO: Create ECS system for the CEObject class

    struct TransformComponent
    {
        glm::vec3 translation {};
        glm::vec3 scale {1.f, 1.f, 1.f};
        glm::vec3 rotation {};

        glm::mat4 mat4();
        glm::mat4 normalMatrix() const;
    };

    struct PointLightComponent // More for the vulkan point light shader than for general game objects. TODO: Make this BVKModel specific.
    {
        float lightIntensity { 1.f };
    };

    class CEObject
    {
    public:

        // TODO: Convert to be easily abstracted for each API.

        using id_t = unsigned int;
        using Map = std::unordered_map<id_t, CEObject>;

        std::shared_ptr<CEModel> model;
        glm::vec3 color {};
        TransformComponent transform {};

        std::unique_ptr<PointLightComponent> pointLight = nullptr;

        static CEObject createGameObject()
        {
            static id_t currentId = 0;
            return CEObject{currentId++ };
        }

        CEObject(const CEObject&) = delete;
        CEObject& operator=(const CEObject&) = delete;
        CEObject(CEObject&&) = default;
        CEObject& operator=(CEObject&&) = default;

        static CEObject makePointLight(float intensity = 10.f, float radius = .1f, glm::vec3 color = glm::vec3(1.f));

        id_t getId() const { return id; };

    private:
        id_t id;

        explicit CEObject(const id_t id) : id(id) {}
    };
}

#endif // BEOBJECT_H
