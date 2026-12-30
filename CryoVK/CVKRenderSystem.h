#ifndef BVKRENDERSYSTEM_H
#define BVKRENDERSYSTEM_H

// STD
#include <memory>
#include <vector>
#include <cassert>

// GLM
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

// CryoVK
#include "CVKDevice.h"
#include "CVKPipeline.h"
#include "CVKFrameInfo.h"

class CVKRenderSystem
{
public:

    CVKRenderSystem(CVKDevice &device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
    ~CVKRenderSystem();

    CVKRenderSystem(const CVKRenderSystem &) = delete;
    CVKRenderSystem &operator=(const CVKRenderSystem &) = delete;

    void renderGameObjects(const FrameInfo& frameInfo) const;

private:

    CVKDevice &rSysDevice;

    std::unique_ptr<CVKPipeline> rSysPipeline;
    VkPipelineLayout rSysPipelineLayout;

    void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
    void createPipeline(VkRenderPass renderPass);
};


#endif // BVKRENDERSYSTEM_H
