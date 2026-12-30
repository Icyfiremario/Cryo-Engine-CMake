#include "CEModel.h"

CryoEngine::Common::CEModel::CEModel(const char* path) : model(freezer::model::builder::loadModelFromFile(path))
{
    PLOGI << "Loading model from " << path;
}
