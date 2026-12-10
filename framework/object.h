/*
 * =====================================================================================
 *
 *       Filename:  object.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/18/2011 05:50:09 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef OBJECT_H
#define OBJECT_H

#include <framework/types.h>
#include <math/include/ray.h>
#include <framework/movementcontroller.h>
ALICE_BEGIN

enum ObjectId{
    ALICE_MD2,
    ALICE_CUBE
};



class Object{
public:
    virtual int GetObjectId() const = 0;
};

class ObjectDrawable : public Object{
    public :
        virtual void Draw() const = 0;
        virtual void SetSkinId(int id) = 0;
};

class ObjectScene : public Object,  public MovementController3D {
    public:
        ObjectScene(){;}
        ObjectScene(const ObjectScene &obj);
        int GetObjectId() const;// { return 1;}
        void SetObjectID(int id);
        void SetRenderId(int id);
        int GetRenderID() const;

        virtual bool Collide(ObjectScene *obj, int *type);
        virtual void DoCollide(int type);
        virtual float GetRadius() const;

        void setRenderId(int id) {m_renderID = id;}
    protected:
        int m_renderID;
        int m_objectID;

};


ALICE_END

#endif

