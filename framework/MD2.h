/*
 * MD2.h
 *
 *  Created on: Apr 24, 2009
 *      Author: steini
 */

#ifndef MD2_H_
#define MD2_H_
#include <framework/types.h>

#include <framework/MD2headers.h>
#include <math/include/vector.h>
#include <math/include/obb.h>
#include <framework/object.h>

#include <string>

ALICE_BEGIN

/* Animations suported by a md2 model
 * */
enum MD2_action{
	STAND,
	RUN,
	ATTACK,
	PAIN_A,
	PAIN_B,
	PAIN_C,
	JUMP,
	FLIP,
	SALUTE,
	FALLBACK,
	WAVE,
	POINT,
	CROUNCH_STAND,
	CROUNCH_WALK,
	CROUNCH_ATTACK,
	CROUNCH_PAIN,
	CROUNCH_DEATH,
	DEATH_FALLBACK,
	DEATH_FALLFORWARD,
	DEATH_FALLBACKSLOW,
	BOOM,
	MAX_ANIMATIONS
};


class MD2 : public ObjectScene{
public:
	MD2();
    MD2(const MD2 &md2);
	~MD2();

	int Load(const std::string &filename);

    int GetNumVertex() const;
    int GetNumGlCommands() const;
    int GetNumVertices() const;
    const Vec3* GetVerticeArray() const;
    const int* GetGlCommands() const;
    float GetRadius() const override;
    bool Collide(ObjectScene *obj, int *type) override;
    void DoCollide(int type) override;
protected:
    int     m_nVertices;
    int     m_nFrames;
    int     m_nGlCommands;
    float   m_scale;
    Vec3    *m_verticeArray;
    int     *m_glCommands;
    int     *m_lightNormals;
    char    *m_skins[64];

private:
    void CalcRadius();
    Obb     m_obb;
    Vector3 m_axis[MAX_ANIMATIONS];
    float   m_radius[MAX_ANIMATIONS];

};

ALICE_END

#endif /* MD2_H_ */
