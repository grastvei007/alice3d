/*
 * Skin.hpp
 *
 *  Created on: Apr 6, 2009
 *      Author: steini
 */

#ifndef SKIN_HPP_
#define SKIN_HPP_
#include <framework/types.h>
#include <framework/obj.h>

#include <string>

ALICE_BEGIN

enum texture_types{
    ALICE_TEXTURE2D = 0,
    ALICE_NORMAL_MAP = 1,
    ALICE_ALPHA_MAP = 2
};

class Material;

class Skin{
public:
    friend class SkinManager;
    static const int NumTextures = 8;
	Skin();
	Skin(const Skin &skin);
	~Skin();

	void AddMaterial(const Material &mtl);
	void AddTexture( texture_types tp, const char *filename);

	void SetMaterialID(int id);
	void SetTextureID(texture_types tp, int id);

	int GetMaterialID() const;
	int GetTextureID(texture_types tp) const;
	const Material* GetMaterial() const;

	bool Has(texture_types tp) const;

    Skin& operator=(const Skin& skin);

    friend std::ostream& operator << (std::ostream &out, const Skin &skin);
private:
	int m_materialID;
	int m_textureID[NumTextures];


	// Temp for information before skin is added
	// to the skin manager.
	Material *m_temp_material;
	std::string **m_temp_filenames; // texture names.

};


class Material{
public:
	Material();
	Material(const ObjMaterial &mtl);
	~Material();
	Material(const Material &mtl);

	void SetKa(float r, float g, float b);
	void SetKd(float r, float g, float b);
	void SetKs(float r, float g, float b);
	void SetNi(float ni);
	void SetNs(float ns);
	void SetD(float d);
	void SetIllum(int illum);

	const float* GetKa() const;
	const float* GetKd() const;
	const float* GetKs() const;
	float		GetNi() const;
	float		GetD() const;
	int			GetIllum() const;
	float		GetNs() const;

	//operators.
	Material& 	operator=(const Material &mtl);
	Material&   operator=(const ObjMaterial &mtl);
	bool		operator==(const Material &mtl);

    friend std::ostream& operator << (std::ostream &out, const Material &material);
private:
	float m_Ns;// 96.078431
	float m_Ka[3];// 0.000000 0.000000 0.000000
	float m_Kd[3];// 0.640000 0.640000 0.640000
	float m_Ks[3];// 0.500000 0.500000 0.500000
	float Ni;// 1.000000
	float m_d;// 1.000000
	int m_illum;// 2
};

ALICE_END

#endif /* SKIN_HPP_ */
