/*
 * =====================================================================================
 *
 *       Filename:  point.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/14/2009 12:06:52 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

 #ifndef POINT_H
 #define POINT_H


namespace alice{

 class Point{
     public:
        Point(float x=0, float y=0, float z=0);
        virtual ~Point();

        void Set(float x, float y, float z);
        const float* GetPoint() const;

    private:
        float m_point[3];

 };

}; // end namespace

 #endif



