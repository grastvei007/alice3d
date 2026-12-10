
#ifndef RENDER_POLYGON_H
#define RENDER_POLYGON_H

#include <framework/types.h>
#include <math/include/polygon.h>

ALICE_BEGIN

class RenderPolygon : public Polygon {
    public:
        RenderPolygon();
        ~RenderPolygon();
        RenderPolygon(const Polygon &polygon);

        RenderPolygon& operator=(const RenderPolygon &rp);
        void SetNeigbour(int edge, int id);
        void Draw() const;
    private:
        bool m_visible;
        int  m_neigbours[3];

};

ALICE_END


#endif
