/*
 * =====================================================================================
 *
 *       Filename:  renderBsp.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/02/2011 01:35:19 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <renderdevice/render/renderBsp.h>
#include <GL/gl.h>
#include <math/include/matrix.h>
#include <renderdevice/RenderDevice.hpp>

ALICE_BEGIN



RenderBsp::RenderBsp(const std::string &filename) : Bsp(filename){
    RenderDevice *rd = rd->Instance();
    SkinManager *skinmanager = rd->GetSkinManager();
    // load the textures.
    for(unsigned int i=0; i<textures.size(); i++){
       skinmanager->LoadTexture( textures[i].name );
    }
    // get texture id's to all faces.
    for(unsigned int i=0; i<mapfaces.size(); ++i){
        std::string t = textures[ mapfaces[i].textureIndex].name;
        mapfaces[i].textureID = skinmanager->GetTextureID( t );
    }

}

RenderBsp::RenderBsp(const Bsp &bsp) : Bsp(bsp) {
    RenderDevice *rd = rd->Instance();
    SkinManager *skinmanager = rd->GetSkinManager();
    // load the textures.
    for(unsigned int i=0; i<textures.size(); i++){
       skinmanager->LoadTexture( textures[i].name );
    }
    // get texture id's to all faces.
    for(unsigned int i=0; i<mapfaces.size(); ++i){
        std::string t = textures[ mapfaces[i].textureIndex].name;
        mapfaces[i].textureID =  skinmanager->GetTextureID( t );
    }
}

RenderBsp::~RenderBsp(){

}

/** \brief Draw the bsp.

**/
void RenderBsp::Draw(const Matrix4 &camera){
    glFrontFace( GL_CW);
	glEnableClientState( GL_VERTEX_ARRAY );
	glEnableClientState( GL_TEXTURE_COORD_ARRAY);
	glClientActiveTextureARB( GL_TEXTURE0_ARB );

    // get id to leaf for the camera.
    Vector3 pos = camera.GetTranslationVector();
   // int id = findLeaf(  pos);
  //  std::cout << "DrawID: " << id << " pos:" << pos << std::endl;
    std::vector<int> visibleFaces;
    //visibleFaces.push_back(id);
    for(unsigned int i=0; i<mapfaces.size(); i++){
        visibleFaces.push_back(i);
    }


    // Draw visible faces.
    std::vector<int>::iterator iter;
	for(iter = visibleFaces.begin(); iter != visibleFaces.end(); iter++){


        const Face &face = mapfaces[ *iter ];

        switch(face.facetype){
            case FACE_POLYGON :
                drawPolygon(face);
                break;
            case FACE_PATCH :
                break;
            case FACE_MESH :
                drawPolygon(face);
                break;
            case FACE_BILLBOARD :
                break;
            default :
                break;

        }
	}

    glClientActiveTextureARB( GL_TEXTURE0_ARB );
	glDisableClientState( GL_TEXTURE_COORD_ARRAY );
	glDisableClientState( GL_VERTEX_ARRAY );
}


/** \brief Draw a polygon for the bsp tree.

**/
void RenderBsp::drawPolygon(const Face &face){
#if DEBUG
	if(face.textureID < 0){
		//std::cout << "RenderBsp::drawPolygon - No texture for polygon" << std::endl;
		return;
	}
#endif
    glEnable( GL_TEXTURE_2D );

	glVertexPointer(3, GL_FLOAT, sizeof(Q3MAPvertex), &(vertices[face.firstVertex].position) );
	glTexCoordPointer(2, GL_FLOAT, sizeof(Q3MAPvertex), &(vertices[face.firstVertex].texcoord[0] ) );

	glBindTexture( GL_TEXTURE_2D, face.textureID );

	glDrawElements( GL_TRIANGLES, face.numMesh, GL_UNSIGNED_INT, &meshverts[face.firstMesh]);
    glDisable( GL_TEXTURE_2D );
}


/** \brief Find the leaf that contains the position.

    @param &pos the position.
    @return int id to leaf node.

**/
int RenderBsp::findLeaf(const Vector3 &pos){
    int index = 0;
    while(index >= 0){
		const Q3MAPnode &node = nodes[index];
		const Plane &plane = planeArray[node.plane];

        int classified = (int)plane.Classify(pos);

		if(classified >= 0){ // in front
			index = node.children[0];
		}else{
			index = node.children[1];
		}
	}
	return -index -1;

}

ALICE_END

