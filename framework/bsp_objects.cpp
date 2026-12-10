/*
 * =====================================================================================
 *
 *       Filename:  bsp_objects.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/26/2011 10:49:21 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <framework/bsp_objects.h>

ALICE_BEGIN

BspNode::BspNode() : m_plane(), m_aabb()
{
    m_children[0] = m_children[1] = 0;
}
BspNode::BspNode(const Plane& p, int c1, int c2, const Aabb& aabb) :
    m_plane(p),
    m_aabb(aabb)
{
    m_children[0] = c1;
    m_children[1] = c2;
}
BspNode::BspNode(const BspNode &node) :
    m_plane(node.m_plane),
    m_aabb(node.m_aabb)
{
    m_children[0] = node.m_children[0];
    m_children[1] = node.m_children[1];
}
BspNode::~BspNode(){
}

const Plane& BspNode::GetPlane() const{
    return m_plane;
}
int BspNode::ChildID(int c) const{
#if DEBUG
    /*if( (c < 0) || (c > 1)){
        std::cerr << "BSP-ERROR: invalid child ID! " << "ID(" << c << ")" << std::endl;
    }*/
   // std::cout << "ChildID(" << m_children[c] << ")" << std::endl;
#endif
    return m_children[c];
}

const Aabb& BspNode::GetAabb() const{
    return m_aabb;
}

BspNode& BspNode::operator=(const BspNode &node){
    if(this != &node){
        m_plane = node.m_plane;
        m_aabb = node.m_aabb;
        m_children[0] = node.m_children[0];
        m_children[1] = node.m_children[1];
    }
    return *this;
}

///////////////////////////////// BspBrush

BspBrush::BspBrush(){

}

BspBrush::BspBrush(int brushSide, int nBrushes, int texture) :
    m_brushSide(brushSide),
    m_nBrushes(nBrushes),
    m_texture(texture)
{

}

BspBrush::BspBrush(const BspBrush &brush) :
    m_brushSide(brush.m_brushSide),
    m_nBrushes(brush.m_nBrushes),
    m_texture(brush.m_texture)
{

}

BspBrush::~BspBrush(){

}

int BspBrush::GetFirstBrushSide() const{
    return m_brushSide;
}

int BspBrush::GetNumberBrushes() const{
    return m_nBrushes;
}

int BspBrush::GetTextureIndex() const{
    return m_texture;
}

BspBrush& BspBrush::operator=(const BspBrush &brush){
    if( this != &brush){
        m_brushSide = brush.m_brushSide;
        m_nBrushes = brush.m_nBrushes;
        m_texture = brush.m_texture;
    }
    return *this;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
//                  Bsp Leaf
//////////////////////////////////////////////////////////////////////////////////////////////

BspLeaf::BspLeaf() : m_aabb(){

}

BspLeaf::BspLeaf(const BspLeaf &leaf):
    m_cluster(leaf.m_cluster),
    m_area(leaf.m_area),
    m_leafface(leaf.m_leafface),
    m_numFaces(leaf.m_numFaces),
    m_leafbrush(leaf.m_leafbrush),
    m_numBrushes(leaf.m_numBrushes),
    m_aabb(leaf.m_aabb)
{

}

BspLeaf& BspLeaf::operator=(const BspLeaf &leaf){
    if(this != &leaf){
        m_cluster = leaf.m_cluster;
        m_area = leaf.m_area;
        m_leafface = leaf.m_leafface;
        m_numFaces = leaf.m_numFaces;
        m_leafbrush = leaf.m_leafbrush;
        m_numBrushes = leaf.m_numBrushes;
        m_aabb = leaf.m_aabb;
    }
    return *this;
}
ALICE_END
