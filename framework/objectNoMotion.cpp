#include<alice/objectNoMotion.h>

ALICE_BEGIN

ObjectNoMotion::ObjectNoMotion() : Object(), Movement() {


}

ObjectNoMotion::~ObjectNoMotion(){

}

void ObjectNoMotion::Update(float elapsed_time){
}
void ObjectNoMotion::Draw(){
}

void ObjectNoMotion::SetRenderID(int id){
    m_renderID = id;
}


void ObjectNoMotion::SetRotation( const Vector3 &rot){
}


void ObjectNoMotion::UpdatePosition(float elapsed_time){
}
const Matrix4& ObjectNoMotion::GetPosition(){
    return m_mtxPosition;
}
void ObjectNoMotion::RecalculateAxis(){
}

ALICE_END
