#if !defined(CARRAY3D_H)
/*
    MIT License

    Copyright (c) 2020 Arthur Cavalier, Mickaël Ribardière and Benjamin Bringier

    Permission is hereby granted, free of charge, to any person obtaining a copy of 
    this software and associated documentation files (the "Software"), to deal in 
    the Software without restriction, including without limitation the rights to 
    use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies 
    of the Software, and to permit persons to whom the Software is furnished to do
    so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, 
    INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. 
    IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
    DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, 
    ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.s
*/
#define CARRAY3D_H

#pragma once

#include <iostream>
#include "ArrayND.h"
#include "SizeND.h"



/*!
   \brief Une classe pour gerer une matrice 3D.
*/
template <typename T>
class CArray3D : public CArrayND<T,3>
{
protected:

public:
   //!Le constructeur simple.
   CArray3D() : CArrayND<T,3>(){};

  //!Constructeur avec initialisation
  /*!
     \param nSizeLay Le nombre de couche dans la matrice.
     \param nSizeRow Le nombre de lignes dans la matrice.
     \param nSizeCol Le nombre de colonnes dans la matrice.
  */
  CArray3D(size_t nSizeLay, size_t nSizeRow, size_t nSizeCol) : CArrayND<T,3>(){
             this->Allocation(CSize3D(nSizeLay,nSizeRow,nSizeCol));};

  //!Constructeur avec initialisation
  /*!
     \param Source La matrice a recopier dans la nouvelle matrice
  */
  CArray3D(const CArray3D<T>& Source) : CArrayND<T,3>(){
             this->Allocation(Source.GetSize());
             for(size_t p=0; p<this->GetFullSize(); p++)
                 (*this)(p) = Source(p);};


  //!Constructeur avec initialisation
  /*!
     \param nSizeRow Le nombre de lignes dans la matrice.
     \param nSizeCol Le nombre de colonnes dans la matrice.
     \param val La valeur a fixer a toute l'array3D.
  */
  CArray3D(size_t nSizeLay,size_t nSizeRow, size_t nSizeCol, const T& val) : CArrayND<T,3>(){
               this->Allocation(CSize3D(nSizeLay,nSizeRow,nSizeCol));
               SetToAll(val);};

  //!Constructeur avec initialisation
  /*!
     \param size La taille de l'array3D.
     \param val La valeur a fixer a toute l'array3D.
  */
  CArray3D(const CSize3D& size, const T& val) : CArrayND<T,3>(){
              this->Allocation(size);
              this->SetToAll(val);};

  //!Constructeur avec initialisation
  /*!
     \param size La taille de l'array2D.
  */
  CArray3D(const CSize3D& size) : CArrayND<T,3>(){
              this->Allocation(size);};

   //!Le destructeur.
   ~CArray3D(){};

  //!Fonction pour obtenir le nombre de colonnes
  /*!
     \return Le nombre de colonnes dans la matrice
  */
  inline size_t GetSizeCol() const {return this->m_Size[2];};

  //!Fonction pour obtenir le nombre de lignes
  /*!
     \return Le nombre de lignes dans la matrice
  */
  inline size_t GetSizeRow() const {return this->m_Size[1];};

  //!Fonction pour obtenir le nombre de couches.
  /*!
     \return Le nombre de couches dans la matrice.
  */
  inline size_t GetSizeLay() const {return this->m_Size[0];};

  //!Fonction pour connaitre la taille de l'array.
  /*!
     \return la taille de l'array.
  */
  CSize3D GetSize() const{
          return CSize3D(this->m_Size[0],this->m_Size[1],this->m_Size[2]);};

  //!Operateur ()
  inline T &operator()(size_t nLayer, size_t nRow, size_t nColumn) {
	BB_ASSERT(nLayer < this->m_Size[0]);
	BB_ASSERT(nRow < this->m_Size[1]);
	BB_ASSERT(nColumn < this->m_Size[2]);
	return *(this->m_Value+(nLayer*this->m_Size[2]*this->m_Size[1]+nRow*this->m_Size[2]+nColumn));};


  //!Operateur ()
  inline T operator()(size_t nLayer, size_t nRow, size_t nColumn) const {
	BB_ASSERT(nLayer < this->m_Size[0]);
	BB_ASSERT(nRow < this->m_Size[1]);
	BB_ASSERT(nColumn < this->m_Size[2]);
	return *(this->m_Value+(nLayer*this->m_Size[2]*this->m_Size[1]+nRow*this->m_Size[2]+nColumn));};


  //!Operateur ()
  inline T &operator()(size_t nPosition) {
	BB_ASSERT(nPosition < this->GetFullSize() && nPosition >= 0);
	return *(this->m_Value+nPosition);};

  //!Operateur ()
  inline T operator()(size_t nPosition) const {
	BB_ASSERT(nPosition < this->GetFullSize() && nPosition >= 0);
	return *(this->m_Value+nPosition);};

    //!Operateur <<
    /*!
       \brief Cette operateur imprime le tableau
       \param o La sortie d'impression (ecran ou fichier)
       \param Source Le tableau a imprimer
       \return L'impression
    */
    friend std::ostream & operator<<(std::ostream & o,const CArray3D& Source){
           for(size_t l=0; l<Source.GetSizeLay(); l++)
           {
               o << "l("<<l<<"):\n";
               for(size_t r=0; r<Source.GetSizeRow(); r++)
               {
                  for(size_t c=0; c<Source.GetSizeCol(); c++)
                     o << Source(l,r,c) << "\t";
                  o << "\n";
               }
               o << "\n\n";
           }
            return o;};

};

///Les definitions
typedef CArray3D<float>         CArray3Df;
typedef CArray3D<double>        CArray3Dd;
typedef CArray3D<char>          CArray3Dc;
typedef CArray3D<unsigned char> CArray3Duc;
typedef CArray3D<int>           CArray3Di;
typedef CArray3D<unsigned int > CArray3Dui;

#endif // !defined(CARRAY3D_H)
