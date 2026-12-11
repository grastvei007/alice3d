/*
 * Device_render.cpp
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#include <renderdevice/Device.h>
#include <renderdevice/modelmanager.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <SDL/SDL.h>
#include <SDL/SDL_opengl.h>
#include <renderdevice/render/light.h>
#include <renderdevice/render/vertex.h>
#include <framework/object.h>
#include <framework/movementcontroller.h>
#include <framework/object.h>

ALICE_BEGIN

void Device::ActivateLight(alice_lights l){
    if(!m_bUseShadder){
        // pass values to opnGL if no shadder.
    glLightfv(GL_LIGHT1, GL_AMBIENT, m_lights[l]->GetMaterial().GetKa() );
    glLightfv(GL_LIGHT1, GL_DIFFUSE, m_lights[l]->GetMaterial().GetKd() );
    glLightfv(GL_LIGHT1, GL_POSITION, m_lights[l]->GetPosition().toArray() );

    glEnable(GL_LIGHT1);
    glEnable(GL_LIGHTING);


    }
    if(!m_lightON) m_lightON = true;
}

void Device::SetCamera(const Matrix4 &orientation, const Vector3 &pos){
    glLoadIdentity();
    glMultMatrixf( orientation.Inverse().toArray() );
    glTranslatef( -pos[0], -pos[1], -pos[2] );
}

Camera &alice::Device::camera()
{
    return camera_;
}


void Device::BeginFrame(){

    glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    if(m_perspective == ALICE_TWOD){
        glMultMatrixf(m_view2D.toArray() );
    }else{
      //  std::cout << m_view3D << std::endl;

        glMultMatrixf(m_view3D.toArray() );
      //  glPushMatrix();
    }
}

void Device::DrawEnvironment(const Vector3 &pos){
    if( m_environment ){
        Matrix4 m;
        m.SetTranslateVector(pos);
        m_environment->Draw(m);
    }
}

void Device::EndFrame(){
	SDL_GL_SwapBuffers();
}

void Device::renderFrame()
{
    BeginFrame();

    SetCamera(camera_.rotation(), camera_.position());
    if(m_environment)
    {
        DrawEnvironment( camera_.position());
    }

    for(auto &object : scene_)
    {
        PushMatrix();
        MultMatrix(object.GetPosition());
        DrawObject(object.GetRenderID());
        PopMatrix();
    }

    EndFrame();
}

void Device::SetViewMatrix(const Matrix4 &mtx){
    if( m_perspective == ALICE_2D)
        m_view2D = mtx;
    else
        m_view3D = mtx;

}

void Device::SetModelMatrix(const Matrix4 &mtx){
    m_modelMatrix = mtx;
}

void Device::PushMatrix() const{
    glPushMatrix();
}

void Device::MultMatrix(const Matrix4 &mtx){
    glMultMatrixf(mtx.toArray() );
}

void Device::PopMatrix() const{
    glPopMatrix();
}

void Device::DrawObject(int id){
    ObjectDrawable *object = GetModelManager().GetObject(id);
    switch( object->GetObjectId() ){
        case ALICE_CUBE :
                DrawCube( object );
            break;
        case ALICE_MD2 :
                DrawMD2( object );

            break;
        default:
            std::cerr << "Try to render unsupported object" << std::endl;
            break;
    }
}


void Device::DrawObjectTriangle(int id){
//    std::cout << "kk2: " << id << std::endl;
    RenderModel rm = this->GetModelManager().GetModel(id);
	RenderPolygon **polygons = rm.GetPolygonList();
	//std::cout << rm.GetNumberMeshes() << std::endl;


	for(int i=0; i<rm.GetNumberMeshes(); i++){
        const RenderMesh &mesh = rm.GetMesh(i);
        const Skin skin = m_skinmanager->GetSkin( mesh.GetSkinId() );
        BindSkin(skin);
        const int *indicelist = mesh.GetIndices();
        for(int k=0; k<mesh.GetNumIndices(); k++){
             polygons[ indicelist[k] ]->Draw();

        }
        ReleaseSkin(skin);
	}
}

void Device::BindSkin(int id) const{
    if( id < 0) return;
    const Skin &skin = GetSkinManager()->GetSkin(id);
    BindSkin( skin );
}

void Device::BindSkin(const Skin &skin) const{
//glPushAttrib(GL_TEXTURE_BIT);
    if(m_lightON){
        if(m_bUseShadder){


        }else{
           // glPushAttrib(GL_TEXTURE_BIT);
                const Material &material = m_skinmanager->GetMaterial(skin.GetMaterialID() );
                glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, material.GetKa() );
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material.GetKd() );
                glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, material.GetKs() );
               // glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, material.GetKd() );
                glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, material.GetNs() );


                if(skin.Has( ALICE_TEXTURE2D ) ){
                    //std::cout << "lasdkjfladkjf" << std::endl;
                    glEnable( GL_TEXTURE_2D );
                    glBindTexture(GL_TEXTURE_2D, skin.GetTextureID( ALICE_TEXTURE2D ));
                }

        //    glPopAttrib();
        }
    }else{ // No Light
        if(m_bUseShadder){

        }else{
            Material material;
            if( skin.GetMaterialID() >= 0){
                material = m_skinmanager->GetMaterial(skin.GetMaterialID() );
            }else{
                material = *skin.GetMaterial();
            }
          //  std::cout << material << std::endl;
            glColor3fv( material.GetKd() );
//std::cout << "asdljaljflkjal"<<std::endl;
            if( skin.Has( ALICE_TEXTURE2D) ){

                glEnable( GL_TEXTURE_2D );
              //  std::cout << "Binding textureid: " << skin.GetTextureID( ALICE_TEXTURE2D ) << std::endl;
                glBindTexture(GL_TEXTURE_2D, skin.GetTextureID( ALICE_TEXTURE2D ));//skin.GetTextureID( ALICE_TEXTURE2D ) );
            }

        }

    }

}

void Device::ReleaseSkin(const Skin &skin) const{
 if(m_lightON){
        if(m_bUseShadder){


        }else{
            if( skin.Has( ALICE_TEXTURE2D) ){

                glDisable( GL_TEXTURE_2D );
            }


        }
    }else{ // No Light
        if(m_bUseShadder){

        }else{

            if( skin.Has( ALICE_TEXTURE2D) ){

                glDisable( GL_TEXTURE_2D );
            }

        }

    }
 //    glPopAttrib();
}

void Device::DrawObjectVertexArray(int id){

}


/** \brief Draw a model the render device supports.

    This draw a build in model or a model created by follow the guid lines
    to build a supported model.

    @param *m The model to be drawn.
    @see class Model
**/
void Device::DrawModel(Model *m){
    modeltype model = m->GetModelType();
    //TODO: rectangle need to get it's own draw rutine.
    if( model == RECTANGLE2D ){
                Rectangle2D *r = (Rectangle2D*)m;
        DrawRectangle2D(r);
    }else if( model == CUBE ){
//        DrawCube( (Cube*)m );
    }
}

void Device::addObjectToScene(ObjectScene &object)
{
    scene_.push_back(object);
}

ALICE_END
