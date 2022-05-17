#if !defined(CMEMORYCONTROLLER_H)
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
#define CMEMORYCONTROLLER_H

#pragma once

#include <cstdlib>
#include <iostream>

#include "MemoryChunk.h"
#include "../Thread/Mutex.h"


/*!\brief Une classe pour la gestion de liste de chunk de memoire.*/
class CListMemoryChunk : public CMemoryChunk
{
//Les variables internes
protected:
    CListMemoryChunk *m_pNextChunk;             /*!<L'adresse du prochain bloc de memoire.*/
    CListMemoryChunk *m_pPrevChunk;             /*!<L'adresse du bloc de memoire precedent.*/

//Les fonctions internes
protected:
    //!Protection du constructeur avec initialisation.
    CListMemoryChunk(const CListMemoryChunk& chunk) {};

    //!Protection de l'operateur de recopie
    CListMemoryChunk& operator=(const CListMemoryChunk& chunk) {
        return *this;};

//Les fonctions publiques
public:
    //!Le constructeur.
    /*!
       \brief La taille par defaut d'un bloc de memoire est 0.
    */
    CListMemoryChunk() : CMemoryChunk() {
        //La liste de chunk
        m_pNextChunk = NULL;
        m_pPrevChunk = NULL;};

    //!Le constructeur avec initialisation.
    /*!
      \param size La taille du bloc memoire.
    */
    CListMemoryChunk(const unsigned int size)  : CMemoryChunk(size) {
        //La liste de chunk
        m_pNextChunk = NULL;
        m_pPrevChunk = NULL;};

    //!Le destructeur.
    ~CListMemoryChunk() {};

        //!Fonction pour obtenir le suivant.
    inline CListMemoryChunk* GetNext() const
    {
        return m_pNextChunk;
    };

    //!Fonction pour fixer le suivant.
    inline void SetNext(CListMemoryChunk* pnext)
    {
        m_pNextChunk = pnext;
    };

    //!Fonction pour obtenir le precedent.
    inline CListMemoryChunk* GetPrev() const
    {
        return m_pPrevChunk;
    };

    //!Fonction pour fixer le precedent.
    inline void SetPrev(CListMemoryChunk* pprev)
    {
        m_pPrevChunk = pprev;
    };

    //!Fonction pour fixer le suivant et le precedent.
    inline void SetNextPrev(CListMemoryChunk* pnext, CListMemoryChunk* pprev)
    {
        m_pNextChunk = pnext;
        m_pPrevChunk = pprev;
    };

    //!Fonction pour savoir si c'est le permier noeud.
    inline bool IsFirst()
    {
        return (m_pPrevChunk ? false : true);
    };

    //!Fonction pour savoir si c'est le dernier noeud.
    inline bool IsLast()
    {
        return (m_pNextChunk ? false : true);
    };

};


/*!\brief Une classe pour gere la memoire d'un programme. Cette classe fonctionne comme une memoire virtuelle utilisee par un programme. Des blocs de memoires
sont allouees puis gerer pour les allocations d'un programme. Le premier bloc de memoire est toujours privilegie pour les allocations.*/
class CMemoryController
{
//Les variables internes
protected:
    CListMemoryChunk *m_pHeadChunk;             /*!<Le 1er bloc de memoire.*/
    CListMemoryChunk *m_pLastChunk;             /*!<Le dernier bloc de memoire.*/
    size_t m_NumberChunk;                       /*!<Le nombre de bloc memoire.*/
    size_t m_DefaultChunkSize;                  /*!<La taille par defaut d'un bloc memoire.*/
    size_t m_FullSize;                          /*!<La taille totale allouee.*/

    CMutex m_Mutex;                             /*!<Le mutex pour la gestion du multithreading.*/

//Les fonctions internes
protected:
    //!Fonction pour ajouter au debut de la liste un nouveau bloc memoire.
    /*!
       \param size La taille du nouveau bloc memoire.
    */
    bool AddFirstChunk(const size_t size);

    //!Fonction pour ajouter un bloc memoire a la fin.
    /*!
       \param size La taille du nouveau bloc memoire.
    */
    bool AddLastChunk(const size_t size);

    //!Fonction pour calculer la taille d'un nouveau bloc de memoire.
    /*!
      \param size La taille necessaire pour le nouveau bloc memoire.
     */
    size_t SizeOfNewChunk(const size_t size);

    //!Fonction pour supprimer le bloc memoire du debut.
    void DeleteFirstChunk();

    //!Fonction pour supprimer tous les blocs memoires.
    void DeleteAllChunk();

    //!Fonction pour supprimer un bloc de memoire.
    /*!
     \param pChunk Le pointeur sur le bloc a supprimer.
    */
    void DeleteChunk(CListMemoryChunk *pChunk);

//Les fonctions publiques
public:
    //!Constructeur.
    CMemoryController();

    //!Destructeur.
    ~CMemoryController();

    //!Fonction pour allouer de la memoire dans le bloc.
    /*!
       \param size La taille de la memoire a allouer.
       \param type Le type d'allocation (0: best fit, 1: worst fit, other: first fit)
       \return Le pointeur sur la zone memoire allouee. Cette fonction retourne NULL, si l'allocation n'est pas possible.
    */
#ifdef USE_MEMORY_FULL_LOG
    void* Allocate(const size_t size, const char* sourceFile=NULL, const char* sourceFunc=NULL, const unsigned int sourceLine=0);
#else
    void* Allocate(const size_t size);
#endif //USE_MEMORY_FULL_LOG

    //!Fonction pour desallouer de la memoire dans le bloc.
    /*!
       \brief Cette fonction suppose que l'adresse memoire a desallouer est bonne.
       \param add L'adress du bloc a desallouer.
    */
#ifdef USE_MEMORY_FULL_LOG
    void Free(void* add, const char* sourceFile="NULL", const char* sourceFunc="NULL", const unsigned int sourceLine=0);
#else
    void Free(void* add);
#endif //USE_MEMORY_FULL_LOG

    //!Operateur <<
    /*!
       \brief Cette operateur imprime le bloc
       \param o La sortie d'impression (ecran ou fichier)
       \param Source Le bloc a imprimer
       \return L'impression
    */
    friend std::ostream & operator<<(std::ostream & o, /*const*/ CMemoryController& Source)
    {
        Source.LockMutex();
        const CListMemoryChunk *pChunk = Source.m_pHeadChunk;
        size_t num=0;
        while(pChunk != NULL)
        {
            o << "CChunkController : " << num;
            o << "\n****************\n";
            o << (*pChunk);
            o << "\n****************\n";
            pChunk = pChunk->GetNext();
            num++;
        }
        Source.UnLockMutex();
        return o;
    };

    //!Fonction pour ecrire dans un fichier l'etat de la gestion memoire
    void WriteToFile(FILE* stream);

    //!Fonction pour fixer la taille par defaut d'un bloc de memoire.
    /*!
      \param size La taille par defaut a fixer. Cette taille ne peut pas etre inferieure a
      la taille CMEMORYCHUNK_LOW_DEFAULT_SIZE.
    */
    void SetDefaultSizeOfChunk(size_t size);

    //!Fonction pour connaitre la taille maximale allouable dans l'ensemble des chunk.
    /*!
          \return La taille maximale allouable.
    */
    size_t GetSizeMaxFree();

    //!Fonction pour ajouter un chunk de memoire dans le gestionnaire.
    /*!
      \param size La taille du bloc a ajouter. Cette taille ne peut pas etre inferieur a la taille
      definie par la fonction SetDefaultSizeOfChunk.
    */
    bool AddChunk(size_t size);

    //!Fonction pour supprimer les chunk vide.
    void DeleteEmptyChunk();

    //!Fonction pour bloquer le mutex.
    inline void LockMutex()
    {
        m_Mutex.Lock();
    };

    //!Fonction pour debloquer le mutex.
    inline void UnLockMutex()
    {
        m_Mutex.UnLock();
    };

    //!Fonction pour fixer le type d'allocation.
    /*!
         \param type Le type d'allocation (0: best fit, 1: worst fit, other: first fit)
    */
    void SetTypeAllocation(char type);
};

#endif //CMEMORYCONTROLLER_H
