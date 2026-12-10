/*
 * =====================================================================================
 *
 *       Filename:  model.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/12/2010 08:55:03 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef MODEL_H
#define MODEL_H

#include<framework/types.h>

ALICE_BEGIN

enum modeltype{
    BILLBOARD,
    RECTANGLE2D,
    CUBE
};

/** \class Model holds basic information.

    This class holds information and make it possible to determine what
    kind of objet it is, because they are rendered differently.

**/
class Model{
    public:
        Model(){};
        Model(const Model &m){m_modeltype = m.m_modeltype;}
        void SetModelType(modeltype m){ m_modeltype = m;}
        modeltype GetModelType() const{return m_modeltype;}


/*        Model& operator=(const Model &m){
            if(this != &m){
                m_modeltype = m.m_modeltype;
            }
            return *this;
        }*/
      //  virtual void Draw() const = 0;
    protected:
        modeltype m_modeltype;

};

ALICE_END

#endif
