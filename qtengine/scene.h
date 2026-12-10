#ifndef SCENE_H
#define SCENE_H

#include <vector>

#include <framework/object.h>


class Scene{
public:
    ~Scene();
    static Scene* Instance();
    const std::vector<alice::ObjectScene*>& GetScene() const;
    const alice::ObjectScene* GetObject(unsigned int id) const;
    void Insert( alice::ObjectScene *o);
    void Remove(int id);
private:
    Scene();
    static Scene *m_instance;
    std::vector<alice::ObjectScene*> m_scene;
};

#endif // SCENE_H
