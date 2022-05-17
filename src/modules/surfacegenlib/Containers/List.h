#if !defined(CLIST_H)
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
#define CLIST_H

#pragma once

#include <iostream>

#include "SizeND.h"
#include "../Memory/MemoryChunk.h"
#include "../Memory/MemoryController.h"
#include "../Memory/MemoryManager.h"

//!Un noeud elementaire d'une liste double chainee.
class CListNodeBase
{
//Variables internes
protected:
    CListNodeBase *m_pNextNode; /*!<Le pointeur sur le noeud suivant.*/
    CListNodeBase *m_pPrevNode; /*!<Le pointeur sur le noeud precedent.*/

//Les fonctions internes
protected:

//Les fonction publiques.
public:
    //!Le constructeur.
    CListNodeBase() : m_pNextNode(NULL), m_pPrevNode(NULL)
    {
    };

    //!Le constructeur avec initialisation.
    /*!
        \param pnext Le pointeur sur le prochain noeud.
        \param pprev Le pointeur sur le precedent noeud.
    */
    CListNodeBase(CListNodeBase* pnext, CListNodeBase* pprev)
    {
        m_pNextNode = pnext;
        m_pPrevNode = pprev;
    };

    //!Le destructeur.
    virtual ~CListNodeBase() {};

    //!Fonction pour obtenir le suivant.
    inline CListNodeBase* GetNext() const
    {
        return m_pNextNode;
    };

    //!Fonction pour obtenir le precedent.
    inline CListNodeBase* GetPrev() const
    {
        return m_pPrevNode;
    };

    //!Fonction pour fixer le suivant.
    inline void SetNext(CListNodeBase* pnext)
    {
        m_pNextNode = pnext;
    };

    //!Fonction pour fixer le precedent.
    inline void SetPrev(CListNodeBase* pprev)
    {
        m_pPrevNode = pprev;
    };
};

//!Un noeud contenant un element pour une liste double chainee.
template <typename T>
class CListNode : public CListNodeBase
{
//Variables internes.
public:
    T m_Data;   /*!<La donnee du noeud.*/

//Fonctions externes.
public:
    //!Constructeur.
    CListNode() : CListNodeBase() {};

    //!Constructeur avec initialisation.
    CListNode(CListNodeBase* pnext, CListNodeBase* pprev,
              const T& data) : CListNodeBase(pnext,pprev)
    {
        m_Data = data;
    };

    //!Destructeur.
    virtual ~CListNode() {};

    //!Fonction pour obtenir la donnee.
    inline T GetData() const
    {
        return m_Data;
    };

    //!Fonction pour fixer la donnee.
    inline void SetData(const T& data)
    {
        m_Data = data;
    };
};

//!Un iterateur sur la liste.
template <typename T>
class CListIterator
{
//Variables internes.
protected:
    CListNodeBase* m_p; /*!<Le pointeur sur le noeud.*/

//Fonctions publiques.
public:
    //!Constructeur.
    CListIterator()
    {
        m_p=NULL;
    };

    //!Constructeur avec initialisation.
    CListIterator(CListNodeBase* p)
    {
        m_p = p;
    };

    //!Destructeur.
    virtual ~CListIterator() {};

    //!Operateur d'accession.
    inline T& operator*() const
    {
        return static_cast<CListNode<T>*>(m_p)->m_Data;
    };

    //!Operateur d'accession.
    inline T* operator->() const
    {
        return &static_cast<CListNode<T>*>(m_p)->m_Data;
    };

    //!Operateur d'incrementation.
    inline CListIterator<T>& operator++()
    {
        m_p = m_p->GetNext();
        return *this;
    };

    //!Operateur d'incrementation.
    inline CListIterator<T> operator++(int)
    {
        CListIterator<T> pnext = *this;
        m_p = m_p->GetNext();
        return pnext;
    };

    //!Operateur de decrementation.
    inline CListIterator<T>& operator--()
    {
        m_p = m_p->GetPrev();
        return *this;
    };

    //!Operateur de decrementation.
    inline CListIterator<T> operator--(int)
    {
        CListIterator<T> pprev = *this;
        m_p = m_p->GetPrev();
        return pprev;
    };

    //!Operateur d'egalite.
    inline bool operator==(const CListIterator<T>& p) const
    {
        return m_p==p.m_p;
    };

    //!operateur de difference.
    inline bool operator!=(const CListIterator<T>& p) const
    {
        return m_p!=p.m_p;
    };

    //!Fonction pour obtenir le noeud.
    inline CListNodeBase* GetNode() const
    {
        return m_p;
    };
};

//!Un iterateur const sur la liste.
template <typename T>
class CListConstIterator
{
//Variables internes.
protected:
    const CListNodeBase* m_p; /*!<Le pointeur sur le noeud.*/

//Fonctions publiques.
public:
    //!Constructeur.
    CListConstIterator()
    {
        m_p=NULL;
    };

    //!Constructeur avec initialisation.
    CListConstIterator(const CListNodeBase* p)
    {
        m_p = p;
    };

    //!Constructeur avec initialisation.
    CListConstIterator(const CListIterator<T>& it)
    {
        m_p=it.GetNode();
    };

    //!Destructeur.
    virtual ~CListConstIterator() {};

    //!Operateur d'accession.
    inline const T& operator*() const
    {
        return static_cast<const CListNode<T>*>(m_p)->m_Data;
    };

    //!Operateur d'accession.
    inline const T* operator->() const
    {
        return &static_cast<const CListNode<T>*>(m_p)->m_Data;
    };

    //!Operateur d'incrementation.
    inline CListConstIterator<T>& operator++()
    {
        m_p = m_p->GetNext();
        return *this;
    };

    //!Operateur d'incrementation.
    inline CListConstIterator<T> operator++(int)
    {
        CListConstIterator<T> pnext = *this;
        m_p = m_p->GetNext();
        return pnext;
    };

    //!Operateur de decrementation.
    inline CListConstIterator<T>& operator--()
    {
        m_p = m_p->GetPrev();
        return *this;
    };

    //!Operateur de decrementation.
    inline CListConstIterator<T> operator--(int)
    {
        CListConstIterator<T> pprev = *this;
        m_p = m_p->GetPrev();
        return pprev;
    };

    //!Operateur d'egalite.
    inline bool operator==(const CListConstIterator<T>& p) const
    {
        return m_p==p.m_p;
    };

    //!operateur de difference.
    inline bool operator!=(const CListConstIterator<T>& p) const
    {
        return m_p!=p.m_p;
    };

    //!Fonction pour obtenir le noeud.
    inline const CListNodeBase* GetNode() const
    {
        return m_p;
    };
};

//!\brief Une classe pour gerer une liste.
template <typename T>
class CList
{
//Variables internes
protected:
    CListNodeBase m_pList;  /*!<Le pointeur sur la liste (base pour |avant|apres|).*/
    CSize1D m_Size;         /*!<La taille de la liste.*/

//Fonctions internes.
protected:
    void InitList()
    {
        m_pList.SetNext(&m_pList);
        m_pList.SetPrev(&m_pList);
        m_Size = 0;
    };

//Fonctions publics
public:
    //!Le constructeur.
    CList()
    {
        InitList();
    };

    //!Le constructeur avec initialisation.
    CList(const CList<T>& list)
    {
        InitList();
        CListConstIterator<T> listfirst=list.GetFirstNode();
        CListConstIterator<T> listlast=list.GetLastNode();
        while(listfirst!=listlast)
        {
            this->AddLast(*listfirst);
            ++listfirst;
        }
    };

    //!Le constructeur avec initialisation.
    CList(const T& data)
    {
        InitList();
        AddFirst(data);
    };

    //!Le constructeur avec initilisation.
    explicit CList(const CSize1D& size)
    {
        InitList();
        size_t stmp=size;
        while(stmp--)
            AddFirst(T(0));
    };

    //!Le destructeur.
    virtual ~CList()
    {
        DeleteAll();
    };

    //!Fonction pour ajouter un element au debut.
    inline void AddFirst(const T& data)
    {
        CListNode<T>* pFirst = BB_NEW CListNode<T>(m_pList.GetNext(),&m_pList,data);
        (m_pList.GetNext())->SetPrev(pFirst);
        m_pList.SetNext(pFirst);
        ++m_Size;
    };

    //!Fonction pour ajouter un element a la fin.
    inline void AddLast(const T& data)
    {
        CListNode<T>* pLast = BB_NEW CListNode<T>(&m_pList,m_pList.GetPrev(),data);
        (m_pList.GetPrev())->SetNext(pLast);
        m_pList.SetPrev(pLast);
        ++m_Size;
    };

    //!Fonction pour ajouter un element a une position.
    inline void AddPos(const T& data, size_t pos)
    {
        BB_ASSERT(pos<m_Size);
        CListIterator<T> thisfirst=this->GetFirstNode();
        while(pos--)
            thisfirst++;
        CListNodeBase *pnode = thisfirst.GetNode();
        //BB_ASSERT(pnode!=&m_pList);//Cas de la modification de m_pList!!!
        CListNode<T>* padd = BB_NEW CListNode<T>(pnode,pnode->GetPrev(),data);
        (pnode->GetPrev())->SetNext(padd);
        pnode->SetPrev(padd);
        ++m_Size;
    };

    //!Fonction pour ajouter un element range dans la liste.
    /*!
        \brief Cette fonction considere que la liste est deja rangee.
    */
    inline void AddSortUp(const T& data)
    {
        CListIterator<T> listfirst=this->GetFirstNode();
        CListIterator<T> listlast=this->GetLastNode();
        while(listfirst!=listlast && (*listfirst)<data)
            listfirst++;
        CListNodeBase *pnode = listfirst.GetNode();
        CListNode<T>* padd = BB_NEW CListNode<T>(pnode,pnode->GetPrev(),data);
        (pnode->GetPrev())->SetNext(padd);
        pnode->SetPrev(padd);
        ++m_Size;
    };

    //!Fonction pour ajouter un element range dans la liste.
    /*!
        \brief Cette fonction considere qua la liste est deja rangee.
    */
    inline void AddSortDown(const T& data)
    {
        CListIterator<T> listfirst=this->GetFirstNode();
        CListIterator<T> listlast=this->GetLastNode();
        while(listfirst!=listlast && (*listfirst)>data)
            listfirst++;
        CListNodeBase *pnode = listfirst.GetNode();
        CListNode<T>* padd = BB_NEW CListNode<T>(pnode,pnode->GetPrev(),data);
        (pnode->GetPrev())->SetNext(padd);
        pnode->SetPrev(padd);
        ++m_Size;
    };

    //!Fonction pour supprimer un element au debut.
    inline void DeleteFirst()
    {
        BB_ASSERT(m_Size[0]!=0);
        CListNodeBase* pdelete=m_pList.GetNext();
        m_pList.SetNext(pdelete->GetNext());
        (pdelete->GetNext())->SetPrev(&m_pList);
        BB_DELETE pdelete;
        --m_Size;
    };

    //!Fonction pour supprimer un element a la fin.
    inline void DeleteLast()
    {
        BB_ASSERT(m_Size[0]!=0);
        CListNodeBase* pdelete=m_pList.GetPrev();
        m_pList.SetPrev(pdelete->GetPrev());
        (pdelete->GetPrev())->SetNext(&m_pList);
        BB_DELETE pdelete;
        --m_Size;
    };

    //!Fonction pour supprimer un element a une position.
    inline void DeletePos(size_t pos)
    {
        BB_ASSERT(pos<m_Size);
        CListIterator<T> thisfirst=this->GetFirstNode();
        while(pos--)
            thisfirst++;
        CListNodeBase *pnode = thisfirst.GetNode();
        //BB_ASSERT(pnode!=&m_pList);//Cas de la modification de m_pList!!!
        (pnode->GetPrev())->SetNext(pnode->GetNext());
        (pnode->GetNext())->SetPrev(pnode->GetPrev());
        BB_DELETE pnode;
        --m_Size;
    };

    //!Fonction pour supprimer un element defini par un pointeur.
    inline void Delete(CListIterator<T>& it)
    {
        BB_ASSERT(it!=NULL);
        CListNodeBase *pnode = it.GetNode();
        (pnode->GetPrev())->SetNext(pnode->GetNext());
        (pnode->GetNext())->SetPrev(pnode->GetPrev());
        BB_DELETE pnode;
        --m_Size;
    };

    //!Fonction pour supprimer tous les elements.
    inline void DeleteAll()
    {
        CListNodeBase* pnode=m_pList.GetNext();
        CListNodeBase* pnextnode=pnode->GetNext();
        while(pnode!=&m_pList)
        {
            BB_DELETE pnode;
            pnode=pnextnode;
            pnextnode=pnode->GetNext();
        }
        InitList();
    };

    //!Fonction pour obtenir un iterateur sur le premier element.
    inline CListIterator<T> GetFirstNode()
    {
        return this->m_pList.GetNext();
    };

    //!Fonction pour obtenir un iterateur const sur le premier element.
    inline CListConstIterator<T> GetFirstNode() const
    {
        return this->m_pList.GetNext();
    };

    //!Fonction pour obtenir un iterateur sur le dernier element.
    inline CListIterator<T> GetLastNode()
    {
        return &(this->m_pList);
    };

    //!Fonction pour obtenir un iterateur const sur le dernier element.
    inline CListConstIterator<T> GetLastNode() const
    {
        return &(this->m_pList);
    };

    //!Operateur <<
    /*!
        \brief Cette operateur imprime la liste
        \param o La sortie d'impression (ecran ou fichier)
        \param Source La liste a imprimer
        \return L'impression
    */
    friend std::ostream& operator << (std::ostream& o, const CList<T>& Source)
    {
        if(size_t(Source.m_Size)==0)
            return o;
        CListConstIterator<T> it=Source.GetFirstNode();

        while(it!=Source.GetLastNode())
        {
            o << (*it) << "\n";
            ++it;
        }
        return o;
    };

    //!Operateur de recopie.
    CList<T>& operator=(const CList<T>& list)
    {
        if(this == &list)
            return *this;
        //Recopie des cases deja allouees
        CListIterator<T> thisfirst = this->GetFirstNode();
        CListIterator<T> thislast = this->GetLastNode();
        CListConstIterator<T> listfirst = list.GetFirstNode();
        CListConstIterator<T> listlast = list.GetLastNode();
        while(thisfirst!=thislast && listfirst!=listlast)
            (*thisfirst++) = (*listfirst++);
        //Deux cas : (this pas assez grand, this trop grand)
        if(thisfirst==thislast)
            while(listfirst!=listlast)
            {
                AddLast(*listfirst);
                ++listfirst;
            }
        else
            while(thisfirst!=thislast)
            {
                ++thisfirst;
                DeleteLast();
            }
        return *this;
    };

    //!Fonction pour connaitre la taille de la liste.
    inline CSize1D GetSize()
    {
        return m_Size;
    };

    //!Operateur []
    inline T& operator[](size_t c)
    {
        BB_ASSERT(c<m_Size); //Verification obligatoire (pas de continue)
        CListIterator<T> thisfirst = GetFirstNode();
        while(c--)
            thisfirst++;
        return (*thisfirst);
    };

    //!Operateur []
    inline T& operator[](int c)
    {
        BB_ASSERT(size_t(c)<m_Size); //Verification obligatoire (pas de continue)
        CListIterator<T> thisfirst = GetFirstNode();
        while(c--)
            thisfirst++;
        return (*thisfirst);
    };

    //!Operateur []
    inline T operator[](size_t c) const
    {
        BB_ASSERT(c<m_Size); //Verification obligatoire (pas de continue)
        CListIterator<T> thisfirst = GetFirstNode();
        while(c--)
            thisfirst++;
        return (*thisfirst);
    };

    //!Operateur []
    inline T operator[](int c) const
    {
        BB_ASSERT(size_t(c)<m_Size); //Verification obligatoire (pas de continue)
        CListIterator<T> thisfirst = GetFirstNode();
        while(c--)
            thisfirst++;
        return (*thisfirst);
    };

    //!Fonction pour avoir la valeur du premier noeud.
    inline T GetFirst() const
    {
        return (*GetFirstNode());
    };

    //!Fonction pour avoir la valeur du dernier noeud.
    inline T GetLast() const
    {
        return (*(--GetLastNode()));
    };

    //!Fonction pour avoir la valeur a une position.
    inline T GetPos(size_t pos)
    {
        BB_ASSERT_CONTINUE(pos<m_Size);
        CListIterator<T> thisfirst=this->GetFirstNode();
        while(pos--)
            thisfirst++;
        BB_ASSERT(thisfirst.GetNode()!=&m_pList);//Cas de m_pList!!!
        return (*thisfirst);
    };

    //!Fonction pour deplacer une valeur au debut et retourne la valeur suivante.
    inline CListIterator<T> SpliceFirst(CListIterator<T>& it)
    {
        //Deplace les valeurs suivantes sur l'iterateur
        CListNodeBase *pnode = it.GetNode();
        (pnode->GetPrev())->SetNext(pnode->GetNext());
        (pnode->GetNext())->SetPrev(pnode->GetPrev());
        //Place le noeud de l'iterateur au debut
        CListIterator<T> moved=++it;
        pnode->SetNext(m_pList.GetNext());
        pnode->SetPrev(&m_pList);
        (m_pList.GetNext())->SetPrev(pnode);
        m_pList.SetNext(pnode);
        return moved;
    };
};

///Les definitions
typedef CList<bool> Clistb;
typedef CList<int> CListi;
typedef CList<unsigned int> CListui;
typedef CList<char> CListc;
typedef CList<unsigned char> Clistuc;
typedef CList<float> CListf;
typedef CList<double> CListd;

typedef CListIterator<bool> CListIteratorb;
typedef CListIterator<int> CListIteratori;
typedef CListIterator<unsigned int> CListIteratorui;
typedef CListIterator<char> CListIteratorc;
typedef CListIterator<unsigned char> CListIteratoruc;
typedef CListIterator<float> CListIteratorf;
typedef CListIterator<double> CListIteratord;

typedef CListConstIterator<bool> CListConstIteratorb;
typedef CListConstIterator<int> CListConstIteratori;
typedef CListConstIterator<unsigned int> CListConstIteratorui;
typedef CListConstIterator<char> CListConstIteratorc;
typedef CListConstIterator<unsigned char> CListConstIteratoruc;
typedef CListConstIterator<float> CListConstIteratorf;
typedef CListConstIterator<double> CListConstIteratord;
#endif // !defined(CLIST_H)
