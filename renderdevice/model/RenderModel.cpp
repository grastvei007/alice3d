/*
 * RenderModel.cpp
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#include <alice/renderdevice/RenderModel.hpp>
#include <alice/renderdevice/RenderDevice.hpp>
#include <alice/renderdevice/Skin.hpp>
#include <memory.h>
#include <iostream>
#include <alice/renderdevice/render/vertex.h>

ALICE_BEGIN

RenderModel::RenderModel(const char *name) :
    m_properties(),
    m_numPolygons(0),
    m_numVertices(0)

{
    m_objectName = name;
    m_polygons = NULL;
	m_meshes = NULL;
	m_numMeshes = 0;
	m_vertices = NULL;
}

RenderModel::RenderModel(const RenderModel &rm) :
    m_properties(rm.m_properties)
{
    m_numMeshes = rm.m_numMeshes;
    m_objectName = rm.m_objectName;
    m_numMeshes = rm.m_numMeshes;
    m_meshes = new RenderMesh *[rm.m_numMeshes];
    for(size_t i=0; i<rm.m_numMeshes; i++){
        m_meshes[i] = new RenderMesh( *rm.m_meshes[i] );
    }
    m_numPolygons = rm.m_numPolygons;
    if(rm.m_polygons){
        m_polygons = new RenderPolygon *[m_numPolygons];
        for(size_t i=0; i<m_numPolygons; i++){
            m_polygons[i] = new RenderPolygon( *rm.m_polygons[i] );
        }

    }else{
        m_polygons = NULL;
    }

    m_vertices = NULL;
}

RenderModel::RenderModel(const Obj &obj) :
    m_properties(),
    m_numMeshes(0),
    m_numPolygons(0),
    m_numVertices(0)
{
    m_polygons = NULL;

    std::cout << "RENDERMODEL" << std::endl;
    m_objectName = obj.GetName();
    if( obj.NumberPolygons() > 0){
        m_polygons = new RenderPolygon *[ obj.NumberPolygons() ];
        m_numPolygons = obj.NumberPolygons();
        m_vertices = new float[ size_VERTEX_VTN * (obj.GetNumberVertices()) ];
        VERTEX_VTN *VTN_array = (VERTEX_VTN*)m_vertices;
        std::vector<Polygon> poly(obj.GetPolygons() );

//        size_t points = 0;
        for(size_t i=0; i<poly.size(); i++){
            //std::cout << poly[i] << std::endl;
            m_polygons[i] = new RenderPolygon( poly[i] );

//            size_t index = 0;
            const Vector3 *p = poly[i].GetPoints();
            //std::cout << " -d: " << poly[i].GetNumberPoints() << std::endl;
            for(size_t t=0; t<poly[i].GetNumberPoints(); t++){
                //std::cout << "ttt" << std::endl;
                VTN_array[m_numVertices].x = p[t][0];
                VTN_array[m_numVertices].y = p[t][1];
                VTN_array[m_numVertices].z = p[t][2];

                const Vec2 *texcoord = poly[i].GetTexcoord();
                if(texcoord){
                    VTN_array[m_numVertices].t0 = texcoord[t].x;
                    VTN_array[m_numVertices].s0 = texcoord[t].y;
                }else{
                    VTN_array[m_numVertices].t0 = 0.0;
                    VTN_array[m_numVertices].s0 = 0.0;
                }
                const Vector3 *normals = poly[i].GetNormals();
                if(normals){
                    VTN_array[m_numVertices].nx = normals[t][0];
                    VTN_array[m_numVertices].ny = normals[t][1];
                    VTN_array[m_numVertices].nz = normals[t][2];
                }else{
                    VTN_array[m_numVertices].nx = 0.0;
                    VTN_array[m_numVertices].ny = 0.0;
                    VTN_array[m_numVertices].nz = 0.0;
                }

                m_numVertices++;
            }
        }

    }
    std::cerr << "Building meshes" << std::endl;
    RenderDevice *rd = rd->Instance();
    size_t d = obj.GetNumberMeshes();
    std::cout << "dkldl " << d << std::endl;
    m_numMeshes = d;
    this->SetMeshes( d );
    std::cerr << "     -," << m_numMeshes << " meshes" << std::endl;

    for(size_t i=0; i<m_numMeshes; i++){
        const Mesh *mesh = obj.GetMesh(i);
        //m_meshes[i] = new RenderMesh();

        Skin skin;
        if( mesh->hasMaterial() ){
            Material m( mesh->GetMaterial( ) ); // converting obj material to render material.
            skin.AddMaterial( m);
            if( mesh->GetMaterial().hasTexture() ){
                skin.AddTexture( ALICE_TEXTURE2D, mesh->GetMaterial().GetTextureName().c_str() );
            }
            std::cout << "Putting in material" << std::endl;
        }
        int skinid = rd->GetSkinManager()->AddSkin(skin);
        m_meshes[i]->SetSkinID( skinid );
        rd->GetSkinManager()->PrintSkinInfo(skinid);
        //set indice list to rendermodel meshes.
        const std::vector<int> &index = mesh->GetIndexList();
        std::cout << "obj index: " << mesh->GetNumberIndices() << std::endl;
        std::cout << "list " << index.size() << std::endl;
        int *temp = new int[index.size()];
        for(size_t k=0; k<index.size(); ++k){
            temp[k] = index[k];
        }
        m_meshes[i]->Set( temp, index.size(), skinid );
        std::cout << *m_meshes[i] << std::endl;
        delete temp;

    }
#if DEBUG
    std::cout << *this << std::endl;
#endif
}

RenderModel::~RenderModel(){
    if(m_vertices) delete [] m_vertices;
    if(m_polygons){
        for(size_t i=0; i<m_numPolygons; i++){
            delete m_polygons[i];
        }
        delete m_polygons;
    }
    if(m_meshes){
        for(size_t i=0; i<m_numMeshes; i++){
            delete m_meshes[i];
        }
        delete m_meshes;
    }

}


/** \brief Name the object.

    \param const char* name, Object name
**/
void RenderModel::SetName(const char *name){
    m_objectName = name;
}


void RenderModel::SetMeshes(int num){
   // std::cout << "     -Set " << num << " meshes" << std::endl;
	m_meshes = new RenderMesh *[num];
	for(int i=0; i<num; i++){
	    m_meshes[i] = new RenderMesh();// NULL;
	}
}

void RenderModel::AddMesh(const int *indice, int numIndices, int skinID){
    m_meshes[m_numMeshes] = new RenderMesh();
    m_meshes[m_numMeshes]->Set(indice, numIndices, skinID);
    m_numMeshes++;
}





const float* RenderModel::GetVertexArray() const{
    return m_vertices;
}



const RenderMesh& RenderModel::GetMesh(size_t id) const{
   // std::cerr << "get mesh" << *m_meshes[id] << std::endl;
    return *m_meshes[id];
}

int RenderModel::GetNumberMeshes() const {
	return m_numMeshes;
}

RenderPolygon** RenderModel::GetPolygonList(){
    return m_polygons;
}


/** \brief Calculate a shadow volume for the object.

    \param &light The light source.
    \return ShadowVolume The Render models shadow volume from the light source.

**/
ShadowVolume RenderModel::GetShadowVolume(const Light &light){
    ShadowVolume shadowvolume;
    shadowvolume.CalcuShadowVolume();

    return shadowvolume;
}

/** \brief Set render properties for the model.

**/
void RenderModel::SetProperty(Bitfields &b){
    m_properties |= b;
}

/** \brief Set render properties for the model.

**/
void RenderModel::SetProperty(unsigned int prop){
    m_properties |= prop;
}

std::fstream& operator << (std::fstream &out, const RenderModel &rm){
    out << rm.m_objectName << std::endl;
    out << "Number of Vertices: " << rm.m_numVertices << std::endl;
    VERTEX_VTN *VTN_array = (VERTEX_VTN*)rm.m_vertices;
    for(int i=0; i<rm.m_numVertices; i++){
        out << "(" << VTN_array[i].x << ", " << VTN_array[i].y << ", " << VTN_array[i].z << ")" << std::endl;
    }
    return out;
}
std::ostream& operator << (std::ostream &out, const RenderModel &rm){
    out << "Render Model!" << std::endl;
    out << "Object, " << rm.m_objectName << std::endl;
    out << "Meshes: " << rm.m_numMeshes << std::endl;
    return out;
}


//////////////////// PRIVATE METHODS ////////////

void RenderModel::PrepareProperty(const Bitfields &b){
    if( b.CheckFlag( SHADOW_CASTER ) ){
        CalculateNeigbourMap();
    }
}
void RenderModel::PrepareProperty(unsigned int b){
    PrepareProperty( Bitfields(b));
}

/**
    Calculate which polygon is the neigbour to which edge.
    In the dark all cats are grey, it does not make a different which
    mesh the polygons belongs to.
**/
void RenderModel::CalculateNeigbourMap(){
    for( unsigned int i=0; i<m_numPolygons; ++i){
        for(unsigned int k=0; k<3; ++k){
            Vector3 edgeA = m_polygons[i]->GetEdge(k);
            for(unsigned int j = 0; j<m_numPolygons; ++j){
                if( j != i){
                    for(unsigned int l=0; l<3; ++l){
                        Vector3 edgeB = m_polygons[j]->GetEdge(l);
                        if( edgeA == edgeB){
                            m_polygons[i]->SetNeigbour(k,j);
                        }
                    }
                }
            }
        }
    }

}

ALICE_END
