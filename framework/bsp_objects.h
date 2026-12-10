/*
 * =====================================================================================
 *
 *       Filename:  bsp_objects.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/26/2011 10:48:54 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef BSP_OBJECTS_H
#define BSP_OBJECTS_H

#include <framework/types.h>
#include <math/include/plane.h>
#include <math/include/aabb.h>

ALICE_BEGIN

class BspNode{
    public:
        BspNode();
        BspNode(const Plane& p, int c1, int c2, const Aabb& aabb);
        BspNode(const BspNode &node);
        ~BspNode();
        const Plane&    GetPlane() const;
        int             ChildID(int c) const;
        const Aabb&    GetAabb() const;

        BspNode& operator=(const BspNode &node);
    private:
        Plane   m_plane;
        int     m_children[2];
        Aabb    m_aabb;
};

class BspBrush{
    public:
        BspBrush();
        BspBrush(int brushSide, int nBrushes, int texture);
        BspBrush(const BspBrush &brush);
        ~BspBrush();
        BspBrush& operator=(const BspBrush &brush);

        int GetFirstBrushSide() const;
        int GetNumberBrushes() const;
        int GetTextureIndex() const;
    private:
        int m_brushSide;
        int m_nBrushes;
        int m_texture;
};

class BspLeaf{
    public:
        friend class Bsp;
        BspLeaf();
        BspLeaf(const BspLeaf &leaf);

        BspLeaf& operator=(const BspLeaf &leaf);

    private:
    	int m_cluster; /**< \brief if cluster is negative, the leaf is outside the map or invalid. */
        int m_area; /**< \brief Areaportal area. */
       // int mins[3]; /**< \brief Bounding box min coordinates. */
       // int maxs[3]; /**< \brief Bounding bod max coordinates. */
        int m_leafface; /**< \brief Index to first leafface. */
        int m_numFaces; /**< \brief Number of leaffaces. */
        int m_leafbrush; /**< \brief Index to first brush. */
        int m_numBrushes; /**< \brief Number of brushes. */
        Aabb m_aabb;

};

ALICE_END

#endif
