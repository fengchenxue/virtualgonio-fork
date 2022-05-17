#if !defined(BBASSERT_H)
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
#define BBASSERT_H

#pragma once

#include <iostream>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//Declaration de la macro pour l'assert
#ifdef USE_DEBUG

#include "Log/LogFile.h"
#include "Memory/MemoryManager.h"

//Definiction de l'assert
#define BB_ASSERT(b) {                                             \
            if(!(b)){                                              \
            char _error[128];                                      \
            sprintf(_error,"%s",#b);                               \
            CLogBase::LogDateTime();                               \
            CLogBase::Log() << "ERROR ASSERT : " << "\n";          \
            CLogBase::Log() << "FILE : " << __FILE__ << "\n";      \
            CLogBase::Log() << "LINE : " << __LINE__ << "\n";      \
            CLogBase::Log() << "FUNC : " << __FUNCTION__ << "\n";  \
            CLogBase::Log() << "ERROR : " << _error << "\n";       \
            CLogBase::DestroyLogInstance();                        \
            MemoryManager_SaveToFile("Memory_Log.log");            \
            std::cout << "ERROR ASSERT : " << _error << std::endl; \
            std::cout << "Press ENTER key to exit...";             \
            std::cin.get();                                        \
            exit(0);                                               \
            }}                                                     \

//Definiction de l'assert
#define BB_ASSERT_CONTINUE(b) {                                    \
            if(!(b)){                                              \
            char _error[128];                                      \
            sprintf(_error,"%s",#b);                               \
            CLogBase::LogDateTime();                               \
            CLogBase::Log() << "ERROR ASSERT CONTINUE: " << "\n";  \
            CLogBase::Log() << "FILE : " << __FILE__ << "\n";      \
            CLogBase::Log() << "LINE : " << __LINE__ << "\n";      \
            CLogBase::Log() << "FUNC : " << __FUNCTION__ << "\n";  \
            CLogBase::Log() << "ERROR : " << _error << "\n";       \
            }}                                                     \

//Definition de l'assert avec commentaire
#define BB_ASSERT_MESSAGE(b,message) {                           \
            if(!(b)){                                            \
            char _error[128];                                    \
            sprintf(_error,"%s",#b);                             \
            std::cout << "ERROR ASSERT :" << std::endl;          \
            std::cout << "FILE : " << __FILE__ << std::endl;     \
            std::cout << "LINE : " << __LINE__ << std::endl;     \
            std::cout << "FUNC : " << __FUNCTION__ << std::endl; \
            std::cout << "ERROR : "<< _error << std::endl;       \
            std::cout << "Message : " << message << std::endl;   \
            std::cout << "Press ENTER key to exit...";           \
            std::cin.get();                                      \
            exit(0);                                             \
            }}                                                   \

#else   //USE_DEBUG
#define BB_ASSERT(b){}

//Definiction de l'assert
#define BB_ASSERT_CONTINUE(b) {}

//Definition de l'assert avec commentaire
#define BB_ASSERT_MESSAGE(b,message) {}

#endif //USE_DEBUG

#endif //BBASSERT_H
