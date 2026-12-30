#ifndef BVKMODEL_H
#define BVKMODEL_H

// STD
#include <vector>
#include <cassert>
#include <cstring>
#include <memory>
#include <unordered_map>

// GLM
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/hash.hpp>

// CryoCore
#include "../CryoCore/CEUtils.h"

// CryoVK
#include "CVKDevice.h"
#include "CVKBuffer.h"

class CVKModel
{
public:

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 color;
        glm::vec3 normal;
        glm::vec2 uv;

        static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
        static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();

        bool operator==(const Vertex& other) const { return position == other.position && color == other.color && normal == other.normal && uv == other.uv; };
    };

    struct Builder
    {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;

        void loadModels(const std::string& filePath);
    };

    CVKModel(CVKDevice &device, const CVKModel::Builder& builder);
    ~CVKModel();

    CVKModel(const CVKModel&) = delete;
    CVKModel& operator=(const CVKModel&) = delete;

    static std::unique_ptr<CVKModel> createModelFromFile(CVKDevice &device, const std::string& filePath);

    void bind(VkCommandBuffer commandBuffer) const;

    void draw(VkCommandBuffer commandBuffer) const;

private:

    CVKDevice &modelDevice;

    std::unique_ptr<CVKBuffer> vertexBuffer;
    uint32_t vertexCount;

    std::unique_ptr<CVKBuffer> indexBuffer;
    uint32_t indexCount;
    bool hasIndexBuffer = false;

    void createVertexBuffers(const std::vector<Vertex>& vertices);
    void createIndexBuffers(const std::vector<uint32_t>& indices);

};


#endif // BVKMODEL_H
