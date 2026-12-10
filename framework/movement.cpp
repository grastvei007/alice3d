#include<framework/movement.h>

ALICE_BEGIN

Movement::Movement() : m_mtxPosition()
{

}

Movement::~Movement(){

}

void Movement::SetPosition(const Vector3 &pos){
    m_mtxPosition.Set(_41, pos[0] );
    m_mtxPosition.Set(_42, pos[1] );
    m_mtxPosition.Set(_43, pos[2] );
}

ALICE_END
