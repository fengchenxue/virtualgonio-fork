#if !defined(CSIZEND_H)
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
#define CSIZEND_H

#pragma once

#include <iostream>

#include "Block1D.h"


//!\brief Un classe pour gerer des tailles en ND.
template <size_t N>
class CSizeND : public CBlock1D<size_t,N>
{
//Variables internes
protected:

//Les fonctions internes
protected:

//Les fonctions publiques
public:
    //!Constructeur simple.
    CSizeND() : CBlock1D<size_t,N>()
    {
        this->Zero();
    };

    //!Constructeur avec initialisation.
    CSizeND(const CSizeND<N>& source) : CBlock1D<size_t,N>(source)
    {
    };

    CSizeND(const CBlock1D<size_t,N>& source) : CBlock1D<size_t,N>(source)
    {
    };

    CSizeND(size_t s0, size_t s1, size_t s2) : CBlock1D<size_t,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
        this->m_Value[2]=s2;
    };

    CSizeND(size_t s0, size_t s1) : CBlock1D<size_t,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
    };

    CSizeND(size_t s0) : CBlock1D<size_t,N>()
    {
        this->m_Value[0]=s0;
    };

    //!Le destructeur simple
    virtual ~CSizeND() {};

    //!Operateur =
    /*!
       \brief Fixe toutes les tailles a la meme valeur.
       \param Source Le CSizeND a assigner.
       \return Le nouveau CSizeND.
    */
    CSizeND<N>& operator=(const size_t& source)
    {
        this->CBlock1D<size_t,N>::operator=(source);
        return *this;
    };

    //!Operator =
    CSizeND<N>& operator=(const CBlock1D<size_t,N>& source)
    {
        this->CBlock1D<size_t,N>::operator=(source);
        return *this;
    };

    //!Operateur <<
    /*!
       \brief Cette operateur imprime les tailles
       \param o La sortie d'impression (ecran ou fichier)
       \param Source Le mot imprimer
       \return L'impression
    */
    friend inline std::ostream & operator<<(std::ostream & o,const CSizeND<N>& Source)
    {
        size_t i = 0;
        while (i<N-1) o << Source[i++] << "\t";
        o << Source[i];
        return o;
    };

    //!Fonction pour connaitre la taille totale suivant toutes les dimensions.
    /*!
       \return La taille totale.
     */
    inline size_t GetSize() const
    {
        return this->GetMul();
    };

    //!Fonction pour connaitre le nombre de dimensions.
    /*!
       \return Le nombre de dimensions.
    */
    inline size_t GetND() const
    {
        return N;
    };

    //!Operateur d'incrementation.
    inline CSizeND<N> operator++(int)
    {
        CSizeND<N> Out(*this);
        size_t p=N;
        size_t *pdata=Out.m_Value+N;
        do
            (*--pdata)++;
        while(--p);
        return Out;
    };

    //!Operateur d'incremetation.
    CSizeND<N>& operator++()
    {
        size_t p=N;
        size_t *pdata=this->m_Value+N;
        do
            ++(*--pdata);
        while(--p);
        return *this;
    };

    //!Operateur d'incrementation.
    CSizeND<N> operator--(int)
    {
        CSizeND<N> Out(*this);
        size_t p=N;
        size_t *pdata=Out.m_Value+N;
        do
            (*--pdata)--;
        while(--p);
        return Out;
    };

    //!Operateur d'incremetation.
    CSizeND<N>& operator--()
    {
        size_t p=N;
        size_t *pdata=this->m_Value+N;
        do
            --(*--pdata);
        while(--p);
        return *this;
    };

    //!Operateur de cast en size_t
    inline operator size_t() const
    {
        return this->GetMul();
    };

    //!Operateur de cast en int
    inline operator int() const
    {
        return int(this->GetMul());
    };

    //!Fonction pour savoir si la taille est valide.
    /*!
        \brief Test si une des composantes de la taille est 0.
        \return True Si une composante est egale a 0.
    */
    inline bool IsZero() const
    {
        size_t p=N;
        const size_t *pdata=this->m_Value+N;
        do
        {
            if((*--pdata)==0)
                return true;
        }
        while(--p);
        return false;
    };

    //!Operateur <
    /*!
        \param Value La valeur de comparaison.
    */
    friend inline bool operator<(int Value, const CSizeND& size)
    {
        return Value<int(size.GetMul());
    }

    //!Operateur <
    /*!
        \param Value La valeur de comparaison.
    */
    friend inline bool operator<(size_t Value,const CSizeND& size)
    {
        return Value<size.GetMul();
    }

    //!Operateur <=
    /*!
        \param Value La valeur de comparaison.
    */
    friend inline bool operator<=(int Value,const CSizeND& size)
    {
        return Value<=int(size.GetMul());
    }

    //!Operateur <=
    /*!
        \param Value La valeur de comparaison.
    */
    friend inline bool operator<=(size_t Value,const CSizeND& size)
    {
        return Value<=size.GetMul();
    }

    //!Operateur >
    /*!
        \param Value La valeur de comparaison.
    */
    friend inline bool operator>(size_t Value,const CSizeND& size)
    {
        return Value>size.GetMul();
    }

    //!Operateur >
    /*!
        \param Value La valeur de comparaison.
    */
    friend inline bool operator>(int Value,const CSizeND& size)
    {
        return Value>int(size.GetMul());
    }

    //!Operateur >=
    /*!
        \param Value La valeur de comparaison.
    */
    friend inline bool operator>=(size_t Value,const CSizeND& size)
    {
        return Value>=size.GetMul();
    }

    //!Operateur >=
    /*!
        \param Value La valeur de comparaison.
    */
    friend inline bool operator>=(int Value,const CSizeND& size)
    {
        return Value>=int(size.GetMul());
    }
};

///Les definitions
typedef CSizeND<1> CSize1D;
typedef CSizeND<2> CSize2D;
typedef CSizeND<3> CSize3D;

#endif // !defined(CSIZEND_H)
