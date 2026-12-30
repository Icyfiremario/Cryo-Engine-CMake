#ifndef BEMODEL_H
#define BEMODEL_H

// STD
#include <vector>
#include <cassert>
#include <cstring>
#include <string>
#include <unordered_map>

// GLM
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/hash.hpp>

// Plog
#include <plog/Log.h>

// Freezer
#include <freezer/freezer.h>

// CryoCore
#include "../CEUtils.h"

// Macros
/// @brief Creates path string for a given model name
#define OBJ_MODEL(x) ("3D_Models/" x ".wobj")
#define MODEL(x) ("3D_Models/" x)


namespace CryoEngine::Common
{
    class CEModel
    {
    public:
        CEModel(const char* path);

    private:

        freezer::model model;
    };

}

#endif // BEMODEL_H
