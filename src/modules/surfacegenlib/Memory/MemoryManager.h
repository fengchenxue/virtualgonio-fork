#if !defined(CMEMORYMANAGER_H)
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
#define CMEMORYMANAGER_H

#pragma once

#include <cstdlib>
#include <iostream>

//Utilisation de new et delete sans surcharge
#ifndef USE_MEMORY_MANAGER

//Definition de BB_NEW et BB_DELETE
#define BB_NEW new
#define BB_DELETE delete

void MemoryManager_SaveToFile(const char* file);
void MemoryManager_SetDefaultSizeChunk(size_t sizeChunk);
void MemoryManager_SetAllocationType(unsigned char type);

//Utilisation d'un gestionnaire de memoire
#else

#include "MemoryController.h"
#include "MemoryChunk.h"

static CMemoryController m_MemoryController;


//!Fonction pour initialiser le gestionnaire de memoire.
void MemoryManager_SetDefaultSizeChunk(size_t sizeChunk);

//!Fonction pour fixer le mode d'allocation dans la memoire.
/*!
    \param type Le type d'allocation ( 0: best fit, 1: worst fit, other: first fit).
*/
void MemoryManager_SetAllocationType(char type=2);

#ifdef USE_MEMORY_FULL_LOG
//!Fonction pour connaitre la position de l'instruction d'allocation ou desallocation
/*!
    \brief Attention, si deux threads ou des destructions d'objet en cascade interviennent, le systeme n'est plus capable
    de suivre la source des allocations ou desallocations. Les informations sur la position de l'allocation ou desallocation
    peuvent etre erronees.
    \param file Le nom du fichier qui realise l'allocation.
    \param line La ligne dans le fichier qui realise l'allocation.
    \param func Le nom de la fonctiion qui realise l'allocation.
*/
void MemoryManager_GetAllocInformation(const char *file, const unsigned int line, const char *func);

//!Fonction pour supprimer les information sur l'allocation ou desallocation.
void MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG

//!Fonction pour allouer de la memoire
/*!
    \param size La taille de la memoire a allouer.
*/
void* MemoryManager_Allocator(unsigned int size);

//!Fonction pour desalloue de la memoire
/*!
    \param p Le pointeur sur la memoire a desallouer.
*/
void MemoryManager_Deallocator(void* p);

//!Fonction pour sauver l'etat de la memoire.
/*!
    \brief Cette fonction permet de sauver la memoire a un instant donne dans le programme.
    Elle permet d'obtenir des statistiques sur l'utilisation memoire.
    \param file Le fichier de sortie pour le log.
*/
void MemoryManager_SaveToFile(const char* file);


//redefinition des operateurs new et delete
inline void	*operator new(size_t size) _GLIBCXX_THROW (std::bad_alloc)
{
    void *p = MemoryManager_Allocator(size);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
    return p;
}

inline void	*operator new[](size_t size) _GLIBCXX_THROW (std::bad_alloc)
{
    void *p = MemoryManager_Allocator(size);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
    return p;
}

inline void	*operator new(size_t size, const char *sourceFile, int sourceLine) _GLIBCXX_THROW (std::bad_alloc)
{
    void *p = MemoryManager_Allocator(size);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
    return p;
}

inline void	*operator new[](size_t size, const char *sourceFile, int sourceLine) _GLIBCXX_THROW (std::bad_alloc)
{
    void *p = MemoryManager_Allocator(size);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
    return p;
}

#if __GNUC__ > 5
inline void	operator delete(void *p, size_t) _GLIBCXX_USE_NOEXCEPT
#else
inline void	operator delete(void *p) _GLIBCXX_USE_NOEXCEPT
#endif // __GNUC__
{
    MemoryManager_Deallocator(p);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
}

#if __GNUC__ > 5
inline void	operator delete[](void *p, size_t) _GLIBCXX_USE_NOEXCEPT
{
    MemoryManager_Deallocator(p);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
}
#endif // __GNUC__

inline void	operator delete[](void *p) _GLIBCXX_USE_NOEXCEPT
{
    MemoryManager_Deallocator(p);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
}

#if __GNUC__ > 5
inline void operator delete(void *p, const char *sourceFile, int sourceLine) _GLIBCXX_USE_NOEXCEPT
#else
inline void operator delete(void *p, const char *sourceFile, int sourceLine) _GLIBCXX_USE_NOEXCEPT
#endif // __GNUC__
{
    MemoryManager_Deallocator(p);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
}


inline void operator delete[](void *p, const char *sourceFile, int sourceLine) _GLIBCXX_USE_NOEXCEPT
{
    MemoryManager_Deallocator(p);
#ifdef USE_MEMORY_FULL_LOG
    MemoryManager_DeleteAllocInformation();
#endif //USE_MEMORY_FULL_LOG
}

//Definition de BB_NEW et BB_DELETE
#ifdef USE_MEMORY_FULL_LOG
#define BB_NEW (MemoryManager_GetAllocInformation(__FILE__,__LINE__,__FUNCTION__),false) ? NULL : new
#define BB_DELETE (MemoryManager_GetAllocInformation(__FILE__,__LINE__,__FUNCTION__),false) ? MemoryManager_GetAllocInformation("",0,"") : delete
#else
#define BB_NEW  new
#define BB_DELETE  delete
#endif //USE_MEMORY_FULL_LOG

#endif//USE_MEMORY_MANAGER

#endif //CMEMORYMANAGER_H
