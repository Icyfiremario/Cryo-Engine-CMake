#ifndef BVKOBJECT_H
#define BVKOBJECT_H

// STD
#include <memory>
#include <unordered_map>

// GLM
#include <glm/gtc/matrix_transform.hpp>

// CryoVK
#include "CVKModel.h"

struct TransformComponent
{
    glm::vec3 translation{};
    glm::vec3 scale{1.f, 1.f, 1.f };
    glm::vec3 rotation{};

    [[nodiscard]] glm::mat4 mat4() const;
    [[nodiscard]] glm::mat3 normalMatrix() const;
};

struct PointLightComponent
{
    float lightIntensity{ 1.f };
};

class CVKObject
{
public:

    using id_t = unsigned int;
    using Map = std::unordered_map<id_t, CVKObject>;

    std::shared_ptr<CVKModel> model;
    glm::vec3 color{};
    TransformComponent transform{};

    std::unique_ptr<PointLightComponent> pointLight = nullptr;

    static CVKObject createGameObject()
    {
        static id_t currentId = 0;

        return CVKObject{ currentId++ };
    }

    CVKObject(const CVKObject&) = delete;
    CVKObject& operator=(const CVKObject&) = delete;
    CVKObject(CVKObject&&) = default;
    CVKObject& operator=(CVKObject&&) = default;

    static CVKObject makePointLight(float intensity = 10.f, float radius = .1f, glm::vec3 color = glm::vec3(1.f));

    [[nodiscard]] id_t getId() const { return id; }

private:

    id_t id;

    explicit CVKObject(const id_t objectId) : id{ objectId} {}
};


#endif // BVKOBJECT_H
