/*
 * Obj.h
 *
 *  Created on: Oct 20, 2009
 *      Author: steini
 */

#ifndef OBJ_H_
#define OBJ_H_

#include <framework/types.h>
#include <string>
#include <vector>
#include <math/include/polygon.h>

ALICE_BEGIN
class Obj;

class ObjMaterial{
    friend class Obj;
    public:
        ObjMaterial();
        ~ObjMaterial();
        ObjMaterial(const ObjMaterial &material);

        void SetName(const std::string &str);
        const std::string& GetName() const;

        float GetNs() const;
        Vec3 GetKa() const;
        Vec3 GetKd() const;
        Vec3 GetKs() const;
        float GetNi() const;
        float GetD() const;
        int GetIllum() const;
        const std::string& GetTextureName() const;

        bool hasTexture() const;

        friend std::ostream &operator<< (std::ostream &out, const ObjMaterial &mtl);
    private:
        std::string     m_name;
        float           m_Ns;
        Vec3            m_Ka;
        Vec3            m_Kd;
        Vec3            m_Ks;
        float           m_Ni;
        float           m_d;
        int             m_illum;
        std::string     m_texturename;
};

class Mesh{
    friend class Obj;
    public:
        //Mesh();
        ~Mesh();
        Mesh(const Mesh &mesh);

        void SetMaterialName(const std::string &name);
        void AddIndex(size_t index);

        const std::vector<int>& GetIndexList() const;
        int GetNumberIndices() const;
        int GetMaterialID();

        const ObjMaterial& GetMaterial() const;
        bool hasMaterial() const;

    private:
        Mesh(const std::vector<ObjMaterial> &m, const std::string &name);

        const std::vector<ObjMaterial> &m_material;
        std::string m_name;
        std::string m_materialname;
        std::vector<int> m_indexlist;

        int m_materialID;
};

class Obj{
    public:
        Obj(const char *filename);
        ~Obj();

        bool Load();
        bool LoadMtl();
        int NumberPolygons() const;
        const std::vector<Polygon>& GetPolygons() const;
        int GetNumberVertices() const;
        size_t GetNumberMeshes() const;
        void SwizzleYZ();
        void Scale(float s);

        const std::string& GetName() const;

        const Mesh* GetMesh(size_t id) const;

    private:
        std::string m_filename;
        std::string m_mtdlib;
        std::string m_name;
        std::vector<Polygon> m_polygons;
        std::vector<ObjMaterial> m_material;
        std::vector<Mesh*> m_meshes;

        int m_numVertices;
};

ALICE_END


#endif /* OBJ_H_ */
