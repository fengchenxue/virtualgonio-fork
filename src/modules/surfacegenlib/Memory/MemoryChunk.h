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

/************************************* TODO ****************************************\
==> Used only m_pNext and m_pPrev to free or unfree list. (Can't rapid find free chunk)
==> Used last bit of m_SizeMem to indicate IsFree.
\************************************* TODO *****************************************/

#if !defined(CMEMORYCHUNK_H)
#define CMEMORYCHUNK_H

#pragma once

#include <cstdlib>
#include <iostream>

/*!\brief Structure pour un bloc de memoire dans un chunk.*/
typedef struct
{
    bool m_IsFree;               /*!<Le bloc est-il libre ?*/
    void *m_pNext;               /*!<L'adresse du bloc memoire suivant.*/
    void *m_pPrev;               /*!<L'adresse du bloc memoire precedent.*/
    void *m_pNextFree;           /*!<L'adresse du bloc memoire libre suivant.*/
    void *m_pPrevFree;           /*!<L'adresse du bloc memoire libre precedent.*/
    unsigned int m_SizeMem;      /*!<La taille du bloc memoire.*/
#ifdef USE_MEMORY_FULL_LOG
    char m_SourceFile[1024];     /*!<Le nom du fichier responsable de l'allocation.*/
    char m_SourceFunc[128];      /*!<Le nom de la fonction responsable de l'allocation.*/
    unsigned int m_SourceLine;   /*!<Le numero de la ligne responsable de l'allocation.*/
    bool m_SourceType;           /*!<Le type d'operation (0: desallocation, 1: allocation).*/
    unsigned int m_AllocationNumber;   /*!<Le numero de l'allocation.*/
#endif //USE_MEMORY_FULL_LOG
}SMemoryChunk;

#define CMEMORYCHUNK_128Ko_DEFAULT_SIZE         131072          //(16 384)*sizeof(double) ou 128Ko
#define CMEMORYCHUNK_64Mo_DEFAULT_SIZE          67108864        //(8 388 608)*sizeof(double) ou 64Mo
#define CMEMORYCHUNK_512Mo_DEFAULT_SIZE         536870912       //(67 108 864)*sizeof(double) ou 512Mo
#define CMEMORYCHUNK_1Go_DEFAULT_SIZE           1073741824      //1 Go
#define CMEMORYCHUNK_MAX_WIN32_DEFAULT_SIZE     1610612736      //1.5 Go

/*!\brief Une classe pour gerer un bloc de memoire. La methode pour choisir un bloc de memoire libre dans la
classe peut etre first-fit/best-fit/worst-fit.*/
class CMemoryChunk
{
//Les variables internes
protected:
    void* m_pData;                          /*!<Le pointeur sur la memoire allouee.*/
    SMemoryChunk *m_HeadChunk;              /*!<La tete du bloc de memoire.*/
    SMemoryChunk *m_HeadFree;               /*!<La liste des blocs libres de memoire.*/
    unsigned int m_Size;                    /*!<La taille du bloc memoire.*/
    unsigned int m_SizeFullFree;            /*!<La taille totale de la memoire libre.*/
    unsigned int m_SizeMaxFree;             /*!<La taille maximale d'un bloc de memoire libre.*/
    unsigned int m_NumberBlock;             /*!<Le nombre de blocs memoires.*/
#ifdef USE_MEMORY_FULL_LOG
    unsigned int m_NumberAllocation;        /*!<Le nombre de blocs allouer dans le bloc depuis la derniere initialisation.*/
    unsigned int m_NumberUnusedAllocation;  /*!<Le nombre d'allocation non utilisee dans le programme (allocation puis free sans utiliser la memoire).*/
#endif //USE_MEMORY_FULL_LOG

    SMemoryChunk* (CMemoryChunk::*m_pGetFit)(unsigned int size, unsigned int sizetoalloc); /*!<Le pointeur sur la fonction d'allocation.*/

//Les fonctions internes
protected:
    //!Protection du constructeur avec initialisation.
    CMemoryChunk(const CMemoryChunk& chunk) {};

    //!Protection de l'operateur de recopie
    CMemoryChunk& operator=(const CMemoryChunk& chunk){
        return *this;};

    //!Fonction pour chercher le bloc de plus grande taille libre.
    inline void FindMaxFree();

    //!Fonction pour supprimer de la liste des zones libres
    inline void RemoveToListFree(SMemoryChunk* pChunk);

    //!Fonction pour ajouter a la liste des zones libres
    inline void AddToListFree(SMemoryChunk* pChunk);

    //!Fonction pour obtenir le nombre de blocs non libre.
    inline unsigned int GetNumberUnfree();

    //!Fonction pour chercher le bloc pour allouer (methode first-fit)
    SMemoryChunk* GetFirstFit(unsigned int size, unsigned int sizetoalloc);

    //!Fonction pour chercher le bloc pour allouer (method best-fit)
    SMemoryChunk* GetBestFit(unsigned int size, unsigned int sizetoalloc);

    //!Fonction pour chercher le bloc pour allouer (method worst-fit)
    SMemoryChunk* GetWorstFit(unsigned int size, unsigned int sizetoalloc);

//Les fonctions publiques
public:
    //!Le constructeur.
    /*!
       \brief La taille par defaut d'un bloc de memoire est 0.
    */
    CMemoryChunk();

    //!Le constructeur avec initialisation.
    /*!
      \param size La taille du bloc memoire.
    */
    CMemoryChunk(const unsigned int size);

    //!Le destructeur.
    virtual ~CMemoryChunk();

    //!Fonction pour initialiser le bloc de memoire.
    /*!
       \param size La taille du bloc memoire.
    */
    bool AllocateChunk(const size_t size);

    //!Fonction pour desallouer toute la memoire.
    /*!
       \brief Cette fonction desalloue toute la memoire du bloc. Toutes les donnees sont perdues et
       aucun acces doit etre utilise sur la zone memoire qui n'est plus protege.
    */
    void DesallocateChunk();

    //!Fonction pour allouer de la memoire dans le bloc.
    /*!
       \param size La taille de la memoire a allouer.
       \return Le pointeur sur la zone memoire allouee. Cette fonction retourne NULL, si l'allocation n'est pas possible.
    */
#ifdef USE_MEMORY_FULL_LOG
    void* Allocate(const unsigned int size, const char* sourceFile="NULL", const char* sourceFunc="NULL", const unsigned int sourceLine=0);
#else
    void* Allocate(const unsigned int size);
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
    friend std::ostream & operator<<(std::ostream & o, const CMemoryChunk& Source)
    {
        const SMemoryChunk *pChunk = Source.m_HeadChunk;
        o << "Size : " << Source.m_Size;
        o << "\nFull free size : " << Source.m_SizeFullFree;
        o << "\nMax free size : " << Source.m_SizeMaxFree;
        o << "\nNumber block : " << Source.m_NumberBlock;
        o << "\n";
        //while(pChunk != NULL)
        while(pChunk)
        {
            o << "\n\tAdd chunk : " << pChunk;
            //o << "\n\tAdd data : " << pChunk+sizeof(SMemoryChunk);
            o << "\n\tSize : " << pChunk->m_SizeMem;
            o << "\n\tIs free : " << pChunk->m_IsFree;
            o << "\n\tPrev : " << pChunk->m_pPrev;
            o << "\n\tNext : " << pChunk->m_pNext;
            o << "\n\tPrevFree : " << pChunk->m_pPrevFree;
            o << "\n\tNextFree : " << pChunk->m_pNextFree;
#ifdef USE_MEMORY_FULL_LOG
            o << "\n\tSourceFile : " << pChunk->m_SourceFile;
            o << "\n\tSourceFunc : " << pChunk->m_SourceFunc;
            o << "\n\tSourceLine : " << pChunk->m_SourceLine;
            o << "\n\tAllocationNumber : " << pChunk->m_AllocationNumber;
#endif //USE_MEMORY_FULL_LOG
            o << "\n";
            pChunk = static_cast<SMemoryChunk*>(pChunk->m_pNext);
        }
        return o;
    };

    //!Fonction pour ecrire dans un fichier l'etat du bloc memoire
    void WriteToFile(FILE* stream);

    //!Fonction pour obtenir la taille maximale allouable par la classe.
    inline size_t GetSizeMaxFree() const
    {
        return m_SizeMaxFree;
    };

    //!Fonction pour obtenir la taille allouable par la classe.
    /*!
       \brief La taille allouable definit la somme des blocs libres dans la classe.
    */
    inline size_t GetSizeFullFree() const
    {
        return m_SizeFullFree;
    };

    //!Fonction pour obtenir le nombre de bloc dans la zone memoire.
    inline size_t GetNumberBlock() const
    {
        return m_NumberBlock;
    };

    //!Fonction pour obtenir la taille de bloc memoire.
    inline size_t GetSize() const
    {
        return m_Size;
    };

    //!Fonction pour savoir si une adresse peut etre dans le bloc memoire
    /*!
       \param add L'adresse a tester.
    */
    inline bool IsInChunk(void* add)
    {
        if(add<(unsigned char*)m_pData || add >= ((unsigned char*)m_pData+m_Size))
            return false;
        else
            return true;
    };

    //!Fonction pour savoir si le chunk est vide.
    inline bool IsEmpty()
    {
        return (m_Size==m_SizeMaxFree);
    };

    //!Fonction pour fixer le type d'allocation.
    /*!
         \param type Le type d'allocation (0: best fit, 1: worst fit, other: first fit)
    */
    inline void SetAllocationFunction(char type){
        switch(type)
        {
            case 0:
                m_pGetFit = &CMemoryChunk::GetBestFit;
                break;
            case 1:
                m_pGetFit = &CMemoryChunk::GetWorstFit;
                break;
            default:
                m_pGetFit = &CMemoryChunk::GetFirstFit;
        }
    };
};

#endif //CMEMORYCHUNK_H
