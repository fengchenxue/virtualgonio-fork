#if !defined(CMUTEX_H)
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
#define CMUTEX_H

#pragma once
#include <iostream>

//La librairie utilisee pour gerer le multithreading
#if defined(USE_GLIB_THREAD)
    #include "gtk/gtk.h"
#elif defined(USE_POSIX_THREAD)
    #define HAVE_STRUCT_TIMESPEC
    #include "pthread.h"
    #pragma comment(lib, "pthreadVC2.lib")
#else
//     #ifndef USE_QT
//        #if _MSC_VER
//         #pragma message ( "Thread lib not defined : don't used multithread !" )
//        #else
//         #warning "Thread lib not defined : don't used multithread !"
//        #endif
//     #endif //USE_QT
#endif //USE_GLIB_THREAD

//!Un classe pour gerer les mutex.
class CMutex
{
protected:
#if defined (USE_GLIB_THREAD)
       GMutex* m_pMutex; /*!<Le pointeur sur le mutex.*/
#elif defined (USE_POSIX_THREAD)
       pthread_mutex_t m_pMutex;         /*!<Le pointeur sur le mutex.*/
#endif //USE_GLIB_THREAD

protected:
        //!Protection du constructeur avec initialisation.
        CMutex(const CMutex& mutex){};

        //!Protection de l'operateur de recopie.
        CMutex& operator=(const CMutex& mutex){
            return *this;};

public:
       //!Constructeur.
       CMutex(){
#if defined(USE_GLIB_THREAD)
            if(!g_thread_supported())
                g_thread_init(NULL);
            m_pMutex = g_mutex_new();
#elif defined(USE_POSIX_THREAD)
            pthread_mutex_init(&m_pMutex, NULL);
#endif //USE_GLIB_THREAD
       };

       //!Destructeur.
       ~CMutex(){
#if defined(USE_GLIB_THREAD)
            g_mutex_free(m_pMutex);
#elif defined(USE_POSIX_THREAD)
            pthread_mutex_destroy(&m_pMutex);
#endif //USE_GLIB_THREAD
       };

       //!Fonction pour bloquer le mutex.
       inline void Lock(){
#if defined(USE_GLIB_THREAD)
            g_mutex_lock(m_pMutex);
#elif defined(USE_POSIX_THREAD)
            pthread_mutex_lock(&m_pMutex);
#endif //USE_GLIB_THREAD
       };

       //!Fonction pour debloquer le mutex.
       inline void UnLock(){
#if defined(USE_GLIB_THREAD)
            g_mutex_unlock(m_pMutex);
#elif defined(USE_POSIX_THREAD)
            pthread_mutex_unlock(&m_pMutex);
#endif //USE_GLIB_THREAD
       };
};


#endif //CMUTEX_H
