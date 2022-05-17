#include <stdio.h>
#include <iostream>

#include "../Definition.h"
#include "MemoryController.h"

/****************************************
FONTION PROTECTED
****************************************/

//!Fonction pour ajouter au debut de la liste un nouveau bloc memoire.
/*!
  \param size La taille du nouveau bloc memoire.
*/
bool CMemoryController::AddFirstChunk(const size_t size)
{
    size_t sizeofchunk = this->SizeOfNewChunk(size);
    if(!m_pHeadChunk)
    {
        //Creation d'un bloc de memoire (utilise malloc pour ne pas etre incompatible avec MemoryManager)
        m_pHeadChunk = (CListMemoryChunk*)malloc(sizeof(CListMemoryChunk));
        if(!m_pHeadChunk)
            return false;
        new (m_pHeadChunk) CListMemoryChunk;
        m_pHeadChunk->AllocateChunk(sizeofchunk);
        m_pLastChunk = m_pHeadChunk;
        m_pLastChunk = m_pHeadChunk;
    }
    else
    {
        CListMemoryChunk* pFirst = m_pHeadChunk;
        m_pHeadChunk = (CListMemoryChunk*)malloc(sizeof(CListMemoryChunk));
        if(!m_pHeadChunk)
            return false;
        new (m_pHeadChunk) CListMemoryChunk;
        m_pHeadChunk->AllocateChunk(sizeofchunk);
        m_pLastChunk = m_pHeadChunk;
        pFirst->SetPrev(m_pHeadChunk);
    }
    m_NumberChunk++;
    m_FullSize += sizeofchunk;
    return true;
}

//!Fonction pour ajouter un bloc memoire a la fin.
/*!
  \param size La taille du nouveau bloc memoire.
*/
bool CMemoryController::AddLastChunk(const size_t size)
{
    if(!m_pHeadChunk)
    {
        return AddFirstChunk(size);
    }
    size_t sizeofchunk = this->SizeOfNewChunk(size);
    CListMemoryChunk* pLast = m_pLastChunk;
    m_pLastChunk = (CListMemoryChunk*)malloc(sizeof(CListMemoryChunk));
    if(!m_pLastChunk)
        return false;
    new (m_pLastChunk) CListMemoryChunk;
    m_pLastChunk->AllocateChunk(sizeofchunk);
    pLast->SetNext(m_pLastChunk);
    m_pLastChunk->SetPrev(pLast);
    m_NumberChunk++;
    m_FullSize += sizeofchunk;
    return true;
}

//!Fonction pour calculer la taille d'un nouveau bloc de memoire.
/*!
\param size La taille necessaire pour le nouveau bloc memoire.
*/
size_t CMemoryController::SizeOfNewChunk(const size_t size)
{
    size_t sizeofchunk;
    if(size < m_DefaultChunkSize)
        sizeofchunk = m_DefaultChunkSize;
    else
        sizeofchunk = size;

    //Verification du cas : m_DefaultChunkSize < size < sizeofchunk+sizeof(SMemoryChunk)
    if(size != sizeofchunk && size+sizeof(SMemoryChunk) > sizeofchunk)
        sizeofchunk += sizeof(SMemoryChunk)+1;

    //Verification de la taille
#ifdef WIN64
///PAS DE LIMITATION EN 64bits
#else
    if(sizeofchunk+m_FullSize > CMEMORYCHUNK_MAX_WIN32_DEFAULT_SIZE)
    {
        sizeofchunk = CMEMORYCHUNK_MAX_WIN32_DEFAULT_SIZE-m_FullSize;
        if(int(sizeofchunk)<=0)
            return false;
    }
 #endif //WIN64

    return sizeofchunk;
}

//!Fonction pour supprimer le bloc memoire du debut.
void CMemoryController::DeleteFirstChunk()
{
    if(!m_pHeadChunk)
    {
        return;
    }
    else
    {
        CListMemoryChunk* pFirst = m_pHeadChunk;
        m_pHeadChunk = pFirst->GetNext();
        if(!pFirst->IsLast())
            m_pHeadChunk->SetPrev(NULL);
        else
            m_pLastChunk=NULL;
        m_FullSize -= pFirst->GetSize();
        pFirst->~CListMemoryChunk();
        free(pFirst);
        pFirst=NULL;
    }
    m_NumberChunk--;
}

//!Fonction pour supprimer tous les elements.
void CMemoryController::DeleteAllChunk()
{
    if(!m_NumberChunk)
        return;
    do
    {
        DeleteFirstChunk();
    }
    while(m_pHeadChunk);
}

//!Fonction pour supprimer un bloc de memoire.
/*!
\param pChunk Le pointeur sur le bloc a supprimer.
*/
void CMemoryController::DeleteChunk(CListMemoryChunk *pChunk)
{
    if(!pChunk)
        return;
    else
    {
        if(pChunk->GetPrev())
            (pChunk->GetPrev())->SetNext(pChunk->GetNext());
        if(pChunk->GetNext())
            (pChunk->GetNext())->SetPrev(pChunk->GetPrev());

        m_FullSize -= pChunk->GetSize();
        if(pChunk==m_pHeadChunk)
            m_pHeadChunk=m_pHeadChunk->GetNext();
        if(pChunk==m_pLastChunk)
            m_pLastChunk=m_pLastChunk->GetPrev();
        delete pChunk;
        m_NumberChunk--;
    }
}
/****************************************
FONTION PUBLIC
****************************************/
//!Constructeur.
CMemoryController::CMemoryController() :  m_Mutex()
{
    m_Mutex.Lock();
    m_pHeadChunk = NULL;
    m_NumberChunk = 0;
    m_DefaultChunkSize = CMEMORYCHUNK_128Ko_DEFAULT_SIZE;
    m_FullSize = 0;
    m_Mutex.UnLock();
}

//!Destructeur.
CMemoryController::~CMemoryController()
{
    DeleteAllChunk();
//Les ChunkManager se desallouent tout seul...
}

//!Fonction pour allouer de la memoire dans le bloc.
/*!
 \param size La taille de la memoire a allouer.
 \return Le pointeur sur la zone memoire allouee. Cette fonction retourne NULL, si l'allocation n'est pas possible.
*/
#ifdef USE_MEMORY_FULL_LOG
void* CMemoryController::Allocate(const size_t size, const char* sourceFile, const char* sourceFunc, const unsigned int sourceLine)
#else
void* CMemoryController::Allocate(const size_t size)
#endif //USE_MEMORY_FULL_LOG
{
    m_Mutex.Lock();
    //cherche un bloc memoire a la bonne taille
    CListMemoryChunk *pChunk = m_pHeadChunk;
    while(pChunk)
    {
        //Deux cas pour pouvoir faire l'allocation dans ce chunk
        // 1: la taille libre est superieure a (la taille a allouer + la taille d'un SMemoryChunk)
        // 2: la taille libre est egale a la taille a allouer
        if(pChunk->GetSizeMaxFree()>(size+sizeof(SMemoryChunk)) || pChunk->GetSizeMaxFree()==size)
        {
            void *p;
#ifdef USE_MEMORY_FULL_LOG
            p = pChunk->Allocate(size,sourceFile,sourceFunc,sourceLine);
#else
            p = pChunk->Allocate(size);
#endif //USE_MEMORY_FULL_LOG
            m_Mutex.UnLock();
            return p;
        }
        pChunk = pChunk->GetNext();
    }
//On a pas trouve de bloc memoire assez grand -> on en cree un a la bonne taille
    if(!this->AddLastChunk(size))
    {
        m_Mutex.UnLock();
        return NULL;
    }
    void *p;
#ifdef USE_MEMORY_FULL_LOG
    p = m_pLastChunk->Allocate(size,sourceFile,sourceFunc,sourceLine);
#else
    p = m_pLastChunk->Allocate(size);
#endif //USE_MEMORY_FULL_LOG
    m_Mutex.UnLock();
    return p;
}

//!Fonction pour desallouer de la memoire dans le bloc.
/*!
 \brief Cette fonction suppose que l'adresse memoire a desallouer est bonne.
 \param add L'adress du bloc a desallouer.
*/
#ifdef USE_MEMORY_FULL_LOG
void CMemoryController::Free(void* add, const char* sourceFile, const char* sourceFunc, const unsigned int sourceLine)
#else
void CMemoryController::Free(void* add)
#endif //USE_MEMORY_FULL_LOG
{
    m_Mutex.Lock();
//cherche le bon bloc
    CListMemoryChunk *pChunk = m_pHeadChunk;
    while(pChunk)
    {
        if(pChunk->IsInChunk(add))
        {
#ifdef USE_MEMORY_FULL_LOG
            pChunk->Free(add,sourceFile,sourceFunc,sourceLine);
#else
            pChunk->Free(add);
#endif //USE_MEMORY_FULL_LOG
            m_Mutex.UnLock();
            return;
        }
        pChunk = pChunk->GetNext();
    }
    //C'est une erreur, normalement l'allocation doit deja etre faite!!!
    m_Mutex.UnLock();
}

//!Fonction pour fixer la taille par defaut d'un bloc de memoire.
void CMemoryController::SetDefaultSizeOfChunk(size_t size)
{
    m_Mutex.Lock();
    //On ne peut pas allouer moins de memoire que la taille d'une structure d'un chunk
    //Attention cette taille est relativement petite.
    if(size<CMEMORYCHUNK_128Ko_DEFAULT_SIZE)
        m_DefaultChunkSize = CMEMORYCHUNK_128Ko_DEFAULT_SIZE;
    else
        m_DefaultChunkSize = size;
    m_Mutex.UnLock();
}

//!Fonction pour connaitre la taille maximale allouable dans l'ensemble des chunk.
/*!
    \return La taille maximale allouable.
*/
size_t CMemoryController::GetSizeMaxFree()
{
    m_Mutex.Lock();
    CListMemoryChunk *pChunk = m_pHeadChunk;
    size_t maxFree=pChunk->GetSizeMaxFree();
    pChunk = pChunk->GetNext();
    while(pChunk)
    {
        maxFree = BBDef::Max(maxFree,pChunk->GetSizeMaxFree());
        pChunk = pChunk->GetNext();
    }
    m_Mutex.UnLock();
    return maxFree;
}

//!Fonction pour ecrire dans un fichier l'etat de la gestion memoire
void CMemoryController::WriteToFile(FILE* stream)
{
    m_Mutex.Lock();
    fprintf(stream,"State of Memory :\n\n");
    fprintf(stream,"\nNumber Chunk : %d\n", int(m_NumberChunk));
    fprintf(stream,"\n\n////////////////////////////////////");
    CListMemoryChunk *pChunk = m_pHeadChunk;
    size_t num=0;
    while(pChunk)
    {
        fprintf(stream,"\n\n////////////////////////////////////");
        fprintf(stream,"\nCChunkController (%d) :\n",int(num));
        pChunk->WriteToFile(stream);
        pChunk = pChunk->GetNext();
        num++;
    }
    m_Mutex.UnLock();
}

//!Fonction pour ajouter un chunk de memoire dans le gestionnaire.
/*!
\param size La taille du bloc a ajouter. Cette taille ne peut pas etre inferieur a la taille
de la structure SMemoryChunk*2.
*/
bool CMemoryController::AddChunk(size_t size)
{
    m_Mutex.Lock();
    bool be = this->AddLastChunk(size);
    m_Mutex.UnLock();
    return be;
}

//!Fonction pour supprimer les chunk vide.
void CMemoryController::DeleteEmptyChunk()
{
    m_Mutex.Lock();
    CListMemoryChunk *pChunk = m_pHeadChunk;
    while(pChunk)
    {
        if(pChunk->IsEmpty())
            this->DeleteChunk(pChunk);
        pChunk = pChunk->GetNext();
    }
    m_Mutex.UnLock();
}

//!Fonction pour fixer le type d'allocation.
/*!
     \param type Le type d'allocation (0: best fit, 1: worst fit, other: first fit)
*/
void CMemoryController::SetTypeAllocation(char type)
{
    m_Mutex.Lock();
    CListMemoryChunk *pChunk = m_pHeadChunk;
    while(pChunk)
    {
        pChunk->SetAllocationFunction(type);
        pChunk = pChunk->GetNext();
    }
    m_Mutex.UnLock();
}
