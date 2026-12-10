#ifndef OBJECT_NO_MOTION_H
#define OBJECT_NO_MOTION_H

#include<framework/types.h>
#include<framework/object.h>
#include<framework/movement.h>

ALICE_BEGIN

class ObjectNoMotion : public Object, public Movement{
    public:
        ObjectNoMotion();
        virtual ~ObjectNoMotion();

        void Update(float elapsed_time);
        void Draw();
        void SetRenderID(int id);


        void SetRotation( const Vector3 &rot);


        void UpdatePosition(float elapsed_time);
        const Matrix4& GetPosition();
        void RecalculateAxis();

    protected:
};


ALICE_END

#endif
