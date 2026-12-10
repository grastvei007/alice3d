/*
 * =====================================================================================
 *
 *       Filename:  main.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/18/2011 04:46:13 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef MAIN_H
#define MAIN_H

#include <iostream>



#include <renderdevice/RenderDevice.hpp>
#include <framework/movementcontroller.h>
#include <io/Keyboard.h>
#include <framework/bsp.h>
#include <math/include/vector.h>
#include <math/include/matrix.h>
#include <math/include/ray.h>
#include <framework/object.h>
#include <framework/timer.h>
#include <io/GamePad.h>
#include <framework/cube.h>
#include <framework/MD2.h>
using namespace alice;


#include "player.h"
#include "level.h"
#include "bullet.h"


class Engine{
    public:
        Engine();
        ~Engine();

        void Init();
        void Run();
        void Load();

    private:
        bool                        m_running;
        Player                      m_player;
        //MovementController3DXbox    *m_controller;
        RenderDevice                *m_renderdevice;
        Keyboard                    *m_keyboard;
        Bsp                         m_bsp;
//        Cube                        m_cube;
};

class Scene{
    public:
        ~Scene();
        static Scene* Instance();
        const std::vector<ObjectScene*>& GetScene() const;
        const ObjectScene* GetObject(unsigned int id) const;
        void Insert( ObjectScene *o);
        void Remove(int id);
    private:
        Scene();
        static Scene *m_instance;
        std::vector<ObjectScene*> m_scene;
};




#endif
