#if !defined(CSTACK_H)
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
#define CSTACK_H

#pragma once

#include <iostream>

#include "SizeND.h"

#include "../BBAssert.h"
#include "../Memory/MemoryChunk.h"
#include "../Memory/MemoryController.h"
#include "../Memory/MemoryManager.h"

#define STANDARD_SIZE_STACK 128

//!\brief Un classe pour gerer une pile LIFO.
template <typename T>
class CStack
{
//Variables internes
protected:
    T* m_pStack;                /*!<Le pointeur sur les valeurs.*/
    CSize1D m_Size;             /*!<La taille de la pile.*/
    CSize1D m_SizeValue;        /*!<Le nombre de valeur dans la pile.*/

    CSize1D m_SizeStandard;     /*!<La valeur standard de la pile.*/
//Les fonctions internes
protected:
    //!Fonction pour allouer la pile.
    inline void Allocation(const CSize1D& size)
    {
        if(size_t(m_Size) >= size)
            return;
        this->Delete();
        m_pStack = BB_NEW T[size_t(size)];
        m_Size = size;
        m_SizeValue = 0;
    }

    //!Fonction pour desallouer la pile.
    inline void Delete()
    {
        if(m_pStack!=NULL)
            BB_DELETE [] m_pStack;
    };

//Les fonctions publiques
public:
    //!Constructeur simple.
    CStack()
    {
        m_SizeStandard = STANDARD_SIZE_STACK;
        m_pStack = BB_NEW T[size_t(m_SizeStandard)];
        m_Size = m_SizeStandard;
        m_SizeValue = 0;
    };

    //!Constructeur avec initialisation.
    CStack(const CSize1D& size)
    {
        m_SizeStandard = STANDARD_SIZE_STACK;
        m_pStack = BB_NEW T[size_t(size)];
        m_Size = size;
        m_SizeValue = 0;
    };

    //!Constructeur avec initialisation.
    CStack(const CStack<T>& stack)
    {
        m_SizeStandard = STANDARD_SIZE_STACK;
        m_pStack = BB_NEW T[size_t(stack.m_Size)];
        m_Size = stack.m_Size;
        m_SizeValue = 0;
        for(size_t p=0; p<stack.m_SizeValue; p++)
            m_pStack[p] = stack.m_pStack[p];
        m_SizeValue = stack.m_SizeValue;
    };

    //!Le destructeur simple.
    virtual ~CStack()
    {
        Delete();
    };

    //!Operateur de recopie.
    inline CStack<T>& operator=(const CStack<T>& stack)
    {
        if(this == &stack)
            return *this;
        Allocation(stack.m_Size);
        m_SizeValue=stack.m_SizeValue;
        for(size_t p=0; p<m_SizeValue; p++)
            m_pStack[p] = stack.m_pStack[p];
        return *this;
    };

    //!Fonction pour changer la taille.
    inline void Resize(const CSize1D& size)
    {
        if(size_t(m_SizeValue)>size)
        {
            m_SizeValue=size;
        }
        else
        {
            CStack<T> stack(size);
            for(size_t p=0; p<m_SizeValue; p++)
                stack.m_pStack[p] = m_pStack[p];
            stack.m_SizeValue=m_SizeValue;
            (*this)=stack;
        }
    };

    //!Fonction pour ajouter une valeur dans la pile.
    inline void Push(const T& v)
    {
        if(m_Size==m_SizeValue)
            Resize(m_Size+m_SizeStandard);
        m_pStack[size_t(m_SizeValue)] = v;
        ++m_SizeValue;
    };

    //!Fonction pour lire une valeur dans la pile.
    inline void Pop(T& v)
    {
        BB_ASSERT(m_SizeValue[0]!=0);
        v = m_pStack[size_t(--m_SizeValue)];
    };

    //!Fonction pour lire une valeur dans la pile.
    inline T Pop()
    {
        BB_ASSERT(m_SizeValue[0]!=0);
        return m_pStack[size_t(--m_SizeValue)];
    };

    //!Operateur <<
    /*!
       \brief Cette operateur imprime la pile
       \param o La sortie d'impression (ecran ou fichier)
       \param stack La pile a imprimer
       \return L'impression
    */
    friend std::ostream & operator<<(std::ostream & o,const CStack<T>& stack)
    {
        o << "MaxSize : " << stack.m_Size << "\n";
        o << "StandardSize : " << stack.m_SizeStandard << "\n";
        for(size_t p=0; p<stack.m_SizeValue; p++)
            o << stack.m_pStack[p] << "\t";
        return o;
    };

    //!Fonction pour connaitre la taille.
    inline CSize1D GetSize() const
    {
        return m_SizeValue;
    };

    //!Fonction pour connaitre la taille maximale.
    inline CSize1D GetSizeMax() const
    {
        return m_Size;
    };

    //!Fonction pour connaitre la taille standard.
    inline CSize1D GetSizeStandard() const
    {
        return m_SizeStandard;
    };

    //!Fonction pour fixer la taille standard.
    inline void SetSizeStandard(const CSize1D& size)
    {
        m_SizeStandard = size;
    };

    //!Fonction pour savoir si la pile est remplie.
    inline bool Overflow() const
    {
        return (m_SizeValue == m_Size);
    };

    //!Fonction pour vider la pile.
    inline void Empty()
    {
        m_SizeValue=0;
    };

    //!Fonction pour vider la pile et refixer la taille (utilise une nouvelle allocation)
    inline void Empty(const CSize1D& size)
    {
        Delete();
        m_SizeStandard = STANDARD_SIZE_STACK;
        m_pStack = BB_NEW T[size_t(size)];
        m_Size = size;
        m_SizeValue = 0;
    }

    //!Fonction pour savoir si la pile est vide ou non.
    inline bool IsEmpty() const
    {
        return (m_SizeValue[0]==0);
    };

    //!Operateur []
    /*!
       \param n La position dans la pile (n<N value).
    */
    inline T& operator[](size_t n)
    {
        BB_ASSERT(n < m_SizeValue);
        return *(this->m_pStack+n);
    };

    //!Operateur []
    /*!
       \param n La position dans la pile (n<N value).
    */
    inline const T& operator[](size_t n) const
    {
        BB_ASSERT(n < m_SizeValue);
        return *(this->m_pStack+n);
    };

    //!Operateur ()
    /*!
       \param n La position dans la pile (n<N value).
    */
    inline T& operator()(size_t n)
    {
        BB_ASSERT(n < m_SizeValue);
        return *(this->m_pStack+n);
    };

    //!Operateur ()
    /*!
       \param n La position dans la pile (n<N value)..
    */
    inline const T& operator()(size_t n) const
    {
        BB_ASSERT(n < m_SizeValue);
        return *(this->m_pStack+n);
    };

    //!Fonction pour chercher une valeur.
    inline size_t Find(const T& v) const
    {
        for(size_t p=0; p<m_SizeValue; p++)
            if(m_pStack[p]==v)
                return p;
        return size_t(-1);
    };

    //!Fonction pour supprimer une valeur.
    inline void Remove(size_t n)
    {
        BB_ASSERT(n<m_SizeValue);
        size_t nvalue=m_SizeValue;
        --nvalue;
        for(size_t p=n; p<nvalue; p++)
            m_pStack[p]=m_pStack[p+1];
        --m_SizeValue;
    };
};

#endif // !defined(CSTACK_H)
