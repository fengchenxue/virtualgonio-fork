#include <cstdlib>
#include <iostream>
#include <stdio.h>

#ifndef USE_MEMORY_MANAGER

void MemoryManager_SaveToFile(const char* file) {};
void MemoryManager_SetDefaultSizeChunk(size_t sizeChunk) {};
void MemoryManager_SetAllocationType(unsigned char type) {};

#else //USE_MEMORY_MANAGER

#include "MemoryController.h"
#include "MemoryChunk.h"
#include "MemoryManager.h"


#ifdef USE_MEMORY_FULL_LOG
//Les variables pour stocker la position de l'allocation ou desallocation
static char m_SourceFile[1024]      = "??";
static char m_SourceFunc[128]       = "??";
static unsigned int m_SourceLine    = 0;
#endif //USE_MEMORY_FULL_LOG

/////////////////////////////////////
// Les fonctions pour la gestion du manager
/////////////////////////////////////
//!Fonction pour initialiser le gestionnaire de memoire.
void MemoryManager_SetDefaultSizeChunk(size_t sizeChunk)
{
    m_MemoryController.SetDefaultSizeOfChunk(sizeChunk);
}

//!Fonction pour fixer le mode d'allocation dans la memoire.
/*!
    \param type Le type d'allocation ( 0: best fit, 1: worst fit, other: first fit).
*/
void MemoryManager_SetAllocationType(char type)
{
    m_MemoryController.SetTypeAllocation(type);
}

#ifdef USE_MEMORY_FULL_LOG
#include <string.h>
//!Fonction pour connaitre la position de l'instruction d'allocation ou desallocation
/*!
    \param file Le nom du fichier qui realise l'allocation.
    \param line La ligne dans le fichier qui realise l'allocation.
    \param func Le nom de la fonctiion qui realise l'allocation.
*/
void MemoryManager_GetAllocInformation(const char *file, const unsigned int line, const char *func)
{
    if(file) strcpy(m_SourceFile,file);
    else	 strcpy (m_SourceFile, "??");
    if(file) strcpy(m_SourceFunc,func);
    else	 strcpy (m_SourceFunc, "??");
    m_SourceLine = line;
}

//!Fonction pour supprimer les information sur l'allocation ou desallocation.
void MemoryManager_DeleteAllocInformation()
{
    strcpy (m_SourceFile, "??");
    strcpy (m_SourceFunc, "??");
    m_SourceLine = 0;
}
#endif //USE_MEMORY_FULL_LOG

//!Fonction pour allouer de la memoire
/*!
    \param size La taille de la memoire a allouer.
*/
void* MemoryManager_Allocator(unsigned int size)
{
#ifdef USE_MEMORY_FULL_LOG
    void *p=m_MemoryController.Allocate(size,m_SourceFile,m_SourceFunc,m_SourceLine);
#else
    void *p=m_MemoryController.Allocate(size);
#endif //USE_MEMORY_FULL_LOG
    return p;
}

//!Fonction pour desalloue de la memoire
/*!
    \param p Le pointeur sur la memoire a desallouer.
*/
void MemoryManager_Deallocator(void* p)
{
#ifdef USE_MEMORY_FULL_LOG
    m_MemoryController.Free(p,m_SourceFile,m_SourceFunc,m_SourceLine);
#else
    m_MemoryController.Free(p);
#endif //USE_MEMORY_FULL_LOG
}

//!Fonction pour sauver l'etat de la memoire.
/*!
    \brief Cette fonction permet de sauver la memoire a un instant donne dans le programme.
    Elle permet d'obtenir des statistiques sur l'utilisation memoire.
    \param file Le fichier de sortie pour le log.
*/
void MemoryManager_SaveToFile(const char* file)
{
    FILE *Stream = fopen(file, "w");
    m_MemoryController.WriteToFile(Stream);
    fclose(Stream);
}

#endif //USE_MEMORY_MANAGER
