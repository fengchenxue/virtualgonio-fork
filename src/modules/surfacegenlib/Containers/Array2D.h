#if !defined(CARRAY2D_H)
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
#define CARRAY2D_H

#pragma once

#include "ArrayND.h"
#include "Array1D.h"
#include "SizeND.h"

enum{
    ARRAY2D_RESIZE_CENTER,  /*!<Les donnes sont au centre apres la nouvelle taille.*/
    ARRAY2D_RESIZE_UP_LEFT, /*!<Les donnes sont en haut a gauche apres la nouvelle taille.*/
    ARRAY2D_RESIZE_UP_RIGHT,/*!<Les donnes sont en haut a droite apres la nouvelle taille.*/
    ARRAY2D_RESIZE_DOWN_LEFT,/*!<Les donnes sont en bas a gauche apres la nouvlle taille.*/
    ARRAY2D_RESIZE_DOWN_RIGHT/*!<Les donnes sont en bas a droite apres la nouvelle taille.*/
};

/*!
   \brief Une classe conteneur pour gerer une matrice
*/
template <typename T>
class CArray2D : public CArrayND<T,2>
{
protected:

public:
    //!Constructeur simple
    CArray2D() : CArrayND<T,2>(){};

    //!Constructeur avec initialisation.
    /*!
        \param sizeRow Le nombre de lignes.
        \param sizeCol Le nombre de colonnes.
    */
    CArray2D(size_t sizeRow, size_t sizeCol) : CArrayND<T,2>(CSize2D(sizeRow,sizeCol)){};

    //!Constructeur avec initialisation.
    /*!
        \param size La taille du conteneur.
    */
    CArray2D(const CSizeND<2>& size) : CArrayND<T,2>(size){};

    //!Le constructeur avec initialisation.
    /*!
        \param source Un conteneur a recopier dans la classe.
    */
    CArray2D(const CArrayND<T,2>& source) : CArrayND<T,2>(source){};

    //!Destructeur
    virtual ~CArray2D(){
             };

    //!Operateur ()
    inline T &operator()(size_t nRow, size_t nCol) {
        BB_ASSERT(nRow<this->m_Size[0] && nCol<this->m_Size[1]);
        return *(this->m_Value+(nRow*this->m_Size[1]+nCol));};


    //!Operateur ()
    inline T operator()(size_t nRow, size_t nCol) const {
        BB_ASSERT(nRow<this->m_Size[0] && nCol<this->m_Size[1]);
        return *(this->m_Value+(nRow*this->m_Size[1]+nCol));};

    //!Operateur ()
    inline T &operator()(size_t nPos) {
        BB_ASSERT(nPos<this->GetFullSize());
        return *(this->m_Value+nPos);};

    //!Operateur ()
    inline T operator()(size_t nPos) const {
        BB_ASSERT(nPos<this->GetFullSize());
        return *(this->m_Value+nPos);};

    //!Fonction pour obtenir le nombre de colonnes
    /*!
     \return Le nombre de colonnes dans la matrice
    */
    inline size_t GetSizeCol() const {return this->m_Size[1];};

    //!Fonction pour obtenir le nombre de lignes
    /*!
     \return Le nombre de lignes dans la matrice
    */
    inline size_t GetSizeRow() const {return this->m_Size[0];};

    //!Fonction pour obtenir une colonne.
    /*!
        \param nCol La colonne a retourner.
    */
    CArray1D<T> GetCol(size_t nCol) const{
        BB_ASSERT(nCol<this->m_Size[1]);
        CArray1D<T> V(this->m_Size[0]);
        T* pstart = this->m_Value+nCol;
        for(size_t p=0; p<this->m_Size[0]; p++)
            V(p) = *(pstart+(p*this->m_Size[1]));
        return V;};

    //!Fonction pour obtenir une colonne.
    /*!
        \brief Cette fonction permet de limiter une allocation si
        Col est deja a la bonne taille.
        \param nCol La colonne a retourner.
        \param Col Le conteneur pour la colonne
    */
    void GetCol(size_t nCol, CArray1D<T>& Col) const{
        BB_ASSERT(nCol<this->m_Size[1]);
        Col.Allocation(CSize1D(this->m_Size[0]));
        T* pstart = this->m_Value+nCol;
        for(size_t p=0; p<this->m_Size[0]; p++)
            Col(p) = *(pstart+(p*this->m_Size[1]));};

    //!Fonction pour fixer les valeurs d'une colonne.
    /*!
        \param nCol Le numero de la colonne a remplacer.
        \param Col Les valeurs.
    */
    void SetCol(size_t nCol, const CArray1D<T>& Col){
        BB_ASSERT(nCol<this->m_Size[1]);
        BB_ASSERT(this->m_Size[0]==size_t(Col.GetSize()));
        T* pstart = this->m_Value+nCol;
        for(size_t p=0; p<this->m_Size[0]; p++)
            *(pstart+(p*this->m_Size[1]))=Col(p);};

    //!Fonction pour obtenir une ligne.
    /*!
        \param nRow La ligne a retourner.
    */
    CArray1D<T> GetRow(size_t nRow) const{
        BB_ASSERT(nRow<this->m_Size[0]);
        CArray1D<T> V(this->m_Size[1]);
        T* pstart = this->m_Value+nRow*this->m_Size[1];
        for(size_t p=0; p<this->m_Size[1]; p++)
            V(p) = *(pstart+p);
        return V;};

    //!Fonction pour obtenir une ligne.
    /*!
        \param nRow La ligne a retourner.
        \param Row Le conteneur pour la ligne.
    */
    void GetRow(size_t nRow, CArray1D<T>& Row) const{
        BB_ASSERT(nRow<this->m_Size[0]);
        Row.Allocation(CSize1D(this->m_Size[1]));
        T* pstart = this->m_Value+nRow*this->m_Size[1];
        for(size_t p=0; p<this->m_Size[1]; p++)
            Row(p) = *(pstart+p);};

    //!Fonction pour fixer une ligne.
    /*!
        \param nRow Le numero de ligne a remplacer.
        \param Row Les valeurs.
    */
    void SetRow(size_t nRow, const CArray1D<T>& Row){
        BB_ASSERT(nRow<this->m_Size[0]);
        BB_ASSERT(this->m_Size[1]==size_t(Row.GetSize()));
        T* pstart = this->m_Value+nRow*this->m_Size[1];
        for(size_t p=0; p<this->m_Size[1]; p++)
            *(pstart+p)=Row(p);};

    //!Fonction pour obtenir une partie du conteneur.
    /*!
        \param nRow Le numero de depart de la ligne.
        \param nCol Le numero de depart de la colonne.
        \param size La taille a selectionner.
    */
    CArray2D<T> GetSub(size_t nRow, size_t nCol, const CSize2D& size){
        BB_ASSERT(nRow+size[0]<=this->m_Size[0]);
        BB_ASSERT(nCol+size[1]<=this->m_Size[1]);
        CArray2D<T> sub(size);
        T* pstart = this->m_Value+nRow*this->m_Size[1]+nCol;
        for(size_t r=0; r<size[0]; r++)
        {
            for(size_t c=0; c<size[1]; c++)
                sub(r,c) = *(pstart+c);
            pstart+=this->m_Size[1];
        }
        return sub;};

    //!Fonction pour obtenir une partie du conteneur.
    /*!
        \param nRow Le numero de depart de la ligne.
        \param nCol Le numero de depart de la colonne.
        \param size La taille a selectionner.
        \param sub Le conteneur de sortie.
    */
    void GetSub(size_t nRow, size_t nCol, const CSize2D& size, CArray2D<T>& sub){
        BB_ASSERT(nRow+size[0]<=this->m_Size[0]);
        BB_ASSERT(nCol+size[1]<=this->m_Size[1]);
        sub.Allocation(size);
        T* pstart = this->m_Value+nRow*this->m_Size[1]+nCol;
        for(size_t r=0; r<size[0]; r++)
        {
            for(size_t c=0; c<size[1]; c++)
                sub(r,c) = *(pstart+c);
            pstart+=this->m_Size[1];
        }};

    //!Fonction pour fixer une partie du conteneur.
    /*!
        \param nRow Le numero de depart de la ligne.
        \param nCol Le numero de depart de la colonne.
        \param sub Le conteneur a recopier.
    */
    void SetSub(size_t nRow, size_t nCol, const CArray2D<T>& sub){
        BB_ASSERT(nRow+sub.GetSize()[0]<=this->m_Size[0]);
        BB_ASSERT(nCol+sub.GetSize()[1]<=this->m_Size[1]);
        T* pstart = this->m_Value+nRow*this->m_Size[1]+nCol;
        for(size_t r=0; r<sub.GetSize()[0]; r++)
        {
            for(size_t c=0; c<sub.GetSize()[1]; c++)
                *(pstart+c) = sub(r,c);
            pstart+=this->m_Size[1];
        }};

    void SetSub(size_t nRow, size_t nCol, const CSize2D& size, const T& sub){
        BB_ASSERT(nRow+size[0]<=this->m_Size[0]);
        BB_ASSERT(nCol+size[1]<=this->m_Size[1]);
        T* pstart = this->m_Value+nRow*this->m_Size[1]+nCol;
        for(size_t r=0; r<size[0]; r++)
        {
            for(size_t c=0; c<size[1]; c++)
                *(pstart+c) = sub;
            pstart+=this->m_Size[1];
        }};

    //!Fonction pour intervertir deux colonnes.
    /*!
        \param c1 La 1er colonne.
        \param c2 La 2eme colonne.
    */
    void SwapCol(size_t c1, size_t c2){
        BB_ASSERT(c1<this->m_Size[1] && c2<this->m_Size[1]);
        T *pc1 = this->m_Value+c1;
        T *pc2 = this->m_Value+c2;
        T tmp;
        for(size_t r=0; r<this->m_Size[0]; r++)
        {
            tmp  = *pc1;
            *pc1 = *pc2;
            *pc2 = tmp;
            pc1 +=  this->m_Size[1];
            pc2 +=  this->m_Size[1];
        }};

    //!Fonction pour intervertir deux lignes.
    /*!
        \param r1 La 1er ligne.
        \param r2 La 2eme ligne.
    */
    void SwapRow(size_t r1, size_t r2){
        BB_ASSERT(r1<this->m_Size[0] && r2<this->m_Size[0]);
        T *pr1 = this->m_Value+r1*this->m_Size[1];
        T *pr2 = this->m_Value+r2*this->m_Size[1];
        T tmp;
        for(size_t c=0; c<this->m_Size[1]; c++)
        {
            tmp  = *pr1;
            *pr1 = *pr2;
            *pr2 = tmp;
            pr1++;
            pr2++;
        }};

    //!Fonction pour changer la taille de l'array.
    /*!
        \param size La nouvelle taille.
        \param type La position des donnees (avec des zeros si plus grand
                                             ou donnees conservees si plus petit.)
    */
    void Resize(const CSize2D& size, unsigned char type=ARRAY2D_RESIZE_CENTER){
        CArray2D<T> newA(size);
        newA.SetZero();
        //Les positions de depart
        T *pold;
        T *pnew;
        //Le nombre de valeur a recopier
        size_t nRow=BBDef::Min(this->m_Size[0],size[0]);
        size_t nCol=BBDef::Min(this->m_Size[1],size[1]);
        //La variation
        int nDifRow=int(size[0]-this->m_Size[0]);
        int nDifCol=int(size[1]-this->m_Size[1]);
        //La valeur a ajouter par rapport au debut de chaque array
        size_t poldstart,pnewstart;
        switch(type)
        {
        case ARRAY2D_RESIZE_CENTER:
                poldstart=((BBDef::Max(-nDifRow,0)>>1)*this->m_Size[1])+(BBDef::Max(-nDifCol,0)>>1);
                pnewstart=((BBDef::Max(nDifRow,0)>>1)*size[1])+(BBDef::Max(nDifCol,0)>>1);
                break;
        case ARRAY2D_RESIZE_UP_LEFT:
                poldstart=0;
                pnewstart=0;
                break;
        case ARRAY2D_RESIZE_UP_RIGHT:
                poldstart=BBDef::Max(-nDifCol,0);
                pnewstart=BBDef::Max(nDifCol,0);
                break;
        case ARRAY2D_RESIZE_DOWN_LEFT:
                poldstart=BBDef::Max(-nDifRow,0)*this->m_Size[1];
                pnewstart=BBDef::Max(nDifRow,0)*size[1];
                break;
        case ARRAY2D_RESIZE_DOWN_RIGHT:
                poldstart=(BBDef::Max(-nDifRow,0)*this->m_Size[1])+BBDef::Max(-nDifCol,0);
                pnewstart=(BBDef::Max(nDifRow,0)*size[1])+BBDef::Max(nDifCol,0);
                break;
        default:
                BB_ASSERT(true);
                poldstart=0;//Eviter un warning
                pnewstart=0;
                break;
        }
        pold=this->m_Value+poldstart;
        pnew=newA.m_Value+pnewstart;
        for(size_t r=0; r<nRow; r++)
        {
            for(size_t c=0; c<nCol; c++)
                *(pnew+c) = *(pold+c);
            pnew+=size[1];
            pold+=this->m_Size[1];
        }
        *this = newA;};

    //!Operateur <<
    /*!
       \brief Cette operateur imprime le tableau
       \param o La sortie d'impression (ecran ou fichier)
       \param Source Le tableau a imprimer
       \return L'impression
    */
    friend std::ostream & operator<<(std::ostream & o,const CArray2D& Source){
           for(size_t l=0; l<Source.GetSize()[0]; l++)
           {
              for(size_t c=0; c<Source.GetSize()[1]; c++)
                 o << Source(l,c) << "\t";
              o << "**\n";
           }
            return o;};

    //!Fonction pour effectuer un flip suivant la hauteur.
    void FlipUD(){
            size_t sizerow=this->m_Size[0];
            size_t sizehalfrow=sizerow>>1;
            size_t sizecol=this->m_Size[1];
            T* p0=this->m_Value;
            T* p1=this->m_Value+(sizerow-1)*sizecol;
            for(size_t shr=0; shr<sizehalfrow; shr++)
            {
                for(size_t sc=0; sc<sizecol; sc++)
                    BBDef::Swap((*(p0+sc)),(*(p1+sc)));
                p0+=sizecol;
                p1-=sizecol;
            }};

    //!Fonction pour effectuer un flip suivant la largeur.
    void FlipLR(){
            size_t sizerow=this->m_Size[0];
            size_t sizecol=this->m_Size[1];
            size_t sizehalfcol=sizecol>>1;
            T* p0=this->m_Value;
            T* p1=this->m_Value+sizecol-1;
            for(size_t sr=0; sr<sizerow; sr++)
            {
                for(size_t shc=0; shc<sizehalfcol; shc++)
                    BBDef::Swap((*(p0+shc)),(*(p1-shc)));
                p0+=sizecol;
                p1+=sizecol;
            }};

    //!Fonction pour effecutuer un flip suivant la largeur et la hauteur.
    void FlipLRUD(){
            size_t sizerow=this->m_Size[0];
            size_t sizecol=this->m_Size[1];
            size_t sizehalf=(sizecol*sizerow)>>1;
            T* p0=this->m_Value;
            T* p1=this->m_Value+(sizerow-1)*sizecol+sizecol-1;
            for(size_t p=0; p<sizehalf; p++)
            {
                BBDef::Swap((*p0),(*p1));
                p0++;
                p1--;
            }};

    //!Fonction pour fixer toutes les valeurs a zeros.
    void Zero()
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            *(this->m_Value+p) = T(/*0*/);
    };

    //!Fonction pour allouer et fixer toutes les valeurs a zeros.
    inline void Zero(const CSize2D& size)
    {
        this->Allocation(size);
        this->Zero();
    };

    //!Fonction pour allouer et fixer toutes les valeurs a zeros.
    /*!
        \param sizeRow Le nombre de lignes.
        \param sizeCol Le nombre de colonnes.
    */
    inline void Zero(size_t sizeRow, size_t sizeCol)
    {
        this->Zero(CSize2D(sizeRow,sizeCol));
    };
};

///Les definitions
typedef CArray2D<float>         CArray2Df;
typedef CArray2D<double>        CArray2Dd;
typedef CArray2D<char>          CArray2Dc;
typedef CArray2D<unsigned char> CArray2Duc;
typedef CArray2D<int>           CArray2Di;
typedef CArray2D<unsigned int>  CArray2Dui;
typedef CArray2D<bool>          CArray2Db;

#endif // !defined(CARRAY2D_H)
