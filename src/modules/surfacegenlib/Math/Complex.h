#if !defined(CCOMPLEX_H)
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
#define CCOMPLEX_H

#pragma once

#include <math.h>

#include "../BBAssert.h"

//!Une classe pour gerer des complexes.
template <typename T>
class CComplex
{
protected:
      T m_Real;    /*!< Partie reelle du complexe*/
      T m_Im;      /*!< Partie imaginaire du complexe*/
public:
       //!Definition d'un j complexe.
       static const CComplex<T> J_COMPLEX;

       //!Le constructeur simple
       CComplex(){
                   m_Real = T(0);
                   m_Im = T(0);};

       //!Le constructeur avec initialisation
       /*!
          \param Real La valeur de la partie reelle du nombre complexe
          \param Im La valeur de la partie imaginaire du nombre complexe
       */
       CComplex(const T& Real, const T& Im=T(0)){
                       m_Real = Real;
                       m_Im = Im;};

       //!Le constructeur avec initialisation
       /*!
         \param C Un complexe pour l'inialisation
       */
       CComplex(const CComplex& C){
                       m_Real = C.m_Real;
                       m_Im = C.m_Im;};

       //!Le destructeur
       ~CComplex(){
                    };

       //!Fonction pour obtenir la partie reelle
       /*!
         \return La valeur de la partie reelle du complexe
       */
        inline const T& GetReal() const{
                    return m_Real;};

        inline const T& Real() const{
                    return m_Real;};

        inline T& GetReal() {
                    return m_Real;};

        inline T& Real() {
                    return m_Real;};

       //!Fonction pour obtenir la partie imaginaire
       /*!
         \return La valeur de la partie imaginaire du complexe
       */
        inline const T& GetIm() const{
                    return m_Im;};

        inline const T& Im() const{
                    return m_Im;};

        inline T& GetIm() {
                    return m_Im;};

        inline T& Im() {
                    return m_Im;};

        //!Fonction pour fixer la partie reelle
        /*!
           \param Real La valeur de la partie reelle
        */
        inline void SetReal(const T& Real){
                m_Real = Real;};

        inline void Real(const T& Real){
                m_Real= Real;};

        //!Fonction pour fixer la partie imaginaire
        /*!
           \param Im La valeur de la partie imaginaire
        */
        inline void SetIm(const T& Im){
                m_Im = Im;};

        inline void Im(const T& Im){
                m_Im= Im;};


        //!Fonction pour fixer la valeur du complexe
        /*!
           \param C La valeur du complexe
        */
        void Set(const CComplex& C){
               m_Real = C.Real();
               m_Im = C.Im();};

        //!Fonction pour fixer la partie reelle et imaginaire du complexe
        /*!
          \param Real La valeur de la partie reelle du nombre complexe
          \param Im La valeur de la partie imaginaire du nombre complexe
       */
        void Set(const T& Real, const T& Im){
                 m_Real = Real;
                 m_Im = Im;};

        //!Operateur de recopie
        /*!
          \param Source Le complexe source a recopier
          \return La recopie de source
        */
        CComplex& operator=(const CComplex& Source){
                      if( this == &Source) return *this; //Cas de l'auto-affectation
                      this->m_Real = Source.m_Real;
                      this->m_Im = Source.m_Im;
                      return *this;};

        //!Operateur de recopie
        /*!
          \param Source Le reel source a recopier
          \return La recopie de source
        */
        CComplex& operator=(const T& Source){
                      this->m_Real = Source;
                      this->m_Im = T(0);
                      return *this;};


        //!Operateur de conversion
        inline operator T() const{
                return this->m_Real;};

        //!L'operateur [].
        /*!
           \param c La coordonnees numero c (0: reelle, 1: imaginaire).
        */
        T& operator[](const int c){
                            BB_ASSERT(c < 2 && c >= 0);
                            if(c==0)
                                return this->m_Real;
                            else
                                 return this->m_Im;};

        //!L'operateur [].
        /*!
           \param c La coordonnees numero c (0: reelle, 1: imaginaire).
        */
        T operator[](const int c) const{
                            BB_ASSERT(c < 2 && c >= 0);
                            if(c==0)
                                return this->m_Real;
                            else
                                 return this->m_Im;};


        //!Operateur multiplication
        /*!
           \param Source Le complexe a multiplier a la classe
           \return Le complexe resultat de la multiplication
        */
        CComplex& operator*=(const CComplex& Source){
                     T temp = m_Real*Source.Im()+Source.Real()*m_Im;
                     m_Real = m_Real*Source.Real()-m_Im*Source.Im();
                     m_Im = temp;
                     return *this;};

        //!Operateur multiplication
        /*!
           \param S Le reelle a multiplier a la classe
           \return Le complexe resultat de la multiplication (reelle et imaginaire sont multiplies par fS)
        */
        CComplex& operator*=(const T& S){
                   m_Real = m_Real*S;
                   m_Im = m_Im*S;
                   return *this;};

        //!Operateur de multiplication
        /*!
            \param C Un complexe.
        */
        CComplex operator*(const CComplex& C){
                    CComplex Co(*this);
                    Co*=C;
                    return Co;};

        //!Operateur de multiplication
        /*!
            \param S Le reelle a multiplier a la classe
        */
        CComplex operator*(const T& S){
                    CComplex Co(*this);
                    Co*=S;
                    return Co;};

	    //!Operateur multiplication
        /*!
           \param S Un reelle
           \param C1 Un complexe
           \return Le complexe resultat de la multiplication (C*fS)+(jC*fS)
        */
  	    friend CComplex operator*(const T& S, const CComplex& C1){
                        CComplex Cout(C1);
                         return (Cout*=S);};

        //!Operateur division
        /*!
           \param Source Le complexe a multiplier a la classe
           \return Le complexe resultat de la division
        */
        CComplex& operator/=(const CComplex& Source){
                    T div=T(1)/(Source.Real()*Source.Real()+Source.Im()*Source.Im());
                    CComplex C(Source.Real(),-Source.Im());
                    (*this)*=C;
                    (*this)*=div;
                     return *this;};

        //!Operateur division
        /*!
           \param S Le reelle a multiplier a la classe
           \return Le complexe resultat de la division (reelle et imaginaire sont divises par fS)
        */
        CComplex& operator/=(const T& S){
                   m_Real = m_Real/S;
                   m_Im = m_Im/S;
                   return *this;};

        //!Operateur de division
        /*!
            \param C Un complexe.
        */
        CComplex operator/(const CComplex& C){
                    CComplex Co(*this);
                    Co/=C;
                    return Co;};

        //!Operateur de division
        /*!
            \param S Le reelle a multiplier a la classe
        */
        CComplex operator/(const T& S){
                    CComplex Co(*this);
                    Co/=S;
                    return Co;};

	    //!Operateur division
        /*!
           \param S Un reelle
           \param C1 Un complexe
           \return Le complexe resultat de la division (C*fS)+(jC*fS)
        */
  	    friend CComplex operator/(const T& S, const CComplex& C1){
                        T div=T(1)/(C1.Real()*C1.Real()+C1.Im()*C1.Im());
                        CComplex C(C1.Real()*div,-C1.Im()*div);
                         return (C*=S);};

        //!Operateur addition
        /*!
           \param Source Le complexe a additionner a la classe
           \return Le complexe resultat de l'addition
        */
        CComplex& operator+=(const CComplex& Source){
                   m_Real = m_Real+Source.Real();
                   m_Im = m_Im+Source.Im();
                   return *this;};

        //!Operateur addition
        /*!
           \param Source Le reelle a additionner a la classe
           \return Le complexe resultat de l'addition
        */
        CComplex& operator+=(const T& Source){
                   m_Real = m_Real+Source;
                   return *this;};

        //!Operateur de addition
        /*!
            \param C Un complexe.
        */
        CComplex operator+(const CComplex& C){
                    CComplex Co(*this);
                    Co+=C;
                    return Co;};

        //!Operateur de addition
        /*!
            \param S Le reelle a additionner a la classe
        */
        CComplex operator+(const T& S){
                    CComplex Co(*this);
                    Co+=S;
                    return Co;};


	    //!Operateur addition
        /*!
           \param S Un reel
           \param C Un complexe
           \return Le complexe resultat de l'addition S+C
        */
     	friend CComplex operator+(const T& S,const CComplex& C){
                         CComplex Cout(C);
                         return (Cout+=S);};


        //!Operateur soustraction
        /*!
           \param Source Le complexe a additionner a la classe
           \return Le complexe resultat de la soustraction
        */
        CComplex& operator-=(const CComplex& Source){
                   m_Real = m_Real-Source.Real();
                   m_Im = m_Im-Source.Im();
                   return *this;};

        //!Operateur soustraction
        /*!
           \param Source Le reelle a additionner a la classe
           \return Le complexe resultat de la soustraction
        */
        CComplex& operator-=(const T& Source){
                   m_Real = m_Real-Source;
                   return *this;};

        //!Operateur de soustraction
        /*!
            \param C Un complexe.
        */
        CComplex operator-(const CComplex& C){
                    CComplex Co(*this);
                    Co-=C;
                    return Co;};

        //!Operateur de soustraction
        /*!
            \param S Le reelle a soustraire a la classe
        */
        CComplex operator-(const T& S){
                    CComplex Co(*this);
                    Co-=S;
                    return Co;};


	    //!Operateur soustraction
        /*!
           \param S Un reel
           \param C Un complexe
           \return Le complexe resultat de la soustraction S+C
        */
     	friend CComplex operator-(const T& S,const CComplex& C){
                         CComplex Cout(S-C.Real(),-C.Im());
                         return Cout;};

        //!Fonction pour obtenir le conjugue
        inline void Conj(){
                this->Im()=-this->Im();};

        inline CComplex Conjugate() {
                    return CComplex(m_Real,-m_Im);};

        //!Fonction pour obtenir la norme
        inline T Norm() const{
                return sqrt(this->Im()*this->Im()+this->Real()*this->Real());};

      	//!Operateur egalite
      	/*!
      	   \param Source Le complexe a comparer a la classe
      	   \result Le resultat de la comparaison (true: =, false: !=)
   	   */
       	bool operator==(const CComplex& Source){
             if(Source.Im() == m_Im && Source.Real() == m_Real)
                 return true;
             else
                 return false;};

        //!Operateur difference
      	/*!
      	   \param Source Le complexe a comparer a la classe
      	   \result Le resultat de la comparaison (true: !=, false: ==)
   	   */
       	bool operator!=(const CComplex& Source){
             if(Source.Im() != m_Im || Source.Real() != m_Real)
                 return true;
             else
                 return false;};

        //!Operateur <<
        /*!
        \brief Cette operateur imprime le comlexe
        \param o La sortie d'impression (ecran ou fichier)
        \param Source Le complexe imprimer
        \return L'impression
        */
        friend std::ostream & operator<<(std::ostream & o,const CComplex& Source){
            if(Source.Im() < 0.0)
                      o << Source.Real() << Source.Im() << "j";
             else



                      o << Source.Real() << "+" << Source.Im() << "j";
            return o;};
};

template <typename T>
const CComplex<T> CComplex<T>::J_COMPLEX(T(0),T(1));

//!Fonction pour calculer exp(c) ou c est un complexe.
template <typename T>
inline CComplex<T> exp(const CComplex<T>& c){
    T r=exp(c.Real());
    CComplex<T> co(cos(c.Im()),sin(c.Im()));
    return (co*r);};

///Definitions
typedef CComplex<float>             CComplexf;
typedef CComplex<double>            CComplexd;
typedef CComplex<char>              CComplexc;
typedef CComplex<unsigned char>     CComplexuc;
typedef CComplex<int>               CComplexi;
typedef CComplex<unsigned int>      CComplexui;

#endif // !defined(CCOMPLEX_H)
