/*
 * Obj.cpp
 *
 *  Created on: Oct 20, 2009
 *      Author: steini
 */

#include <framework/obj.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <stdlib.h>


ALICE_BEGIN

/** \brief Construct an obj object from a .obj file.


    If the filename is (NULL) it will be an empty container that can hold referances to
    an obj object.
**/
Obj::Obj(const char *filename) :
    m_filename(filename),
    m_name("Unnamed"),
    m_numVertices(0)

{
    if(filename){
#if DEBUG
    #include <string>
    m_filename = getenv("ALICE_DATADIR");
    m_filename.append( filename );


#endif

        std::cerr << "Loading.. " << m_filename << std::endl;
        Load();
        if(!m_mtdlib.empty())
            LoadMtl();
    }
     for(unsigned int i=0; i<m_meshes.size(); i++){
            m_meshes.at(i)->GetMaterialID();
            std::cout << "mesh : "<< i << " : " << m_meshes.at(i)->GetMaterialID() << std::endl;
    }
}

Obj::~Obj(){

}

bool Obj::Load(){
#if DEBUG
    std::cerr << "Load obj: " << m_filename <<  std::endl;
    bool once = false;
#endif
    std::vector<Vec3> vertex;
    std::vector<Vec2> texcoord;
    std::vector<Vec3> normals;
    Mesh *mesh = NULL;
    size_t index = 0;
    try{
		std::ifstream file(m_filename.c_str());
		if(!file){
			throw("file not found");
		}
		std::string str;
		while(getline(file, str)){
			std::stringstream os(str);
	    	std::string temp;
	    	os >> temp;
	    	if(temp == "v"){
                //std::cout << "v" << std::endl;
	    		os >> temp;
                Vec3 v;
                v.x = atof( temp.c_str() );
                os >> temp;
                v.y = atof( temp.c_str() );
                os >> temp;
                v.z = atof( temp.c_str() );
                vertex.push_back( v );

	    	}else if(temp == "vt"){
                os >> temp;
                Vec2 vt;
                vt.x = atof( temp.c_str() );
                os >> temp;
                vt.y = atof( temp.c_str() );
                texcoord.push_back( vt );
	    	}else if( temp == "n"){
	    	    os >> temp;
	    	    Vec3 n;
	    	    n.x = atof( temp.c_str() );
	    	    os >> temp;
	    	    n.y = atof( temp.c_str() );
	    	    os >> temp;
	    	    n.z = atof( temp.c_str() );
	    	    normals.push_back( n );
	    	}else if( temp == "g"){
                os >> temp;
                if(!mesh){
                    mesh = new Mesh(m_material, temp);
                }else{
                    m_meshes.push_back(mesh);
                    mesh = new Mesh(m_material, temp);
                }
	    	}else if( temp == "usemtl" ){
                os >> temp;
                if(!mesh)
                    mesh = new Mesh(m_material, "Unnamed");
                else{
                    m_meshes.push_back( mesh );
                    mesh = new Mesh( m_material, "Unnamed");
                }
                mesh->SetMaterialName( temp );
	    	}else if( temp == "f"){
	    	    //std::cerr << "f" << std::endl;
	    	    Polygon polygon;
                if(vertex.empty() )
                    throw "Object has no Vertices";

                // has normals
                if( texcoord.empty() && !normals.empty()){
#if DEBUG
    if(!once){
        std::cerr << "Polygon has vertices and normals" << std::endl;
        once = true;
    }
#endif
                    std::string A, B, C, temp;
                    size_t pos;
                    Vector3 v[3];
                    Vector3 n[3];
                    os >> A; os >> B; os >> C;
                    // fist point
                    pos = A.find("/", 0);
                    temp = A.substr(0, pos);
                    int v0 = atoi( temp.c_str() );
                    v[0].Set( vertex[v0-1].x, vertex[v0-1].y, vertex[v0-1].z );
                    A.erase(0, pos + 1);
                    int n0 = atoi(A.c_str() );
                    n[0].Set( normals[n0-1].x, normals[n0-1].y, normals[n0-1].z );

                    // 2. point
                    pos = B.find("/", 0);
                    temp = B.substr(0, pos);
                    int v1 = atoi( temp.c_str() );
                    v[1].Set( vertex[v1-1].x, vertex[v1-1].y, vertex[v1-1].z );
                    B.erase(0, pos + 1);
                    int n1 = atoi(B.c_str() );
                    n[1].Set( normals[n1-1].x, normals[n1-1].y, normals[n1-1].z );

                    // 3. point
                    pos = C.find("/", 0);
                    temp = C.substr(0, pos);
                    int v2 = atoi( temp.c_str() );
                    v[2].Set( vertex[v2-1].x, vertex[v2-1].y, vertex[v2-1].z );
                    C.erase(0, pos + 1);
                    int n2 = atoi(C.c_str() );
                    n[2].Set( normals[n2-1].x, normals[n2-1].y, normals[n2-1].z );

                    polygon.Set(v, NULL, n, 3, 3);
                    m_polygons.push_back(polygon);
                    m_numVertices += 3;

                // has texture
                }else if( !texcoord.empty() && normals.empty() ){
#if DEBUG
    if(!once){
        std::cerr << "Polygon has vertices and texture" << std::endl;
        once = true;
    }
#endif
                    std::string A, B, C, temp;
                    size_t pos;
                    Vector3 v[3];
                    Vec2 t[3];
                    os >> A; os >> B; os >> C;
                    // fist point
                    pos = A.find("/", 0);
                    temp = A.substr(0, pos);
                    int v0 = atoi( temp.c_str() );
                    v[0].Set( vertex[v0-1].x, vertex[v0-1].y, vertex[v0-1].z );
                    A.erase(0, pos + 1);
                    int t0 = atoi(A.c_str() );
                    t[0].x = texcoord[t0-1].x;
                    t[0].y = texcoord[t0-1].y;

                    // 2. point
                    pos = B.find("/", 0);
                    temp = B.substr(0, pos);
                    int v1 = atoi( temp.c_str() );
                    v[1].Set( vertex[v1-1].x, vertex[v1-1].y, vertex[v1-1].z );
                    B.erase(0, pos + 1);
                    int t1 = atoi(B.c_str() );
                    t[1].x = texcoord[t1-1].x;
                    t[1].y = texcoord[t1-1].y;

                    // 3. point
                    pos = C.find("/", 0);
                    temp = C.substr(0, pos);
                    int v2 = atoi( temp.c_str() );
                    v[2].Set( vertex[v2-1].x, vertex[v2-1].y, vertex[v2-1].z );
                    C.erase(0, pos + 1);
                    int t2 = atoi(C.c_str() );
                    t[2].x = texcoord[t2-1].x;
                    t[2].y = texcoord[t2-1].y;

                    polygon.Set(v, t, 3);
                    m_polygons.push_back(polygon);
                    m_numVertices += 3;

                // has texture and normals
                }else if( !texcoord.empty() && !normals.empty() ){
#if DEBUG
    if(!once){
        std::cerr << "Polygon has vertices, texture and normals" << std::endl;
        once = true;
    }
#endif
                    std::string A, B, C, temp;
                    Vector3 v[3], n[3];
                    Vec2 t[3];
                    size_t pos;
                    os >> A; os >> B; os >> C;
                    // 1. point
                    pos = A.find("/", 0);
                    temp = A.substr(0, pos);
                    int v0 = atoi( temp.c_str() );
                    v[0].Set( vertex[v0-1].x, vertex[v0-1].y, vertex[v0-1].z );
                    A.erase(0, pos + 1);
                    pos = A.find("/", 0);
                    temp = A.substr(0, pos);
                    int t0 = atoi( temp.c_str() );
                    t[0].x = texcoord[t0-1].x;
                    t[0].y = texcoord[t0-1].y;
                    A.erase(0, pos + 1);
                    int n0 = atoi( A.c_str() );
                    n[0].Set( normals[n0-1].x, normals[n0-1].y, normals[n0-1].z );


                    // 2.point
                    pos = B.find("/", 0);
                    temp = B.substr(0, pos);
                    int v1 = atoi( temp.c_str() );
                    v[1].Set( vertex[v1-1].x, vertex[v1-1].y, vertex[v1-1].z );
                    B.erase(0, pos + 1);
                    pos = B.find("/", 0);
                    temp = B.substr(0, pos);
                    int t1 = atoi(temp.c_str() );
                    t[1].x = texcoord[t1-1].x;
                    t[1].y = texcoord[t1-1].y;
                    B.erase(0, pos + 1);
                    int n1 = atoi( B.c_str() );
                    n[1].Set( normals[n1-1].x, normals[n1-1].y, normals[n1-1].z );

                    // 3.point
                    pos = C.find("/", 0);
                    temp = C.substr(0, pos);
                    int v2 = atoi( temp.c_str() );
                    v[2].Set( vertex[v2-1].x, vertex[v2-1].y, vertex[v2-1].z );
                    C.erase(0, pos + 1);
                    pos = C.find("/", 0);
                    temp = C.substr(0, pos);
                    int t2 = atoi( temp.c_str() );
                    t[2].x = texcoord[t2-1].x;
                    t[2].y = texcoord[t2-1].y;
                    C.erase(0, pos + 1);
                    int n2 = atoi( C.c_str() );
                    n[2].Set(normals[n2-1].x, normals[n2-1].y, normals[n2-1].z );

                    polygon.Set(v, t, n, 3, 3);
                    m_polygons.push_back(polygon);
                    m_numVertices += 3;

                }else{
#if DEBUG
    if(!once){
        std::cerr << "Polygon has only vertices" << std::endl;
        once = true;
    }
#endif
                  //  std::cerr << "face" << std::endl;
                    // a triangle without texture and normals.
                    int a,b,c;
                    os >> temp; a = atoi( temp.c_str() );
                    os >> temp; b = atoi( temp.c_str() );
                    os >> temp; c = atoi( temp.c_str() );
                  //  std::cout << "dddd: " << a << " " << b << " " << c << std::endl;
                    Vector3 v[3];

                    v[0].Set( vertex[a-1].x, vertex[a-1].y, vertex[a-1].z );
                    v[1].Set( vertex[b-1].x, vertex[b-1].y, vertex[b-1].z );
                    v[2].Set( vertex[c-1].x, vertex[c-1].y, vertex[c-1].z );
                    polygon.Set(v,3);
                    m_polygons.push_back(polygon);
                    m_numVertices += 3;
                    //std::cout << polygon << std::endl;
                }
                mesh->AddIndex(index);
                index++;
	    	}else if( temp == "o" ){
                os >> m_name;
	    	}else if(temp == "mtllib"){
	    	    os >> temp;
	    	    std::cout << "mtllib " << temp << std::endl;

	    	    size_t pos;
                std::string test;
                std::vector<char> a;
                char *reverse = new char[m_filename.size()];
                for(int i=m_filename.size(); i>=0; i--){
                    char c = m_filename[i];
                    //std::cout << "C " << c << std::endl;
                    reverse[m_filename.size()-i-1] = c;
                    a.push_back( c );
                }
                std::cout << "vector test" << std::endl;
                for(size_t i=0; i<a.size(); i++){
                    std::cout << a[i];
                }
                std::cout << std::endl;
                //test = reverse;
                for(size_t i=0; i<a.size(); i++){
                    char t = a.at(i);
                test.append( &t);
                }
                std::cout << "ss: " << test << std::endl;
                for(size_t i=0; i<m_filename.size(); ++i){
                    reverse[i] = '\0';
                }
               // std::cout << test << std::endl << test.c_str() << std::endl;
                pos = test.find("/",0);
                if(pos != std::string::npos){
                    test.erase(0, pos );
                    //reverse = new char[test.size()-pos+1];
                    for(int m= test.size(); m>=0; m--){
                       // m_mtdlib += test[m];
                      // std::cout << "TEST " << test[m] << std::endl;
                      char c = test[m];
                      std::cout  << c;
                      reverse[test.size()-m-1] = c;
                      m_mtdlib.append( &c );

                    }
                    std::cout  << std::endl;
                    m_mtdlib = reverse;
                    delete [] reverse;

                }

                m_mtdlib.append( temp.c_str() );
                std::cout << "MM" << m_mtdlib << std::endl;
            }else{
	    	}
		}

		file.close();
		}catch(const char *msg){
            std::cerr << msg << std::endl;

		}
		if(mesh) m_meshes.push_back(mesh);
		//m_numVertices = vertex.size();
		//std::cout << "P: " << m_polygons.size() << std::endl;
		std::cout << m_meshes.size() << " meshes" << std::endl;
    return true;
}

bool Obj::LoadMtl(){
    ObjMaterial material;
    //std::cout << "S " << m_mtdlib.c_str() << std::endl;
    bool first = true;
    try{
		std::ifstream file(m_mtdlib.c_str());
		if(!file){
		    std::string error = "file not found: ";
		    error += m_mtdlib;
			throw(error.c_str() );
		}
		std::string str;
		while(getline(file, str)){
		    //std::cout << str << std::endl;
			std::stringstream os(str);
	    	std::string temp;
	    	os >> temp;
	    	if(temp == "newmtl"){
                if(!first){
                    m_material.push_back( material );
                    os >> temp;
                    material.SetName(temp );
                }else{
                    first = false;
                    os >> temp;
                    material.SetName(temp);
                }
	    	}else if( temp == "Ns"){// 96.078431
	    	    os >> temp;
	    	    material.m_Ns = atof( temp.c_str() );

	    	}else if(temp == "Ka"){// 0.000000 0.000000 0.000000
	    	    os >> temp;
	    	    material.m_Ka.x = atof( temp.c_str() );
	    	    os >> temp;
	    	    material.m_Ka.y = atof( temp.c_str() );
	    	    os >> temp;
	    	    material.m_Ka.z = atof( temp.c_str() );
	    	}else if(temp == "Kd"){// 0.640000 0.640000 0.640000
                os >> temp;
	    	    material.m_Kd.x = atof( temp.c_str() );
	    	    os >> temp;
	    	    material.m_Kd.y = atof( temp.c_str() );
	    	    os >> temp;
	    	    material.m_Kd.z = atof( temp.c_str() );
	    	}else if(temp == "Ks"){// 0.500000 0.500000 0.500000
                os >> temp;
	    	    material.m_Ks.x = atof( temp.c_str() );
	    	    os >> temp;
	    	    material.m_Ks.y = atof( temp.c_str() );
	    	    os >> temp;
	    	    material.m_Ks.z = atof( temp.c_str() );
	    	}else if(temp == "Ni"){// 1.000000
                os >> temp;
                material.m_Ni = atof( temp.c_str() );
	    	}else if(temp == "d"){// 1.000000
                os >> temp;
                material.m_d = atof( temp.c_str() );
	    	}else if(temp == "illum"){// 2
                os >> temp;
                material.m_illum = atoi( temp.c_str() );
	    	}else if(temp == "map_Kd"){// wall.jpg
                os >> temp;
                material.m_texturename = temp;
	    	}else{
	    	}
		}
    file.close();
    }catch(const char *msg){
        std::cerr << msg << std::endl;
    }
   // std::cout << material << std::endl;
    if(!first){
        m_material.push_back( material );
    }

    return true;
}

/** \brief Return the number of vertices.

**/
int Obj::GetNumberVertices() const{
    return m_numVertices;
}


/** \brief Return the number of polygons.
**/
int Obj::NumberPolygons() const{
    return m_polygons.size();
}

/** \brief Return a list that contains all polygons used to draw this object.


**/
const std::vector<Polygon>& Obj::GetPolygons() const{
    return m_polygons;
}


/** \brief Get the objects name.
**/
const std::string& Obj::GetName() const{
    return m_name;
}

/** \brief Retrun a pointer to a mesh number id.

    If there is no mesh with the given id, (NULL) is returned.
**/
const Mesh* Obj::GetMesh(size_t id) const{
    if( (id < 0) || (id > m_meshes.size() ) ){
        return (NULL);
    }

    return m_meshes[id];
}


size_t Obj::GetNumberMeshes() const{
    //std::cout << "obj " << m_meshes.size() << std::endl;
    size_t s = m_meshes.size();
    return s;
}

void Obj::SwizzleYZ(){
    for(unsigned int i=0; i<m_polygons.size(); ++i){
        m_polygons[i].SwizzleYZ();
    }
}

void Obj::Scale(float s){
    for(size_t i=0; i<m_polygons.size(); ++i){
        m_polygons[i].Scale(s);
    }
}


ALICE_END
