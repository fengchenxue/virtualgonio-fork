#include "Thread.h"
//!Constructeur.
CThread::CThread() : m_mutexThread()
{
   //Verification de le MT est initialisee
#if defined (USE_GLIB_THREAD)
    if(!g_thread_supported())
         g_thread_init(NULL);
    m_pThread = NULL;
#elif defined (USE_POSIX_THREAD)
    #if defined (_WIN64)
        #ifndef USE_QT
    m_pThread=0;
        #else
    m_pThread.p = NULL;
        #endif //USE_QT
    #else
    #if defined (LINUXMOD)
    m_pThread = NULL;
    #else
    m_pThread.p = NULL;
    #endif
    #endif //WIN64
#endif //USE_GLIB_THREAD
}

//!Destructeur.
CThread::~CThread()
{
}

//!Fonction pour lancer le thread.
void CThread::RunThread()
{
     m_mutexThread.Lock();
#if defined (USE_GLIB_THREAD)
     if(m_pThread == NULL)
     //     m_pThread = g_thread_create(Thread,(gpointer)this->GetThis(),TRUE,NULL);
            m_pThread = g_thread_create_full(Thread,(gpointer)this->GetThis(),0,TRUE,TRUE,G_THREAD_PRIORITY_URGENT,NULL);
#elif defined (USE_POSIX_THREAD)
    #if defined (_WIN64)
        #ifndef USE_QT
    if(!m_pThread)
        #else
    if(!m_pThread.p)
        #endif //USE_QT
    #else
    #if defined (LINUXMOD)
    if(!m_pThread)
    #else
    if(!m_pThread.p)
    #endif
    #endif //WIN64
            pthread_create(&m_pThread, NULL, Thread, (void*)this->GetThis());
#endif //USE_GLIB_THREAD
     m_mutexThread.UnLock();
}

//!Fonction pour attentre un Thread.
void CThread::WaitThread()
{
     m_mutexThread.Lock();
#if defined (USE_GLIB_THREAD)
     if(m_pThread != NULL)
        g_thread_join(m_pThread);
#elif defined (USE_POSIX_THREAD)
    #if defined (_WIN64)
        #ifndef USE_QT
    if(m_pThread)
        #else
    if(m_pThread.p)
        #endif //USE_QT
    #else
    #if defined (LINUXMOD)
    if(m_pThread)
    #else
    if(m_pThread.p)
    #endif
    #endif //WIN64
     {
         int result;
         pthread_join(m_pThread, (void **) &result);
     }
#endif //USE_GLIB_THREAD
     EndDo();
     m_mutexThread.UnLock();
}

//!La fonction de lancement du Thread
/*!
     \param data Un pointeur sur la classe.
     \return Rien.
*/
void* CThread::Thread(void* data)
{
//Prend les donnees
    CThread* pThread = (CThread*)data;
    pThread->ToDo();
    return NULL;
}

//!Fonction executer a la fin du thread.
void CThread::EndDo()
{
#if defined (USE_GLIB_THREAD)
     m_pThread = NULL;
#elif defined (USE_POSIX_THREAD)
    #if defined (_WIN64)
        #ifndef USE_QT
    m_pThread=0;
        #else
    m_pThread.p = NULL;
        #endif //USE_QT
    #else
    #if defined (LINUXMOD)
    m_pThread = NULL;
    #else
    m_pThread.p = NULL;
    #endif
    #endif //WIN64
#endif //USE_GLIB_THREAD
}

//!Fonction pour obtenir le pointeur sur la classe.
/*!
           \return Le pointeur sur la classe.
*/
CThread* CThread::GetThis()
{
    return this;
}

//!Fonction pour fixer à NULL l'adresse du thread.
/*!
  \brief Cette fonction ne termine pas le thread. Cette fonction est automatiquement
  realisee avec la fonction WaitThread.
*/
void CThread::EndThread()
{
     m_mutexThread.Lock();
#if defined (USE_GLIB_THREAD)
     m_pThread = NULL;
#elif defined (USE_POSIX_THREAD)
    #if defined (_WIN64)
        #ifndef USE_QT
    m_pThread=0;
        #else
    m_pThread.p = NULL;
        #endif //USE_QT
    #else
    #if defined LINUXMOD
     m_pThread = NULL;
    #else
    m_pThread.p = NULL;
    #endif
    #endif //WIN64
#endif //USE_GLIB_THREAD
     m_mutexThread.UnLock();
}
