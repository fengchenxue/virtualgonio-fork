#if !defined(CTIMER_H)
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
#define CTIMER_H

#pragma once

#if defined(_WIN32) || defined(_WIN64)
    #define NOMINMAX
    #include <windows.h>
#else
    #include <sys/time.h>
#endif //WIN32

#include <iostream>

class CTimer
{
protected:
    double m_StartTime; /*!<L'heure de depart.*/
    double m_EndTime;   /*!<L'heure de fin.*/

    bool m_State;       /*!<L'etat du timer.*/

private:
#if defined(_WIN32) || defined(_WIN64)
    LARGE_INTEGER m_StartCount;
    LARGE_INTEGER m_EndCount;
    LARGE_INTEGER m_Freq;
#else
    timeval m_StartCount;
    timeval m_EndCount;
#endif //defined(_WIN32) || defined(_WIN64)
public:
    //!Constructeur
    //!Constructeur
    CTimer()
    {
    #if defined WIN32 || defined WIN64
        #if !defined USE_POSIX_THREAD
        DWORD_PTR threadAffMask = SetThreadAffinityMask(GetCurrentThread(), 1);
        QueryPerformanceFrequency(&m_Freq);
        QueryPerformanceCounter(&m_StartCount);
        SetThreadAffinityMask(GetCurrentThread(),threadAffMask);
        m_EndCount.QuadPart = 0;
        m_StartTime = m_StartCount.QuadPart*(1000000.0f/m_Freq.QuadPart);
        #endif //USE_POSIX_THREAD

    #else
        m_StartCount.tv_sec = m_StartCount.tv_usec = 0;
        m_EndCount.tv_sec = m_EndCount.tv_usec = 0;
    #endif //WIN32
        m_State = true;
        m_StartTime = 0.0f;
        m_EndTime = 0.0f;
}

    //!Destructeur.
    ~CTimer() {;}


    //!Fonction pour lancer le timer
    inline void Start() {
#if defined(_WIN32) || defined(_WIN64)
    #if !defined USE_POSIX_THREAD
        DWORD_PTR threadAffMask = SetThreadAffinityMask(GetCurrentThread(), 1);
        QueryPerformanceCounter(&m_StartCount);
        SetThreadAffinityMask(GetCurrentThread(),threadAffMask);
        m_StartTime = m_StartCount.QuadPart*(1000000.0f/m_Freq.QuadPart);
    #else
        FILETIME ttmp={0,0};
        ::GetSystemTimeAsFileTime(&ttmp);
        m_StartCount.HighPart=ttmp.dwHighDateTime;
        m_StartCount.LowPart=ttmp.dwLowDateTime;
        m_StartTime=double(m_StartCount.QuadPart)/10000.;
    #endif //USE_POSIX_THREAD
#else
        gettimeofday(&m_StartCount,NULL);
        m_StartTime = (m_StartCount.tv_sec * 1000000.0f) + m_StartCount.tv_usec;
#endif //WIN32
        m_State = true;
    };

    //!Fonction pour arreter le timer.
    inline void Stop() {
#if defined(_WIN32) || defined(_WIN64)
    #if !defined USE_POSIX_THREAD
        DWORD_PTR threadAffMask = SetThreadAffinityMask(GetCurrentThread(), 1);
        QueryPerformanceCounter(&m_EndCount);
        SetThreadAffinityMask(GetCurrentThread(),threadAffMask);
        m_EndTime = m_EndCount.QuadPart*(1000000.0f/m_Freq.QuadPart);
    #else
        FILETIME ttmp={0,0};
        ::GetSystemTimeAsFileTime(&ttmp);
        m_EndCount.HighPart=ttmp.dwHighDateTime;
        m_EndCount.LowPart=ttmp.dwLowDateTime;
        m_EndTime=double(m_EndCount.QuadPart)/10000.;
    #endif //USE_POSIX_THREAD
#else
        gettimeofday(&m_EndCount,NULL);
        m_EndTime = (m_EndCount.tv_sec * 1000000.0f) + m_EndCount.tv_usec;
#endif //WIN32
        m_State = false;
    };

    //!Fonction pour calculer le temps entre le start et stop.
    inline double GetElapsedTime_us() {
        //this->Stop();
#if !defined USE_POSIX_THREAD
        return (m_EndTime-m_StartTime)*0.000001;
#else
        return (m_EndTime-m_StartTime);
#endif //USE_POSIX_THREAD
    };

    //!Fonction pour calculer le temps entre le start et le stop.
    inline double GetElapsedTime_ms()  {
#if !defined USE_POSIX_THREAD
        return (m_EndTime-m_StartTime)*0.001;
#else
        return (m_EndTime-m_StartTime);
#endif //USE_POSIX_THREAD
    };

    //!Fonction pour connaitre l'etat du timer.
    inline bool GetState() const    {
        return m_State;};
};

#endif // !defined(CTIMER_H)
