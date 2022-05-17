#if !defined(CTHREAD_H)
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
#define CTHREAD_H

#pragma once

#include "Mutex.h"

/*!\brief Une classe pour gerer un thread*/
class CThread
{
//Les variables
protected:
#if defined(USE_GLIB_THREAD)
       GThread* m_pThread;      /*!<Le pointeur sur le thread.*/
#elif defined(USE_POSIX_THREAD)
       pthread_t m_pThread;    /*!<Le pointeur sur le thread.*/
#endif //USE_GLIB_THREAD

       CMutex m_mutexThread;   /*!<Un mutex pour proteger l'acces au pointeur du thread.*/
//Fonctions internes
protected:
       //!La fonction de lancement du Thread
       /*!
             \param data Un pointeur sur la classe.
             \return Rien.
       */
       static void* Thread(void* data);

       //!Fonction pour obtenir le pointeur sur la classe.
       /*!
           \return Le pointeur sur la classe.
       */
       CThread* GetThis();

       //!Fonction virtuelle lancee par le thread.
       virtual void ToDo() = 0;

       //!Fonction executer a la fin du thread.
       void EndDo();

//Fonctions externes
public:
       //!Constructeur.
       CThread();

       //!Destructeur.
       virtual ~CThread();

       //!Fonction pour lancer le thread.
       void RunThread();

       //!Fonction pour attentre un thread.
       void WaitThread();

       //!Fonction pour fixer un mutex.
       /*!
          \param Le pointeur sur le mutex.
       */
       void SetMutex(CMutex* pMutex);

       //!Fonction pour obtenir le mutex.
       /*!
          \return Le pointeur sur le mutex.
       */
       const CMutex* GetMutex();

       //!Fonction pour fixer � NULL l'adresse du thread.
       /*!
          \brief Cette fonction ne termine pas le thread. Cette fonction est automatiquement
          realisee avec la fonction WaitThread.
       */
       void EndThread();
};

#endif // !defined(CTHREAD_H)
