/*
 * =====================================================================================
 *
 *       Filename:  rectangle.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  10/11/2010 02:58:58 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef RECTANGLE2D_H
#define RECTANGLE2D_H

#include <alice/types.h>
#include <alice/math/matrix4.h>
#include <alice/renderdevice/render/renderPolygon.h>
#include <alice/renderdevice/model/model.h>
#include <alice/renderdevice/Skin.hpp>

#include <alice/math/ray.h>
#include <alice/math/plane.h>

ALICE_BEGIN


class Rectangle2D : public Model{
    public:
        Rectangle2D();
        ~Rectangle2D();
        Rectangle2D(const Rectangle2D &r);

        void AddSkin(const Skin &s);
        void SetSkinID(int id);
        int GetSkinID() const;
        const Skin& GetSkin() const;
        Vector3 GetMin() const;
        Vector3 GetMax() const;

        Vector3 intersectionPoint(const Vector3 &point);

        //void SetPosition(int x, int y);
        void SetSize(float size_x, float size_y);
        float GetWidth() const;
        float GetHeight() const;
        void Draw();
       // Rectangle2D& operator=(const Rectangle2D &r);
       bool Intersect(const Ray &ray, float L) const;
       bool Intersect(const Ray &ray, float L, Vector3 *p);
       bool isInside(const Vector3 &point) const;

    protected:
        void Init();
        //Matrix4 m_position;
        int m_skinid;
        Skin m_skin;
        RenderPolygon m_rectangle[2];
        float m_sizex;
        float m_sizey;
        Plane m_plane;
        //float m_width;


};

ALICE_END

#endif
