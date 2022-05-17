#if !defined(REFERENCECOUNTED_H)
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
#define REFERENCECOUNTED_H

#pragma once
#include "MemoryManager.h"

class CReferenceCounted
{
private:
        //On bloque l'utilisation de ces fonctions
        CReferenceCounted(const CReferenceCounted&);
        CReferenceCounted& operator=(const CReferenceCounted&);

public:
        //!Le constructeur.
        CReferenceCounted() {m_nReferences=0;};

        size_t m_nReferences; /*!<Le nombre de reference qui utilise la ressource.*/
};

template <typename T>
class CReferencePtr
{
private:
        T *m_ptr;     /*!<Le pointeur sur l'objet a referencer.*/

public:
        //!Le constructeur.
        CReferencePtr(T* p = NULL){
                m_ptr = p;
                if(m_ptr)
                    m_ptr->m_nReferences++;
                    };

        //!Le constructeur avec passage de reference.
        CReferencePtr(const CReferencePtr<T>& r){
                m_ptr = r.m_ptr;
                if(m_ptr)
                    m_ptr->m_nReferences++;
                    };

        //!Operateur = (recopie)
        inline CReferencePtr& operator=(const CReferencePtr<T>& r){
                if(r.m_ptr)
                    r.m_ptr->m_nReferences++;
                if(m_ptr)
                    m_ptr->m_nReferences--;
                if(m_ptr && m_ptr->m_nReferences == 0)
                   BB_DELETE(m_ptr);
                m_ptr = r.m_ptr;
                return *this;};

        //!Operateur = (affectation)
        inline CReferencePtr& operator=(T* p){
                if(p)
                    p->m_nReferences++;
                if(m_ptr)
                    m_ptr->m_nReferences--;
                if(m_ptr && m_ptr->m_nReferences == 0)
                    BB_DELETE(m_ptr);
                m_ptr = p;
                return *this;};

        //!Le destructeur.
        ~CReferencePtr(){
            if(m_ptr && (--m_ptr->m_nReferences) == 0)
                BB_DELETE(m_ptr);};

        inline T* operator->() {return m_ptr;};
        inline const T* operator->() const {return m_ptr;};

        inline operator bool() const {return m_ptr != NULL;};

        inline const T* GetConstPtr() const {return m_ptr;};
        inline T* GetPtr() const {return m_ptr;};

        //!Operateur de conversion de type.
        /*!
            \brief Cet operateur permet de faire des convertions mere->fille ou fille->mere (utilisation du cast).
        */
        template<typename newType>
        inline operator CReferencePtr<newType>() const{
            return CReferencePtr<newType>(static_cast<newType*>(m_ptr));};
};

#endif // !defined(REFERENCECOUNTED_H)
