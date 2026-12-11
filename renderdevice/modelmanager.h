#ifndef MODELMANAGER_H
#define MODELMANAGER_H

#include <vector>

#include <framework/types.h>

ALICE_BEGIN

class RenderModel;
class Obj;
class ObjectScene;
class ObjectDrawable;


class ModelManager{
public:
    ModelManager();
    ~ModelManager();

    int AddModel(const RenderModel &rendermodel);
    int AddModel(const char *Filename);
    int AddModel(const Obj &obj);
    //int AddModel(const Object *object, const Bitfields &properties);
    int AddModel(const ObjectScene &object);
    RenderModel GetModel(int id);
    ObjectDrawable* GetObject(int id);

private:
    int LoadObj(const char *filename);
    std::vector<RenderModel> m_models; // keep a while, for comp.
    std::vector<ObjectDrawable*> m_objects;
};

ALICE_END

#endif // MODELMANAGER_H
