#include <stdio.h>
#include <string.h>

#include "../Definition.h"

#include "MemoryChunk.h"

#ifdef USE_MEMORY_FULL_LOG
//Définition du code pour un block non utilisé
static unsigned int UnusedMemoryBlock = 0x12345678;
#endif //USE_MEMORY_FULL_LOG

/****************************************
FONCTION PROTECTED
****************************************/
//!Fonction pour chercher le bloc de plus grande taille libre.
inline void CMemoryChunk::FindMaxFree()
{
    SMemoryChunk *pChunk = m_HeadFree;
    m_SizeMaxFree=0;
    while(pChunk)
    {
        m_SizeMaxFree = BBDef::Max<unsigned int>(m_SizeMaxFree,pChunk->m_SizeMem);
        pChunk = static_cast<SMemoryChunk*>(pChunk->m_pNextFree);
    }
}

//!Fonction pour supprimer de la liste des zones libres
inline void CMemoryChunk::RemoveToListFree(SMemoryChunk* pChunk)
{
    SMemoryChunk *pPrevFree, *pNextFree;
    pPrevFree = static_cast<SMemoryChunk*>(pChunk->m_pPrevFree);
    pNextFree = static_cast<SMemoryChunk*>(pChunk->m_pNextFree);

    if(pPrevFree)
        pPrevFree->m_pNextFree = pNextFree;
    else
        m_HeadFree = pNextFree;

    if(pNextFree)
        pNextFree->m_pPrevFree = pPrevFree;

    pChunk->m_pNextFree=0;
    pChunk->m_pPrevFree=0;
}

//!Fonction pour ajouter a la liste des zones libres
inline void CMemoryChunk::AddToListFree(SMemoryChunk* pChunk)
{
    if(!m_HeadFree)
    {
        m_HeadFree = pChunk;
    }
    else
    {
        SMemoryChunk* pTemp = m_HeadFree;
        m_HeadFree = pChunk;
        pChunk->m_pNextFree = pTemp;
        pTemp->m_pPrevFree = pChunk;
    }
}

//!Fonction pour obtenir le nombre de blocs non libre.
inline unsigned int CMemoryChunk::GetNumberUnfree()
{
    unsigned int unfree=0;
    SMemoryChunk *pChunk = m_HeadChunk;
    while(pChunk)
    {
        if(!pChunk->m_IsFree)
        {
            unfree++;
        }
        pChunk = static_cast<SMemoryChunk*>(pChunk->m_pNext/*Free*/);
    }
    return unfree;
}

//!Fonction pour chercher le bloc pour allouer (methode first_fit)
SMemoryChunk* CMemoryChunk::GetFirstFit(unsigned int size, unsigned int sizetoalloc)
{
    SMemoryChunk* pChunk = m_HeadFree;
    while(/*pChunk != NULL &&*/ pChunk->m_SizeMem!=size && pChunk->m_SizeMem<sizetoalloc)
        pChunk = static_cast<SMemoryChunk*>(pChunk->m_pNextFree);
    return pChunk;
}

//!Fonction pour chercher le bloc pour allouer (method best-fit)
SMemoryChunk* CMemoryChunk::GetBestFit(unsigned int size, unsigned int sizetoalloc)
{
//Si on ne trouve pas la taille exacte(size), nous sommes obliger de creer un bloc vide (sizetoalloc)
    SMemoryChunk* pChunk = m_HeadFree;
    SMemoryChunk* pChunkBest = NULL;
    unsigned int sizeactual=m_SizeMaxFree+1;
    while(pChunk && sizeactual!=size)
    {
        if(pChunk->m_SizeMem<sizeactual &&
                (pChunk->m_SizeMem>sizetoalloc || pChunk->m_SizeMem==size))
        {
            pChunkBest=pChunk;
            sizeactual=pChunk->m_SizeMem;
        }
        pChunk = static_cast<SMemoryChunk*>(pChunk->m_pNextFree);
    }
    return pChunkBest;
}

//!Fonction pour chercher le bloc pour allouer (method worst-fit)
SMemoryChunk* CMemoryChunk::GetWorstFit(unsigned int size, unsigned int sizetoalloc)
{
//Cherche simplement la taille la plus grande.
    SMemoryChunk *pChunk = m_HeadFree;
    while(pChunk && pChunk->m_SizeMem!=this->m_SizeMaxFree)
    {
        pChunk = static_cast<SMemoryChunk*>(pChunk->m_pNextFree);
    }
    return pChunk;
}

/****************************************
FONCTION PRUBLIC
****************************************/
//!Le constructeur.
/*!
 \brief La taille par defaut d'un bloc de memoire est 0.
*/
CMemoryChunk::CMemoryChunk()
{
//Cree le bloc de memoire
    m_pData = 0;
//Initialise le bloc de tete
    m_HeadChunk = 0;
#ifdef USE_MEMORY_FULL_LOG
    m_NumberAllocation = 0;
    m_NumberUnusedAllocation=0;
#endif //USE_MEMORY_FULL_LOG
//La liste des zones libres
    m_HeadFree = 0;
//Initialise le parametre de la classe
    m_Size = 0;
    m_SizeFullFree = 0;
    m_SizeMaxFree = 0;
    m_NumberBlock = 0;

//La fonction pour l'allocation
    m_pGetFit = &CMemoryChunk::GetFirstFit;
}

//!Le constructeur avec initialisation.
/*!
\param size La taille du bloc memoire.
*/
CMemoryChunk::CMemoryChunk(const unsigned int size)
{
//Si l'allocation est trop petite, c'est une erreur
    unsigned int sizeofchunk;
    if(size <= sizeof(SMemoryChunk))
        sizeofchunk = CMEMORYCHUNK_128Ko_DEFAULT_SIZE;
    else
        sizeofchunk = size;
//Fait l'allocation
    m_pData = 0;
    this->AllocateChunk(sizeofchunk);
//La fonction pour l'allocation
    m_pGetFit = &CMemoryChunk::GetFirstFit;
}

//!Le destructeur.
CMemoryChunk::~CMemoryChunk()
{
//On supprime juste la memoire allouee
    if(this->m_pData)
        free(m_pData);
}

//!Fonction pour initialiser le bloc de memoire.
/*!
 \param size La taille du bloc memoire.
*/
bool CMemoryChunk::AllocateChunk(const size_t size)
{
//Si deja de la memoire allouee, c'est une erreur
    if(m_pData)
        return false;

//Si l'allocation est trop petite, c'est une erreur
    if(size <= sizeof(SMemoryChunk))
        return false;
//Fait l'allocation
    m_pData = (char*)malloc(size+sizeof(SMemoryChunk));
//Initialise le bloc de tete
    m_HeadChunk = static_cast<SMemoryChunk*>(m_pData);
    m_HeadChunk->m_IsFree = true;
    m_HeadChunk->m_pNext = NULL;
    m_HeadChunk->m_pPrev = NULL;
    m_HeadChunk->m_pNextFree = NULL;
    m_HeadChunk->m_pPrevFree = NULL;
    m_HeadChunk->m_SizeMem = size;
#ifdef USE_MEMORY_FULL_LOG
    strcpy (m_HeadChunk->m_SourceFile, "NULL");
    strcpy (m_HeadChunk->m_SourceFunc, "NULL");
    m_HeadChunk->m_SourceLine = 0;
    m_HeadChunk->m_SourceType = false;
    m_HeadChunk->m_AllocationNumber = 0;

    m_NumberAllocation = 0;
    m_NumberUnusedAllocation=0;
#endif //USE_MEMORY_FULL_LOG
//La liste des zones libres
    m_HeadFree = m_HeadChunk;

//Initialise le parametre de la classe
    m_Size = size;
    m_SizeFullFree = size;
    m_SizeMaxFree = size;
    m_NumberBlock = 1;

    return true;
}

//!Fonction pour desallouer toute la memoire.
/*!
 \brief Cette fonction desalloue toute la memoire du bloc. Toutes les donnees sont perdues et
 aucun acces doit etre utilise sur la zone memoire qui n'est plus protege.
*/
void CMemoryChunk::DesallocateChunk()
{
    if(!m_pData)
        return;
//Remet a zero la tete du bloc memoire
    m_HeadChunk = 0;
//Desalloue le bloc de memoire
    free(m_pData);
    m_pData=0;
//Remet a zero la tete de libre
    m_HeadFree = 0;
//Initialise le parametre de la classe
    m_Size = 0;
    m_SizeFullFree = 0;
    m_SizeMaxFree = 0;
    m_NumberBlock = 0;
}

//!Fonction pour allouer de la memoire dans le bloc.
/*!
 \param size La taille de la memoire a allouer.
 \return Le pointeur sur la zone memoire allouee. Cette fonction retourne NULL, si l'allocation n'est pas possible.
*/
#ifdef USE_MEMORY_FULL_LOG
void* CMemoryChunk::Allocate(const unsigned int size, const char* sourceFile, const char* sourceFunc, const unsigned int sourceLine)
#else
void* CMemoryChunk::Allocate(const unsigned int size)
#endif //USE_MEMORY_FULL_LOG
{
//Le pointeur de sortie
    void *p=NULL;
//Calcule la taille a allouer
    size_t sizetoalloc = size+sizeof(SMemoryChunk);
//Si l'allocation n'est pas possible
    if(sizetoalloc >= m_SizeMaxFree) //Pas assez de place pour allouer
        if(size != m_SizeMaxFree)     //Cas ou le bloc max est = a la taille a allouer
            return p;
//Cherche un bloc libre de la bonne taille
    SMemoryChunk *pChunk;
    pChunk = (this->*m_pGetFit)(size,sizetoalloc);
//Le pointeur de sortie
    p=(char*)pChunk+sizeof(SMemoryChunk);
#ifdef USE_MEMORY_FULL_LOG
    if(sourceFile) strcpy(pChunk->m_SourceFile,sourceFile);
    else		      strcpy (pChunk->m_SourceFile, "??");
    if(sourceFunc) strcpy(pChunk->m_SourceFunc,sourceFunc);
    else           strcpy (pChunk->m_SourceFunc, "??");
    pChunk->m_SourceLine = sourceLine;
    pChunk->m_SourceType = true;
    pChunk->m_AllocationNumber = m_NumberAllocation+1;
#endif //USE_MEMORY_FULL_LOG
//Si le bloc fait la bonne taille
    if(pChunk->m_SizeMem == size)
    {
        pChunk->m_IsFree = false;
        //La liste des libres
        RemoveToListFree(pChunk);
        //Les parametres de la classe
        m_SizeFullFree -= size;
        if(m_SizeMaxFree == size)
            this->FindMaxFree();
    }
    else
    {
        SMemoryChunk *pChunkNext;
        //Gestion des blocs suivants
        if(!pChunk->m_pNext)
        {
            //L'adresse du suivant
            pChunk->m_pNext = (unsigned char*)p+size;
            //Le suivant
            pChunkNext = static_cast<SMemoryChunk*>(pChunk->m_pNext);
            pChunkNext->m_pNext = 0;
            pChunkNext->m_pPrev = pChunk;
            pChunkNext->m_IsFree = true;
            pChunkNext->m_SizeMem = pChunk->m_SizeMem-sizetoalloc;
            pChunkNext->m_pNextFree = 0;
            pChunkNext->m_pPrevFree = 0;
#ifdef USE_MEMORY_FULL_LOG
            strcpy (pChunkNext->m_SourceFile, "NULL");
            strcpy (pChunkNext->m_SourceFunc, "NULL");
            pChunkNext->m_SourceLine = 0;
            pChunkNext->m_SourceType = true;
            pChunkNext->m_AllocationNumber = m_NumberAllocation+1;
#endif //USE_MEMORY_FULL_LOG
        }
        else
        {
            //Le suivant 'ancien'
            pChunkNext = static_cast<SMemoryChunk*>(pChunk->m_pNext);
            //L'adresse du nouveau suivant
            pChunk->m_pNext = (unsigned char*)p+size;
            SMemoryChunk *pChunkFree = static_cast<SMemoryChunk*>(pChunk->m_pNext);
            pChunkFree->m_pNext = pChunkNext;
            pChunkFree->m_pPrev = pChunk;
            pChunkFree->m_IsFree = true;
            pChunkFree->m_SizeMem = pChunk->m_SizeMem-sizetoalloc;
            pChunkFree->m_pNextFree = NULL;
            pChunkFree->m_pPrevFree = NULL;
#ifdef USE_MEMORY_FULL_LOG
            strcpy (pChunkFree->m_SourceFile, "NULL");
            strcpy (pChunkFree->m_SourceFunc, "NULL");
            pChunkFree->m_SourceLine = 0;
            pChunkFree->m_SourceType = true;
            pChunkFree->m_AllocationNumber = m_NumberAllocation+1;
#endif //USE_MEMORY_FULL_LOG
            pChunkNext->m_pPrev = pChunkFree;
        }
        //Verification si on doit remettre a jour la taille max allouable par le bloc
        unsigned int OldSizeChunk = pChunk->m_SizeMem;

        //Met a jour le nouveau chunk
        pChunk->m_IsFree = false;
        pChunk->m_SizeMem = size;

        //La liste des libres
        RemoveToListFree(pChunk);
        AddToListFree(static_cast<SMemoryChunk*>(pChunk->m_pNext));

        //Met a jour les parametre de la class
        m_SizeFullFree -= sizetoalloc;
        m_NumberBlock++;

        //On doit remettre a jour la taille max
        if(OldSizeChunk == m_SizeMaxFree)
            this->FindMaxFree();
    }
#ifdef USE_MEMORY_FULL_LOG
//Pour chercher les blocks non utilise, on les marque
    if(sizeof(UnusedMemoryBlock)<size)
    {
        unsigned int *pm = reinterpret_cast<unsigned int*>(p);
        (*pm) = UnusedMemoryBlock;
    }
    m_NumberAllocation++;
#endif //USE_MEMORY_FULL_LOG
    return p;
}


//!Fonction pour desallouer de la memoire dans le bloc.
/*!
 \brief Cette fonction suppose que l'adresse memoire a desallouer est bonne.
 \param add L'adress du bloc a desallouer.
*/
#ifdef USE_MEMORY_FULL_LOG
void CMemoryChunk::Free(void* add, const char* sourceFile, const char* sourceFunc, const unsigned int sourceLine)
#else
void CMemoryChunk::Free(void* add)
#endif //USE_MEMORY_FULL_LOG
{
//Verification sur le bloc et l'adresse
    if(!add || !m_HeadChunk ||  add>=((unsigned char*)m_pData+m_Size))
        return;
//Cherche la bonne memoire
    SMemoryChunk *pChunk;
    void *add_chunk = (char*)add-sizeof(SMemoryChunk);
    pChunk = static_cast<SMemoryChunk*>(add_chunk);
//La desallocation
    add = NULL;

#ifdef USE_MEMORY_FULL_LOG
//Pour regarde si c'est un bloc non utilise
    if(sizeof(UnusedMemoryBlock)<pChunk->m_SizeMem)
    {
        const unsigned long	*ptr = reinterpret_cast<const unsigned long *>((unsigned char*)pChunk+sizeof(SMemoryChunk));
        if((*ptr)==UnusedMemoryBlock)
            m_NumberUnusedAllocation++;
    }
    if(sourceFile) strcpy(pChunk->m_SourceFile,sourceFile);
    else		      strcpy (pChunk->m_SourceFile, "??");
    if(sourceFunc) strcpy(pChunk->m_SourceFunc,sourceFunc);
    else           strcpy (pChunk->m_SourceFunc, "??");
    pChunk->m_SourceLine = sourceLine;
    pChunk->m_SourceType = false;
#endif //USE_MEMORY_FULL_LOG
//Change l'etat du bloc a desallouer
    pChunk->m_IsFree = true;
//Change les parametres de la classe
    m_SizeFullFree += pChunk->m_SizeMem;
    m_SizeMaxFree = BBDef::Max<unsigned int>(m_SizeMaxFree,pChunk->m_SizeMem);
//Si pas de voisin, c'est fini
    if(!pChunk->m_pPrev && !pChunk->m_pNext)
    {
        //La liste des libres
        AddToListFree(pChunk);
        return;
    }
    SMemoryChunk *pAddFree=pChunk;
//Si un suivant
    if(pChunk->m_pNext)
    {
        SMemoryChunk *pChunkNext = static_cast<SMemoryChunk*>(pChunk->m_pNext);
        //Si libre -> fusion
        if(pChunkNext->m_IsFree)
        {
            //La liste des libres
            RemoveToListFree(pChunkNext);

            pChunk->m_pNext = pChunkNext->m_pNext;
            pChunk->m_SizeMem += pChunkNext->m_SizeMem+sizeof(SMemoryChunk);
            //Parametres de la classe
            m_SizeMaxFree = BBDef::Max<unsigned int>(m_SizeMaxFree,pChunk->m_SizeMem);
            m_SizeFullFree += sizeof(SMemoryChunk);
            m_NumberBlock--;
            if(pChunkNext->m_pNext)
            {
                pChunkNext = static_cast<SMemoryChunk*>(pChunkNext->m_pNext);
                pChunkNext->m_pPrev = pChunk;
            }
        }
        else
        {
        }
    }
//Si un precedent
    if(pChunk->m_pPrev)
    {
        SMemoryChunk *pChunkPrev = static_cast<SMemoryChunk*>(pChunk->m_pPrev);
        //Si libre -> fusion
        if(pChunkPrev->m_IsFree)
        {
            //La liste des libres
            RemoveToListFree(pChunkPrev);

            pChunkPrev->m_pNext = pChunk->m_pNext;
            pChunkPrev->m_SizeMem += pChunk->m_SizeMem+sizeof(SMemoryChunk);
#ifdef USE_MEMORY_FULL_LOG
            if(sourceFile) strcpy(pChunkPrev->m_SourceFile,sourceFile);
            else		      strcpy (pChunkPrev->m_SourceFile, "??");
            if(sourceFunc) strcpy(pChunkPrev->m_SourceFunc,sourceFunc);
            else           strcpy (pChunkPrev->m_SourceFunc, "??");
            pChunkPrev->m_SourceLine = sourceLine;
            pChunkPrev->m_SourceType = false;
#endif //USE_MEMORY_FULL_LOG
            //Parametres de la classe
            m_SizeMaxFree = BBDef::Max<unsigned int>(m_SizeMaxFree,pChunkPrev->m_SizeMem);
            m_SizeFullFree += sizeof(SMemoryChunk);
            m_NumberBlock--;
            if(pChunk->m_pNext)
            {
                pChunk = static_cast<SMemoryChunk*>(pChunk->m_pNext);
                pChunk->m_pPrev = pChunkPrev;
            }
            pAddFree = pChunkPrev;
        }
        else
        {
        }
    }
    AddToListFree(pAddFree);
}

//!Fonction pour ecrire dans un fichier l'etat du bloc memoire
void CMemoryChunk::WriteToFile(FILE* stream)
{
    fprintf(stream,"State of Chunk :\n\n");
    fprintf(stream,"Size\t\t\t:\t%d", m_Size);
    fprintf(stream,"\nFull free size\t\t:\t%d", m_SizeFullFree);
    fprintf(stream,"\nFull used size\t\t:\t%d", m_Size-m_SizeFullFree);
    fprintf(stream,"\nMax free size\t\t:\t%d", m_SizeMaxFree);
    fprintf(stream,"\nNumber block\t\t:\t%d", m_NumberBlock);
    fprintf(stream,"\nNumber unfree\t\t:\t%d",this->GetNumberUnfree());
#ifdef USE_MEMORY_FULL_LOG
    fprintf(stream,"\nNumber allocation\t:\t%d",m_NumberAllocation);
    fprintf(stream,"\nNumber unsued\t\t:\t%d",m_NumberUnusedAllocation);
#endif //USE_MEMORY_FULL_LOG
    fprintf(stream,"\n\n*****************************\n\n");
    fprintf(stream,"\n\nList of block :\n\n");

#ifdef USE_MEMORY_FULL_LOG
    fprintf(stream,"\n\tNumber\t\t|\tAdd chunk\t|\tAdd data\t|\tSize\t\t|\tIs free\t|\tSource func\t|\tSource line\t|\tSource type\t|\tSource file");
    fprintf(stream,"\n\t---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------");
#else
    fprintf(stream,"\n\tAdd chunk\t|\tAdd data\t|\tSize\t\t|\tIs free");
    fprintf(stream,"\n\t---------------------------------------------------------------------------------------");
#endif  //USE_MEMORY_FULL_LOG
    SMemoryChunk *pChunk = m_HeadChunk;
    while(pChunk)
    {
#ifdef USE_MEMORY_FULL_LOG
        fprintf(stream,"\n\t%08d\t|\t0x%lx\t|\t0x%lx\t|\t0x%08x\t|\t%d\t|\t%-8s\t|\t%08d\t|\t%d\t\t|\t%s",
                pChunk->m_AllocationNumber,
#ifdef WIN64
                (SMemoryChunk*)pChunk,
                (SMemoryChunk*)pChunk+sizeof(SMemoryChunk),
#else
                (long unsigned int)pChunk,
                (long unsigned int)pChunk+sizeof(SMemoryChunk),
#endif //WIN64
                (/*long*/ unsigned int)pChunk->m_SizeMem,
                pChunk->m_IsFree,
                pChunk->m_SourceFunc,
                pChunk->m_SourceLine,
                pChunk->m_SourceType,
                pChunk->m_SourceFile
               );
#else

#ifdef WIN64
        fprintf(stream,"\n\t0x%I64u\t|\t0x%I64u\t|\t0x%08x\t|\t%d",
                 (long long unsigned int)((SMemoryChunk*)pChunk),
                 (long long unsigned int)((SMemoryChunk*)pChunk+sizeof(SMemoryChunk)),
#else
        fprintf(stream,"\n\t0x%lx\t|\t0x%lx\t|\t0x%08x\t|\t%d",
                (long unsigned int)pChunk,
                (long unsigned int)pChunk+sizeof(SMemoryChunk),
#endif //WIN64
                 (/*long*/ unsigned int)pChunk->m_SizeMem,
                 pChunk->m_IsFree
                 );

#endif  //USE_MEMORY_FULL_LOG
        pChunk = static_cast<SMemoryChunk*>(pChunk->m_pNext);
    }
}
