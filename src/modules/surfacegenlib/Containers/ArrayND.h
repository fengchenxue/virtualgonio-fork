#if !defined(CARRAYND_H)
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
#define CARRAYND_H

#pragma once

#include <math.h>

#include "../BBAssert.h"

#include "SizeND.h"

#include "../Definition.h"

#include "../Memory/MemoryChunk.h"
#include "../Memory/MemoryController.h"
#include "../Memory/MemoryManager.h"

/*!Enumeration des mode pour le padding*/
enum
{
    ARRAY_PADDING_VALUE = 0,       /*!< Le padding ajoute des zeros ou une valeur particuliere.*/
    ARRAY_PADDING_CIRCULAR,        /*!< Le padding reproduit periodique l'array.*/
    ARRAY_PADDING_REPLICATE,       /*!< Le padding reproduit les bords de l'array.*/
    ARRAY_PADDING_SYMMETRIC        /*!< Le padding reproduit par symetrie les bords de l'array.*/
};

/*!
   \brief Une classe pour gerer des tableaux en ND.
*/
template <typename T, size_t N>
class CArrayND
{
//Les variables internes
protected:
    T* m_Value; /*!<Le pointeur sur les valeurs.*/
    CSizeND<N> m_Size; /*!<La taille du tableau suivant toutes les directions.*/

//Les fonctions internes
protected:

//FONCTION pour le sort
    void internal_quicksort(bool updown, size_t start, size_t end, size_t pas=1)
    {
        if(start<end)
        {
            size_t q = internal_partition(updown,start,end,pas);
            internal_quicksort(updown,start,q,pas);
            internal_quicksort(updown,/*(q+1)*/(q+pas),end,pas);
        }
    };

    size_t internal_partition(bool updown, size_t start, size_t end, size_t pas=1)
    {
        T x = m_Value[start];
        while(start<end)
        {
            while(start<end && (m_Value[end]==x || (m_Value[end]>x)^updown))
                //--end;
                end-=pas;
            T temp = m_Value[end];
            m_Value[end] = m_Value[start];
            m_Value[start] = temp;
            while(start<end && (m_Value[start]==x || (m_Value[start]<x)^updown))
                //++start;
                start+=pas;
            temp = m_Value[end];
            m_Value[end] = m_Value[start];
            m_Value[start] = temp;
        }
        return start;
    };

//FONCTION POUR LE PADDING
    //!Fonction pour la recopie des anciennes valeurs pour le padding.
    /*!
        \param pdataold Le pointeur sur les donnees a copier.
        \param sizeold La taille des donnees a copier.
        \param pdatanew Le pointeur sur les nouvelles donnees.
        \param sizepad La taille du padding pour chaque dimension (le nb de zero a mettre dans chaque dimension).
        \param dim La dimension actuelle.
        \param paddir : La direction du padding (0: avant, 1: apres, 2: les deux).
    */
    void internal_padding_copy(T* &pdataold, CSizeND<N>& sizeold,
                               T* &pdatanew, CSizeND<N>& sizenew, CBlock1D<size_t,N>& sizepadc,
                               CBlock1D<size_t,N>& sizenewc, CBlock1D<size_t,N>& sizeoldc,
                               const CSizeND<N>& sizepad,
                               size_t dim, size_t paddir, size_t padtype, const T& padValue)
    {
        if(paddir!=1)//pad suivant la dim
        {
            if(padtype==ARRAY_PADDING_VALUE)//Fixe une valeur pour la padding
                for(size_t i=0; i<sizepadc[dim]; i++)
                {
                    (*pdatanew) = padValue;
                    pdatanew++;
                }
            else if(padtype==ARRAY_PADDING_REPLICATE)//Recopie des bords
                for(size_t i=0; i<sizepadc[dim]; i++)
                {
                    int pos=BBDef::Clamp(int(i%sizenewc[0])-int(sizepad[N-1]),0,int(sizeold[N-1]-1));
                    for(int n=0; n<int(N)-2; n++)
                        pos+=BBDef::Clamp(int(i%sizenewc[n+1]/sizenewc[n])-int(sizepad[N-2-n]),0,int(sizeold[N-1-n]))*int(sizeoldc[n]);
                    (*pdatanew)=(*(pdataold+pos));
                    pdatanew++;
                }
            else if(padtype==ARRAY_PADDING_SYMMETRIC)//Recopie par symetrie
            {
                for(size_t i=0; i<sizepadc[dim]; i++)
                {
                    //Cherche la distance par rapport a la 1er valeur
                    //suivant toutes les dimensions -dim.
                    int dist[N];
                    for(size_t n=0; n<N; n++)
                        dist[n]=0;
                    dist[0] = int(i%sizenewc[0]-sizepad[N-1]);
                    if(dist[0]<0)
                        dist[0]=-dist[0]-1;
                    dist[0]=(dist[0]/int(sizeold[N-1]))%2==0? dist[0]%int(sizeold[N-1]) : int(sizeold[N-1])-1-dist[0]%int(sizeold[N-1]);
                    int j=int(i);
                    for(int n=1; n<int(N)-int(dim); n++)
                    {
                        j/=int(sizenew[N-n]);
                        dist[n]=j%int(sizenew[N-n-1])-int(sizepad[N-n-1]);
                        if(dist[n]<0)
                            dist[n]=-dist[n]-1;
                        dist[n]=(dist[n]/int(sizeold[N-n-1]))%2==0 ? dist[n]%int(sizeold[N-n-1]) : int(sizeold[N-n-1])-1-dist[n]%int(sizeold[N-n-1]);
                        dist[n]*=int(sizeoldc[n-1]);
                    }
                    //Calcul la position dans la matrice old
                    int pos=0;
                    for(size_t n=0; n<N; n++)
                        pos+=dist[n];
                    (*pdatanew)=(*(pdataold+pos));
                    pdatanew++;
                }
            }
            else//ARRAY_PADDING_CIRCULAR : Recopie par periode
            {
                for(size_t i=0; i<sizepadc[dim]; i++)
                {
                    //Cherche la distance par rapport a la 1er valeur
                    //suivant toutes les dimensions -dim.
                    int dist[N];
                    for(size_t n=0; n<N; n++)
                        dist[n]=0;
                    dist[0] = i%int(sizenewc[0])-int(sizepad[N-1]);
                    if(dist[0]<0)
                        dist[0]=int(sizeold[N-1])-1-(-dist[0]-1)%int(sizeold[N-1]);
                    else
                        dist[0]=dist[0]%sizeold[N-1];
                    int j=int(i);
                    for(int n=1; n<int(N)-int(dim); n++)
                    {
                        j/=int(sizenew[N-n]);
                        dist[n]=j%sizenew[N-n-1]-int(sizepad[N-n-1]);
                        if(dist[n]<0)
                            dist[n]=int(sizeold[N-n-1])-1-(-dist[n]-1)%sizeold[N-n-1];
                        else
                            dist[n]=dist[n]%sizeold[N-n-1];
                        dist[n]*=int(sizeoldc[n-1]);
                    }
                    //Calcul la position dans la matrice old
                    int pos=0;
                    for(size_t n=0; n<N; n++)
                        pos+=dist[n];
                    (*pdatanew)=(*(pdataold+pos));
                    pdatanew++;
                }
            }
        }
        if(dim==(N-1))//Copie de donnee
            for(size_t p=0; p<sizeold[dim]; p++)
            {
                (*pdatanew)=(*pdataold);
                pdatanew++;
                pdataold++;
            }
        else//Saute une dim pour aller vers les donnees
            for(size_t d=0; d<sizeold[dim]; d++)
                internal_padding_copy(pdataold,sizeold,pdatanew,sizenew,sizepadc,
                                      sizenewc,sizeoldc,sizepad,dim+1,paddir,padtype,padValue);
        if(paddir!=0)//pad suivant la dim
        {
            if(padtype==ARRAY_PADDING_VALUE)//Fixe une valeur pour le padding
                for(size_t i=0; i<sizepadc[dim]; i++)
                {
                    (*pdatanew) = padValue;
                    pdatanew++;
                }
            else if(padtype==ARRAY_PADDING_REPLICATE)//Recpie des bords
            {
                pdatanew+=sizepadc[dim]-1;
                pdataold--;
                for(size_t i=0; i<sizepadc[dim]; i++)
                {
                    int pos=BBDef::Clamp(int(i%sizenewc[0])-int(sizepad[N-1]),0,int(sizeold[N-1]-1));
                    for(int n=0; n<int(N)-2; n++)
                        pos+=BBDef::Clamp(int(i%sizenewc[n+1]/sizenewc[n])-int(sizepad[N-2-n]),0,int(sizeold[N-1-n]))*int(sizeoldc[n]);
                    (*(pdatanew-i))=(*(pdataold-pos));
                }
                pdatanew++;
                pdataold++;
            }
            else if(padtype==ARRAY_PADDING_SYMMETRIC)//Fixe une valeur pour le padding
            {
                pdatanew+=sizepadc[dim]-1;
                pdataold--;
                for(size_t i=0; i<sizepadc[dim]; i++)
                {
                    //Cherche la distance par rapport a la 1er valeur
                    //suivant toutes les dimensions -1.
                    int dist[N];
                    for(size_t n=0; n<N; n++)
                        dist[n]=0;
                    dist[0] = int(i%sizenewc[0]-sizepad[N-1]);
                    if(dist[0]<0)
                        dist[0]=-dist[0]-1;
                    dist[0]=(dist[0]/int(sizeold[N-1]))%2==0? dist[0]%sizeold[N-1] : int(sizeold[N-1])-1-dist[0]%sizeold[N-1];
                    int j=int(i);
                    for(int n=1; n<int(N)-int(dim); n++)
                    {
                        j/=int(sizenew[N-n]);
                        dist[n]=j%sizenew[N-n-1]-int(sizepad[N-n-1]);
                        if(dist[n]<0)
                            dist[n]=-dist[n]-1;
                        dist[n]=(dist[n]/int(sizeold[N-n-1]))%2==0 ? dist[n]%sizeold[N-n-1] : int(sizeold[N-n-1])-1-dist[n]%sizeold[N-n-1];
                        dist[n]*=int(sizeoldc[n-1]);
                    }
                    //Calcul la position dans la matrice old
                    int pos=0;
                    for(size_t n=0; n<N; n++)
                        pos+=dist[n];
                    *(pdatanew-i)=(*(pdataold-pos));
                }
                pdatanew++;
                pdataold++;
            }
            else//ARRAY_PADDING_CIRCULAR : Recopie par periode
            {
                pdatanew+=sizepadc[dim]-1;
                pdataold--;
                for(size_t i=0; i<sizepadc[dim]; i++)
                {
                    //Cherche la distance par rapport a la 1er valeur
                    //suivant toutes les dimensions -dim.
                    int dist[N];
                    for(size_t n=0; n<N; n++)
                        dist[n]=0;
                    dist[0] = int(i%sizenewc[0]-sizepad[N-1]);
                    if(dist[0]<0)
                        dist[0]=int(sizeold[N-1])-1-(-dist[0]-1)%sizeold[N-1];
                    else
                        dist[0]=dist[0]%sizeold[N-1];
                    int j=int(i);
                    for(int n=1; n<int(N)-int(dim); n++)
                    {
                        j/=int(sizenew[N-n]);
                        dist[n]=j%sizenew[N-n-1]-int(sizepad[N-n-1]);
                        if(dist[n]<0)
                            dist[n]=int(sizeold[N-n-1])-1-(-dist[n]-1)%sizeold[N-n-1];
                        else
                            dist[n]=dist[n]%sizeold[N-n-1];
                        dist[n]*=int(sizeoldc[n-1]);
                    }
                    //Calcul la position dans la matrice old
                    int pos=0;
                    for(size_t n=0; n<N; n++)
                        pos+=dist[n];
                    (*(pdatanew-i))=(*(pdataold-pos));
                }
                pdatanew++;
                pdataold++;
            }
        }
    }

//Les fonctions publiques
public:
    //!Le constructeur simple.
    CArrayND()
    {
        m_Value = NULL;
        m_Size = 0;
    };

    //!Le constructeur avec initialisation.
    /*!
       \param Source Le tableau a initialiser dans la classe.
    */
    CArrayND(const CArrayND<T,N>& Source)
    {
        m_Value = NULL;
        m_Size = 0;
        Allocation(Source.m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            m_Value[p] = Source.m_Value[p];
    };

    //!Le constructeur avec initialisation.
    /*!
        \brief Ce constructeur initialise la matrice a la taille indiquee.
        \param size La taille de la classe.
    */
    CArrayND(const CSizeND<N>& size)
    {
        m_Value = NULL;
        m_Size = 0;
        Allocation(size);
    };

    //!Le destructeur.
    virtual ~CArrayND()
    {
        if(m_Value != NULL)
            BB_DELETE [] m_Value;
    };

    //!Fonction pour allouer la matrice
    /*!
       \brief Cette fonction alloue une matrice de taille N mais ne met
        pas les valeurs a zero.
       \param size Les tailles suivant toutes les directions
    */
    inline void Allocation(const CSizeND<N>& size)
    {
        BB_ASSERT_CONTINUE(!size.IsZero());
        //N'alloue pas une meme taille
        if(m_Size.GetSize() == size.GetSize())
        {
            m_Size=size;
            return;
        }
        Delete();
        m_Size=size;
        if(m_Size.IsZero())
            return;
        this->m_Value = BB_NEW T[m_Size.GetSize()];
        BB_ASSERT(this->m_Value!=NULL);
    };

    //!Fonction pour allouer la matrice
    /*!
       \brief Cette fonction alloue une matrice de taille N mais ne met
        pas les valeurs a zero.
       \param s La liste des tailles suivant toutes les directions
    */
    inline void Allocation(size_t s, ...)
    {
        CSizeND<N> size;
        va_list varg;
        va_start(varg,s);
        size_t i=0;
        size[i] = s;
        while(s && i<N-1)
        {
            i++;
            size[i] = va_arg(varg,size_t);
        }
        va_end(varg);
        this->Allocation(size);
    };

    //!Fonction pour desallouer le tableau
    inline void Delete()
    {
        if(this->m_Value != NULL)
        {
            BB_DELETE [] this->m_Value;
            this->m_Value = NULL;
            m_Size=0;
        }
    };

    //!Fonction pour obtenir la taille totale de la matrice.
    /*!
       \brief Cette fonction en renvoie pas les tailles suivant les ND mais la taille totale de l'allocation.
       \return La taille totale de l'allocation.
    */
    inline size_t GetFullSize() const
    {
        return m_Size.GetSize();
    };

    //!Fonction pour obtenir les tailles suivant toutes les dimensions
    /*!
       \return Les tailles suivant les N D.
    */
    inline CSizeND<N> GetSize() const
    {
        return m_Size;
    };

    //!Fonction pour fixer la taille de la matrice.
    /*!
       \param size La taille de la matrice.
    */
    void SetSize(const CSizeND<N>& size)
    {
        this->Allocation(size);
    };

    //!Operateur <<
    /*!
       \brief Cette operateur imprime les tailles
       \param o La sortie d'impression (ecran ou fichier)
       \param Source Le mot imprimer
       \return L'impression
    */
    friend std::ostream & operator<<(std::ostream & o,const CArrayND<T,N>& Source)
    {
        size_t i=0;
        while(i<Source.m_Size.GetSize()) o<<Source.m_Value[i++]<<"\t";
        return o;
    };

    //!Operateur ()
    inline T &operator()(size_t nPosition)
    {
        BB_ASSERT(nPosition < m_Size);
        return *(this->m_Value+nPosition);
    };

    //!Operateur ()
    inline T operator()(size_t nPosition) const
    {
        BB_ASSERT(nPosition < m_Size);
        return *(this->m_Value+nPosition);
    };

    //!L'operateur [].
    /*!
       \param c La coordonnees numero c.
    */
    inline T& operator[](const size_t nPosition)
    {
        BB_ASSERT(nPosition < m_Size);
        return *(this->m_Value+nPosition);
    };

    //!L'operateur [].
    /*!
       \param c La coordonnees numero c.
    */
    inline const T& operator[](const size_t nPosition) const
    {
        BB_ASSERT(nPosition < m_Size);
        return *(this->m_Value+nPosition);
    };

    //!Fonction pour fixer toutes les valeurs a zeros.
    void SetZero()
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            *(m_Value+p) = T(/*0*/);
    };

    //!Fonction pour fixer toutes les valeurs a zeros.
    void Zero()
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            *(m_Value+p) = T(/*0*/);
    };

    //!Fonction pour allouer et fixer toutes les valeurs a zeros.
    inline void Zero(const CSizeND<N>& size)
    {
        this->Allocation(size);
        this->Zero();
    };

    //!Fonction pour fixer une valeur a toutes les cellules.
    /*!
       \param value La valeur a fixer.
    */
    void SetToAll(const T& value)
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            *(m_Value+p) = value;
    };

    //!Fonction pour fixer toutes les valeurs a un.
    void SetOne()
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            *(m_Value+p) = T(1);
    };

    //!Fonction pour savoir si le tableau est alloue
    inline bool IsValid() const
    {
        return (m_Value != NULL);
    };

    //!Fonction pour obtenir l'adresse memoire des valeurs.
    /*!
       \return L'adresse memoire des valeurs.
    */
    inline const T* GetPtr() const
    {
        return m_Value;
    };

    //!Fonction pour obtenir l'adresse memoire d'une cellule.
    inline const T* GetPtr(size_t idx) const
    {
        return m_Value+idx;
    }

    //!Fonction pour obtenir l'adresse memoire des valeurs.
    /*!
        \brief Attention, cette fonction retourne un non-const. Il ne faut pas modifier cette adresse, sinon le programme plantera.
        \return L'adresse memoire des valeurs.
    */
    inline T* GetNoConstPtr() const
    {
        return m_Value;
    };

    //!Fonction pour obtenir l'adresse memoire d'une cellule.
    /*!
        \brief Attention, cette fonction retourne un non-const. Il ne faut pas modifier cette adresse, sinon le programme plantera.
        \return L'adresse memoire des valeurs.
    */
    inline T* GetNoConstPtr(size_t idx) const
    {
        return m_Value+idx;
    };

    //!Operateur de recopie
    /*!
        \param Source La matrice a recopier
        \return La matrice recopiee
    */
    CArrayND<T,N>& operator =(const CArrayND<T,N>& Source)
    {
        if(&Source == this) return *this; //Verification de l'auto-affectation
        Allocation(Source.GetSize());
        size_t sizearray=size_t(this->m_Size);
        T* pv=m_Value;
        T* pvs=Source.m_Value;
        for(size_t p=0; p<sizearray; p++)
            //m_Value[p] = Source.m_Value[p];
            (*pv++)= (*pvs++);
        return *this;
    };

    //!Operateur +=
    CArrayND<T,N>& operator +=(const CArrayND<T,N>& Source)
    {
        BB_ASSERT(m_Size==Source.m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            m_Value[p] += Source.m_Value[p];
        return *this;
    };

    //!Operateur +=
    CArrayND<T,N>& operator +=(const T& val)
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            m_Value[p] += val;
        return *this;
    };

    //!Operateur +
    CArrayND<T,N> operator+(const CArrayND<T,N>& A1)
    {
        BB_ASSERT(m_Size==A1.m_Size);
        CArrayND<T,N> A;
        A.Allocation(m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = A1.m_Value[p]+m_Value[p];
        return A;
    };

    //!Operateur +
    CArrayND<T,N> operator+(const T& A2)
    {
        CArrayND<T,N> A;
        A.Allocation(m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = m_Value[p]+A2;
        return A;
    };

    //!Operateur +
    friend CArrayND<T,N> operator+(const T& A2, const CArrayND<T,N>& A1)
    {
        CArrayND<T,N> A;
        A.Allocation(A1.GetSize());
        size_t sizearray=A1.GetFullSize();
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = A1.m_Value[p]+A2;
        return A;
    };

    //!Operateur -=
    CArrayND<T,N>& operator -=(const CArrayND<T,N>& Source)
    {
        BB_ASSERT(m_Size==Source.m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            m_Value[p] -= Source.m_Value[p];
        return *this;
    };

    //!Operateur -=
    CArrayND<T,N>& operator -=(const T& val)
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            m_Value[p] -= val;
        return *this;
    };

    //!Operateur -
    CArrayND<T,N> operator-(const CArrayND<T,N>& A1)
    {
        BB_ASSERT(m_Size==A1.m_Size);
        CArrayND<T,N> A;
        A.Allocation(m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = A1.m_Value[p]-m_Value[p];
        return A;
    };

    //!Operateur -
    CArrayND<T,N> operator-(const T& A2)
    {
        CArrayND<T,N> A;
        A.Allocation(m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = m_Value[p]-A2;
        return A;
    };

    //!Operateur -
    friend CArrayND<T,N> operator-(const T& A2, const CArrayND<T,N>& A1)
    {
        CArrayND<T,N> A;
        A.Allocation(A1.GetSize());
        size_t sizearray=size_t(A1.GetFullSize());
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = A2-A1.m_Value[p];
        return A;
    };

    //!Operateur *=
    CArrayND<T,N>& operator *=(const T& val)
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            m_Value[p] *= val;
        return *this;
    };

    //!Operateur *
    CArrayND<T,N> operator*(const T& A2)
    {
        CArrayND<T,N> A;
        A.Allocation(m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = m_Value[p]*A2;
        return A;
    };

    //!Operateur *
    friend CArrayND<T,N> operator*(const T& A2, const CArrayND<T,N>& A1)
    {
        CArrayND<T,N> A;
        A.Allocation(A1.GetSize());
        size_t sizearray=A1.GetFullSize();
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = A2*A1.m_Value[p];
        return A;
    };

    //!Operateur /=
    CArrayND<T,N>& operator /=(const T& val)
    {
        BB_ASSERT(val!=T(/*0*/));
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            m_Value[p] /= val;
        return *this;
    };

    //!Operateur /
    CArrayND<T,N> operator/(const T& A2)
    {
        BB_ASSERT(A2!=T(0));
        CArrayND<T,N> A;
        A.Allocation(m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = m_Value[p]/A2;
        return A;
    };

    //!Operateur ==
    /*!
       \param L'array a comparer.
       \return true si egale
       \return false sinon
    */
    bool operator==(const CArrayND<T,N>& Source)
    {
        if(Source.GetSize() != this->GetSize())
            return false;
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            if(this->m_Value[p] != Source.m_Value[p])
                return false;
        return true;
    };

    //!Operateur !=
    /*!
       \param L'array a comparer.
       \return true si egale
       \return false sinon
    */
    bool operator!=(const CArrayND<T,N>& Source)
    {
        if(Source.GetSize() != this->GetSize())
            return true;
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            if(this->m_Value[p] != Source.m_Value[p])
                return true;
        return false;
    };

    //!Fonction pour trier les valeurs dans la matrice par ordre croissant ou decroissant.
    /*!
       \param updown Si updown est egal a true, la matrice est triee par ordre decroissant. Sinon elle est triee par ordre croissant.
       \param start La position de debut pour trier la matrice.
       \param end La position de fin pour trier la matrice.
    */
    void QuickSort(bool updown=true, size_t start=-1, size_t end=-1)
    {
        if(int(start)==-1)
        {
            start = 0;
            end = this->GetFullSize()-1;
        }
        BB_ASSERT(start < GetFullSize() && start >= 0);
        BB_ASSERT(end < GetFullSize() && end >= 0);
        internal_quicksort(updown,start,end);
    };

    //!Fonction pour realiser un padding sur la matrice.
    /*!
        \param padsize : La taille a ajouter dans toutes les directions.
        \param padtype : Le type de padding (0: zero ou valeur 1: circular, 2: replicate, 3: symmetric).
        \param paddir : La direction du padding (0: avant, 1: apres, 2: les deux).
        \param padValue : La valeur pour le mode valeur (padtype=0).
    */
    void PadArray(const CSizeND<N>& padsize, size_t padtype=ARRAY_PADDING_VALUE, size_t paddir=2, const T& padValue=T(/*0*/))
    {
        BB_ASSERT(padtype<4 && paddir<3);//Test des parametres
        //Copie de l'array actuel
        CArrayND<T,N> aold=(*this);
        //Change la taille
        CSizeND<N> newsize(aold.GetSize());
        CSizeND<N> oldsize(aold.GetSize());
        if(paddir<2)
            newsize+=padsize;
        else
            newsize+=padsize*size_t(2);
        this->Allocation(newsize);
        //Gestion des pointeurs
        CBlock1D<size_t,N> posp;
        for(size_t n=0; n<N; n++)
        {
            posp[n]=1;
            for(size_t nn=n+1; nn<N; nn++)
                posp[n]*=newsize[nn];
            posp[n]*=padsize[n];
        }
        CBlock1D<size_t,N> newsizec;
        newsizec[0]=newsize[N-1];
        CBlock1D<size_t,N> oldsizec;
        oldsizec[0]=oldsize[N-1];
        for(size_t n=1; n<N; n++)
        {
            newsizec[n]=newsizec[n-1]*newsize[N-1-n];
            oldsizec[n]=oldsizec[n-1]*oldsize[N-1-n];
        }
        //Recopie suivant toutes les directions
        T* pdataNew=this->m_Value;
        T* pdataOld=aold.m_Value;
        internal_padding_copy(pdataOld,oldsize,pdataNew,newsize,posp,newsizec,oldsizec,padsize,0,paddir,padtype,padValue);
    };
};

#endif // !defined(CARRAYND_H)
