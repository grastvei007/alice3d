/*
 * =====================================================================================
 *
 *       Filename:  bsp.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  12/13/2010 07:33:25 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <framework/bsp.h>
#include <fstream>
#include <iostream>
#include <stdlib.h>
ALICE_BEGIN

/** \brief Constructor, loads a bsp file.

**/
Bsp::Bsp(const std::string &filename)
{
    m_loaded = Load(filename);
}

Bsp::Bsp(const Bsp &bsp){
        m_loaded = bsp.m_loaded;
		vertices = bsp.vertices;
		faces = bsp.faces;
		mapfaces = bsp.mapfaces;
		textures = bsp.textures;
		planes = bsp.planes;
		planeArray = bsp.planeArray;
		leaffaces = bsp.leaffaces;
		leafs = bsp.leafs;
		nodes = bsp.nodes;
		models = bsp.models;
		leafbrushes = bsp.leafbrushes;
//		brushes = bsp.brushes;
		brushsides = bsp.brushsides;
		meshverts = bsp.meshverts;
		effects = bsp.effects;
		lightmaps = bsp.lightmaps;
		lightvols = bsp.lightvols;
}

/**

**/
Bsp::~Bsp(){

}


/** \brief Loads a bsp file.

    This is called by defaulf from the consturctor. If this is used separatly all
    current data is replaced with the new file,

**/
#ifndef NDEBUG
bool Bsp::Load(const std::string &f){
    std::string filename =getenv("ALICE_DATADIR");
    filename.append(f);
    std::cout << filename << std::endl;

#else
bool Bsp::Load(const std::string &filename){

#endif
    if(m_loaded){
        //TODO: clean everything
    }
    std::ifstream file;
    try{
		file.open(filename.c_str(), std::ios::in | std::ios::binary );
		if(!file){
		    std::cout << "Error opening file: " << filename << std::endl;
			throw;
		}
		file.read( (char*)&m_header, sizeof(Q3MAPHEADER) );
		if(!Validate(m_header) ){
			std::cerr << "Error loading file" << std::endl;
			throw;
			//return;
		}else{
			std::cout << m_header.magic << std::endl
				<< "version: " << m_header.version << std::endl;
		}

		// read the 17 lumps from the file.
        readEntities(file);
        readVertex(file);
        readLeafs(file);
        readTextures(file);
        readPlanes(file);
        readNodes(file);
		readLeafBrush(file);
		readModels(file);
		readVisdata(file);
		readLightmap(file);
		readLightvol(file);
		readMeshverts(file);
		readEffects(file);
		readBrushSide(file);
		readBrushes(file);
		readLeafFaces(file);
		readFace(file);

		file.close();
    }catch(...){
        file.close();
        return false;
    }

    return true;
}




const Vector3& Bsp::GetPointOfCollision() const{
    return m_endpos;
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Helper functions.
void Bsp::readEntities(std::ifstream &file){
    m_entities.size = m_header.lump->Entities.length;
	m_entities.buffer = new char[m_entities.size];
	file.seekg(m_header.lump->Entities.offset, std::ios::beg);
	file.read((char*)m_entities.buffer, m_entities.size);
	std::cout << m_entities.buffer << std::endl;
}

void Bsp::readVertex(std::ifstream &file){
    int numVertex = m_header.lump->Vertex.length / sizeof(Q3MAPvertex);
	file.seekg(m_header.lump->Vertex.offset, std::ios::beg);
	// read all vertices.
	for(int i=0; i<numVertex; ++i){
		//std::cout << numVertex << " " << i << std::endl;
		Q3MAPvertex v;
		file.read((char*)&v, sizeof(Q3MAPvertex) );
		this->vertices.push_back(v);
	}
}

void Bsp::readLeafs(std::ifstream &file){
	int numLeafs = m_header.lump->Leafs.length / sizeof(Q3MAPleaf);
	file.seekg( m_header.lump->Leafs.offset, std::ios::beg);
	for(int i=0; i<numLeafs; ++i){
		Q3MAPleaf l;
		file.read( (char*)&l, sizeof(Q3MAPleaf) );
		BspLeaf leaf;
        leaf.m_area = l.area;
        leaf.m_cluster = l.cluster;
        leaf.m_leafbrush = l.leafbrush;
        leaf.m_leafface = l.leafface;
        leaf.m_numBrushes = l.numBrushes;
        leaf.m_numFaces = l.numFaces;
        leaf.m_aabb.Set(Vector3(l.mins[0], l.mins[1], l.mins[2]), Vector3(l.maxs[0], l.maxs[1], l.maxs[2]));
        m_leafs.push_back( leaf );
		this->leafs.push_back(l);
	}
}

void Bsp::readTextures(std::ifstream &file){
	int numTextures = m_header.lump->Textures.length / sizeof(Q3MAPtexture) ;
	file.seekg(m_header.lump->Textures.offset, std::ios::beg );

	for(int i=0; i<numTextures; ++i){
		Q3MAPtexture t;
		file.read( (char*)&t, sizeof(Q3MAPtexture));
		t.contents = -1;
		textures.push_back( t );
//		std::cout << t.name << std::endl;
	}
}


void Bsp::readPlanes(std::ifstream &file){
	int numPlanes = m_header.lump->Planes.length / sizeof( Q3MAPplane);
	file.seekg( m_header.lump->Planes.offset, std::ios::beg );

	for(int i=0; i<numPlanes; ++i){
		Q3MAPplane p;
		file.read( (char*)&p, sizeof(Q3MAPplane) );
		planes.push_back( p );
		Vector3 vcN(p.normal[0], p.normal[1], p.normal[2] );
		Vector3 vcPoint = vcN;
		vcPoint *= p.distance;
		Plane plane(vcN, p.distance);
		planeArray.push_back(plane);
	}
}

void Bsp::readNodes(std::ifstream &file){
	int numNodes = m_header.lump->Nodes.length / sizeof( Q3MAPnode );
	file.seekg( m_header.lump->Nodes.offset, std::ios::beg );

	for(int i=0; i<numNodes; i++){
		Q3MAPnode n;
		file.read( (char*)&n, sizeof(Q3MAPnode) );
		Plane p = planeArray[n.plane];
		Vector3 min( n.mins[0], n.mins[1], n.mins[2]);
		Vector3 max( n.maxs[0], n.maxs[1], n.maxs[2]);
		Aabb a(min, max);
		BspNode bspnode(p, n.children[0], n.children[1], a);
		m_nodes.push_back( bspnode );
		//TODO: remove struct array
		nodes.push_back( n );
	}
}

void Bsp::readLeafFaces(std::ifstream &file){
	int num = m_header.lump->Leaffaces.length / sizeof( Q3MAPleafface);
	file.seekg( m_header.lump->Leaffaces.offset, std::ios::beg );

	for(int i=0; i<num; i++){
		Q3MAPleafface lf;
		file.read( (char*)&lf, sizeof(Q3MAPleafface) );
		leaffaces.push_back( lf );
	}
}

void Bsp::readLeafBrush(std::ifstream &file){
	int num = m_header.lump->Leafbrushes.length / sizeof( Q3MAPleafbrush );
	file.seekg( m_header.lump->Leafbrushes.offset, std::ios::beg );

	for(int i=0; i<num; i++){
		Q3MAPleafbrush lb;
		file.read( (char*)&lb, sizeof( Q3MAPleafbrush ) );
		leafbrushes.push_back( lb );
	}
}

void Bsp::readModels(std::ifstream &file){
	int num = m_header.lump->Models.length / sizeof( Q3MAPmodel );
	file.seekg( m_header.lump->Models.offset, std::ios::beg );

	for(int i=0; i<num; i++){
		Q3MAPmodel m;
		file.read( (char*)&m, sizeof( Q3MAPmodel ) );
		models.push_back( m );
	}
}


void Bsp::readBrushes(std::ifstream &file){
	int num = m_header.lump->Brushes.length / sizeof( Q3MAPbrush );
	file.seekg( m_header.lump->Brushes.offset, std::ios::beg );

	for(int i=0; i<num; i++){
		Q3MAPbrush b;
		file.read( (char*)&b, sizeof( Q3MAPbrush) );
		BspBrush brush( b.brushside, b.nBrushsides, b.textureindex);
		m_brushes.push_back(brush);
		//brushes.push_back( b);
	}
}

void Bsp::readBrushSide(std::ifstream &file){
	int num = m_header.lump->Brushsides.length / sizeof( Q3MAPbrushside );
	file.seekg( m_header.lump->Brushsides.offset, std::ios::beg );

	for(int i=0; i<num; i++){
		Q3MAPbrushside bs;
		file.read( (char*)&bs, sizeof( Q3MAPbrushside ));
		brushsides.push_back( bs);
	}
}

void Bsp::readMeshverts(std::ifstream &file){
	int num = m_header.lump->Meshverts.length / sizeof( Q3MAPmeshvert );
	file.seekg( m_header.lump->Meshverts.offset, std::ios::beg );

	for(int i=0; i<num; i++){
		Q3MAPmeshvert mv;
		file.read( (char*)&mv, sizeof( Q3MAPmeshvert ) );
		meshverts.push_back( mv);
	}
}

void Bsp::readEffects(std::ifstream &file){
	int num = m_header.lump->Effects.length / sizeof( Q3MAPeffect );
	file.seekg( m_header.lump->Effects.offset, std::ios::beg );

	for(int i=0; i<num; i++){
		Q3MAPeffect e;
		file.read( (char*)&e, sizeof( Q3MAPeffect) );
		effects.push_back( e);
	}
}

void Bsp::readLightmap(std::ifstream &file){
	int num = m_header.lump->Lightmaps.length / sizeof(Q3MAPlightmap);
	file.seekg( m_header.lump->Lightmaps.offset, std::ios::beg);

	for(int i=0; i<num; i++){
		Q3MAPlightmap lm;
		file.read( (char*)&lm, sizeof(Q3MAPlightmap));
		lightmaps.push_back( lm );
	}
}

void Bsp::readLightvol(std::ifstream &file){
	int num = m_header.lump->Lightvols.length / sizeof( Q3MAPlightvol );
	file.seekg( m_header.lump->Lightvols.offset, std::ios::beg );

	for(int i=0; i<num; i++){
		Q3MAPlightvol lv;
		file.read( (char*)&lv, sizeof( Q3MAPlightvol ) );
		lightvols.push_back( lv);
	}
}

void Bsp::readVisdata(std::ifstream &file){
	file.seekg( m_header.lump->Visdata.offset, std::ios::beg );
	file.read( (char*)&visdata.numVectors, sizeof(int) );
	file.read( (char*)&visdata.sizeVector, sizeof(int) );
	int size= m_header.lump->Visdata.length-2*sizeof(int);
	visdata.visible = new unsigned char[size];

	file.read( (char*)visdata.visible , size );
}

void Bsp::readFace(std::ifstream &file){
int numFaces = m_header.lump->Faces.length / sizeof(Q3MAPface);
	file.seekg(m_header.lump->Faces.offset, std::ios::beg);
	// read all faces.
	for(int i=0; i<numFaces; ++i){
		Q3MAPface f;
		file.read((char*)&f, sizeof(Q3MAPface));
		Face face;
		face.textureID = -1;
		face.textureIndex = f.textureindex;
		face.effect = f.effect;
		switch(f.type){
			case 1 : 	face.facetype = FACE_POLYGON;
					break;
			case 2 :	face.facetype = FACE_PATCH;
					break;
			case 3 :	face.facetype = FACE_MESH;
					break;
			case 4 :	face.facetype = FACE_BILLBOARD;
					break;
			default:
					break;
		}
		face.firstVertex = f.vertex;
		face.numVertex = f.numVertex;
		face.firstMesh = f.meshverts;
		face.numMesh = f.numMeshverts;
		face.lightmap = f.lightmap;
		//face.lightmapStart = f.lightmapStart;
		//face.lightmapSize = f.lightmapSize;
		//face.lightmapOrigin = f.lightmapOrigin;
		//face.lightmapVectors = f.lightmapVectors;
		face.vcNormal.Set(f.normal[0], f.normal[1], f.normal[2]);
		//face.size = f.size;
		//if(f.numVertex != 3)
			//std::cout << "fuck " << f.numVertex <<  std::endl;
		mapfaces.push_back( face );
	}
}

bool Bsp::Validate(Q3MAPHEADER &header){
    return true;
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                  Collision Detection
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/** \brief Perform a collision detection with a ray.

    @param ray
    @param L the length of the ray.

**/
bool Bsp::Collide(const Ray &ray, float L){
    m_startOut = true;
    m_AllSolid = false;
    m_fraction = 1.0;
    Vector3 start = ray.GetOrigon();
    Vector3 end = start + ( ray.GetDirection() * L);
    CheckNode( 0, start, end, 0.0, 1.0);
    if( m_fraction == 1.0){ // No collision
        m_endpos = end;
        return false;
    }else{ // collision, calculate point.
        m_endpos[0] = start[0] + m_fraction * ( end[0] - start[0] );
        m_endpos[1] = start[1] + m_fraction * ( end[1] - start[1] );
        m_endpos[2] = start[2] + m_fraction * ( end[2] - start[2] );

        //slide
  //      Vector3 m = end - m_endpos;
//        float d = (move * m_collisionNormal ) - EPSILON_E4;
    }
    return true;
}

Vector3 Bsp::TraceCollide(const Ray &ray, float L){
    Vector3 start = ray.GetOrigon();
    Vector3 end = start + ( ray.GetDirection() * L);
    return Trace(start, end);
}


/** \brief Perform collision detection for a line segment.

    @param &start the starting point
    @param &end the point it is been tried to reach.

**/
Vector3 Bsp::Trace(const Vector3& start, const Vector3 &end){
    m_startOut = true;
    m_AllSolid = false;
    m_fraction = 1.0;
    CheckNode( 0, start, end, 0.0, 1.0);
    if( m_fraction == 1.0){ // No collision
        return end;

    }else{ // collision, calculate point.
        m_endpos[0] = start[0] + m_fraction * ( end[0] - start[0] );
        m_endpos[1] = start[1] + m_fraction * ( end[1] - start[1] );
        m_endpos[2] = start[2] + m_fraction * ( end[2] - start[2] );

        //slide
        Vector3 m = end - m_endpos;
        float d = (m * m_collisionNormal ) - EPSILON_E4;
        return Trace(m_endpos, end - m_collisionNormal * d );
    }


}


void Bsp::CheckNode(int nodeID, Vector3 start, Vector3 end, float fraction_start, float fraction_end){
    if( nodeID < 0){ // this is a leaf, perform collision to the brushes.
        BspLeaf &leaf = m_leafs[-(nodeID+1)];
        for(int i=0; i<leaf.m_numBrushes; i++){
            int id = leafbrushes[ leaf.m_leafbrush+i ].brushindex;
            BspBrush &brush = m_brushes[ id ];//leaf.m_leafbrush+i];
           // check the brush if needed
           // means there are brushsides, and the brush is solid.
            if( (brush.GetNumberBrushes() > 0) && ( textures[ brush.GetTextureIndex() ].contents & 1)){
                CheckBrush( brush, start, end );
            }
        }
        return;
    }

    // Traversing the nodes to find leaf.
    BspNode &node = m_nodes[nodeID];
    Plane plane = node.GetPlane();
    float startDist = plane.DistanceTo(start);
    float endDist = plane.DistanceTo(end);

    // start position and end position are in front of the plane.
    if( (startDist >= 0) && (endDist >= 0)){
        CheckNode( node.ChildID(0), start, end, fraction_start, fraction_end);
    // start position and end position are behind the plane.
    }else if( (startDist < 0) && (endDist < 0)){
        CheckNode( node.ChildID(1), start, end, fraction_start, fraction_end);

    // the line between start position and end position crosses the plane.
    }else{
        int side;
        float frac1, frac2, fracMiddle;
        Vector3 middlepoint;

        if(startDist < endDist){
            side = 1; // back
            float invDist = 1.0/(startDist - endDist);
            frac1 = (startDist + EPSILON_E4) * invDist;
            frac2 = (startDist + EPSILON_E4) * invDist;
        }else if( endDist < startDist){
            side = 0;
            float invDist = 1.0/(startDist - endDist);
            frac1 = (startDist + EPSILON_E4) * invDist;
            frac2 = (startDist - EPSILON_E4) * invDist;
        }else{
            side = 0;
            frac1 = 1.0;
            frac2 = 0.0;
        }

       /* if( frac1 < 0.0 ) frac1 = 0.0;
        if( frac1 > 1.0 ) frac1 = 1.0;
        if( frac2 < 0.0 ) frac2 = 0.0;
        if( frac2 > 1.0 ) frac2 = 1.0;*/

        fracMiddle = fraction_start + ( fraction_end - fraction_start ) * frac1;
        float x = start[0] + frac1 *  (end[0] - start[0] );
        float y = start[1] + frac1 *  (end[1] - start[1] );
        float z = start[2] + frac1 *  (end[2] - start[2] );
        middlepoint.Set(x,y,z);
//        std::cout << "middlepoint: " << middlepoint << std::endl;

        CheckNode( node.ChildID(side), start, middlepoint, fraction_start, fracMiddle);

        // second side
        fracMiddle = fraction_start + ( fraction_end - fraction_start ) * frac2;
        x = start[0] + frac2 *  (end[0] - start[0] );
        y = start[1] + frac2 *  (end[1] - start[1] );
        z = start[2] + frac2 *  (end[2] - start[2] );
        middlepoint.Set(x,y,z);
       // std::cout << "middlepoint2: " << middlepoint << std::endl;
       // if( side == 1) side = 0; else side = 1;
        CheckNode( node.ChildID(!side), middlepoint, end, fracMiddle, fraction_end);

    }

}



void Bsp::CheckBrush(const BspBrush &brush, const Vector3 &start, const Vector3 &end){
    float startfrac = -1.0;
    float endfrac = 1.0;
    bool startout = false;
    bool endout = false;
    // have to check all the brushes.
    for(int i=0; i<brush.GetNumberBrushes(); ++i){
      //  int bushid = leafbrushes[ brush.GetFirstBrushSide() +1].brushindex;
        Plane &plane = planeArray[ brushsides[brush.GetFirstBrushSide() + i].planeindex];
        float startdist = plane.DistanceTo(start);
        float enddist = plane.DistanceTo(end);

        if( startdist > 0.0)
            startout = true;
        if( enddist > 0.0)
            endout = true;

        if( (startdist > 0.0) && (enddist > 0.0))
            return; // Completly in front of plane, outside this brush.

        if( (startdist <= 0.0) && (enddist <= 0.0))
            continue;// behind plane, clipped by another plane.

        // tests
        // line entering the brush.
        if( startdist > enddist){
            float f = (startdist-EPSILON_E4)/(startdist-enddist);
            if( f > startfrac){
                startfrac = f;
                m_collisionNormal = plane.GetNormal();
            }
        }else{// line exit the brush.
            float f = (startdist+EPSILON_E4)/(startdist-enddist);
            if( f < endfrac)
                endfrac = f;
        }
        if( startout == false){
            m_startOut = false;
            if( endout == false){
                m_AllSolid = true;
            }
            return;
        }

        if( startfrac < endfrac ){
            if( startfrac > -1 && startfrac < m_fraction){
                if( startfrac < 0.0){
                    startfrac = 0.0;
                }
            m_fraction = startfrac;
            }
        }

    }
}



////////////////////////////////////////////////////////////////////////////////
//  Declaration of face.
///////////////////////////////////////////////////////////////////////////////


Face::Face(){

}

Face::~Face(){

}

Face::Face(const Face &face){
    textureID = face.textureID; ///< texture index loaded id. (OpenGL id)
    textureIndex = face.textureIndex; ///< texture index in texture list.
    //effect; ///< Id in effect list.
    facetype = face.facetype; ///< Face type used for rendering.
    firstVertex = face.firstVertex; ///< index to first vertex in vertex list.
    numVertex = face.numVertex; ///< Number Of Vertexes
    firstMesh = face.firstMesh; ///< Index to first mesh.
    numMesh = face.numMesh;	///< Number of Meshes.
    /*lightmap;
    lightmapStart[2];
    lightmapSize[2];
    lightmapOrigin[3];
    lightmapVectors[2][3];
    vcNormal; ///< Face Normal.
    size[2];*/
}


ALICE_END
