#if !defined(CPAIR_H)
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
#define CPAIR_H

#pragma once

#include <iostream>

//!\brief Un classe pour g�rer un mapping entre deux types differents.
template <typename T1, typename T2>
class CPair
{
//Variables internes
public:
    T1 m_v1;
    T2 m_v2;

//Les fonctions internes
protected:

//Les fonctions publiques
public:
     //!Constructeur simple.
     CPair() : m_v1(), m_v2(){};

     //!Constructeur avec initialisation.
     CPair(const T1& v1, const T2& v2) : m_v1(v1), m_v2(v2){};

     //!Constructeur avec initialisation.
     CPair(const CPair<T1,T2>& Source) : m_v1(Source.m_v1),m_v2(Source.m_v2){};

     //!Le destructeur simple
     virtual ~CPair(){};

    //!Operateur =
    /*!
      \brief Copie d'une paire de valeurs.
      \param Source Le CPair a assigner.
      \return La copie.
    */
    inline CPair<T1,T2>& operator=(const CPair<T1,T2>& Source){
               if(&Source == this) return *this;
               m_v1 = Source.m_v1;
               m_v2 = Source.m_v2;
               return *this;};

    //!Operateur ==
    inline bool operator==(const CPair<T1,T2>& Source){
                return (Source.m_v1==m_v1);};

    //!Operateur ==
    inline bool operator==(const T1& v1){
                return (v1==m_v1);};

    //!Operateur !=
    inline bool operator!=(const CPair<T1,T2>& Source){
                return (Source.m_v1!=m_v1);};

    //!Operateur !=
    inline bool operator!=(const T1& v1){
                return (v1!=m_v1);};

    //!Operateur <
    inline bool operator<(const CPair<T1,T2>& Source){
                return (m_v1<Source.m_v1);};

    //!Operateur <
    inline bool operator<(const T1& v1){
                return (m_v1<v1);};

    //!Operateur <=
    inline bool operator<=(const CPair<T1,T2>& Source){
                return (m_v1<=Source.m_v1);};

    //!Operateur <=
    inline bool operator<=(const T1& v1){
                return (m_v1<=v1);};

    //!Operateur >
    inline bool operator>(const CPair<T1,T2>& Source){
                return (m_v1>Source.m_v1);};

    //!Operateur >
    inline bool operator>(const T1& v1){
                return (m_v1>v1);};

    //!Operateur >=
    inline bool operator>=(const CPair<T1,T2>& Source){
                return (m_v1>=Source.m_v1);};

    //!Operateur >=
    inline bool operator>=(const T1& v1){
                return (m_v1>=v1);};

    //!Operateur <<
    /*!
       \brief Cette operateur imprime le mapping
       \param o La sortie d'impression (ecran ou fichier)
       \param Source Le mot imprimer
       \return L'impression
    */
    friend inline std::ostream & operator<<(std::ostream & o,const CPair<T1,T2>& Source){
            /*
            o << Source.m_v1 << "\n";
            o << Source.m_v2;
            */
            o << Source.m_v1 << " : " << Source.m_v2;
            return o;};

};

#endif // !defined(CPAIR_H)
