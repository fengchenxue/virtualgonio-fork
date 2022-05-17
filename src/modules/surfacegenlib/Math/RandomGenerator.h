#if !defined(CRANDOMGENERATOR_H)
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
#define CRANDOMGENERATOR_H

#pragma once

#include <math.h>

/*!\brief Une classe pour la generation de valeur aleatoire.*/
template <typename T>
class CRandomGenerator
{
//Les variables
protected:
          long m_MSEED;   /*!<Variable pour le generateur de nombre aleatoire uniforme.*/
          long m_MBIG;    /*!<Variable pour le generateur de nombre aleatoire uniforme.*/
          double m_FAC;     /*!<Variable pour le generateur de nombre aleatoire uniforme.*/
          bool m_bInitUniformGenerator;  /*!<Variable pour l'initialisation du generateur de nombre aleatoire uniforme.*/
          enum
          {
              m_SHUFFLE = 56,
              m_LSHUFFLE = 55
          };

//Les fonctions privees
protected:
       //!Fonction pour generer un nombre aletoire de loi uniforme.
       /*!
          \brief Cette fonction s'inspire de "numerical recipes in c" a la page 283. Elle retourne une valeur aleatoire
          comprise entre 0.0 et 1.0.
          \param seed La valeur pour initialiser le depart.
          \return La fonction retourne la premiere valeur de la serie de nombre aleatoire si m_bInitUniformGenerator est a 1 ou continue la serie.
       */
       double GetRandomUniformValue(long seed){
                    static int inext, inextp;
                    static long ma[m_SHUFFLE];
                    static int testInst=0;

                    long mj,mk;
                    int ii;

                    if(m_bInitUniformGenerator || testInst ==0)
                    {
                         testInst = 1;
                         mj = m_MSEED - (seed < 0 ? -seed : seed);

                         mj = (long)mj % (long)m_MBIG;
                         ma[m_LSHUFFLE] = mj;
                         mk = 1;

                         for(int i=1; i<=54; i++)
                         {
                             ii = (21*i) % m_LSHUFFLE;
                             ma[ii] = mk;
                             mk = mj - mk;

                             if(mk < 0.0)
                                   mk += m_MBIG;

                             mj = ma[ii];
                         }

                         for(int k=1; k<=4; k++)
                                 for(int i=1; i<m_LSHUFFLE; i++)
                                 {
                                         ma[i] -= ma[1+(i+30)%m_LSHUFFLE];
                                         if(ma[i] < 0.0)
                                                  ma[i] += m_MBIG;
                                 }
                         inext = 0;
                         inextp = 31;
                         m_bInitUniformGenerator=false;
                    }
                    if(++inext == m_SHUFFLE)
                               inext = 1;
                    if(++inextp == m_SHUFFLE)
                                inextp = 1;

                    mj = ma[inext] - ma[inextp];

                    if(mj<0.0)
                              mj+=m_MBIG;

                    ma[inext] = mj;

                    return double(mj*m_FAC);};

       //!Fonction pour generer un nombre aleatoire de loi normale.
       /*!
          \brief Cette fonction s'inspire de "numerical recipes in c" a la page 290. Elle retourne une valeur aleatoire
          comprise entre 0.0 et 1.0.
          \return Une valeur aleatoire de loi normale.
       */
       double GetRandomNormalValue(){
                                     static bool GenNew = true;
                                     static double SecondRand;

                                     double FirstRand, Ran1, Ran2, RanMag;
                                     if(GenNew == true)
                                     {
                                        do
                                        {
                                            Ran1 = 2.0 * GetRandomUniformValue(-1) - 1.0;
                                            Ran2 = 2.0 * GetRandomUniformValue(-1) - 1.0;

                                            RanMag = Ran1 * Ran1 + Ran2 * Ran2;
                                        }
                                        while(RanMag >= 1.0);
                                        FirstRand = sqrt(-2.0*log(RanMag)/RanMag);
                                        SecondRand = Ran1*FirstRand;
                                        GenNew = false;

                                        return (Ran2*FirstRand);
                                     }
                                     else
                                     {
                                         GenNew = true;
                                         return SecondRand;
                                     }
                                     };


//Les fonction publiques
public:
       //!Le constructeur simple
       CRandomGenerator() {
                         m_MBIG = 1000000000;
                         m_MSEED = 161803398;
                         m_FAC = 1.0/double(m_MBIG);
                         m_bInitUniformGenerator=false;};

        CRandomGenerator(long seedinit) {
                         m_MBIG = 1000000000;
                         m_MSEED = seedinit;
                         m_FAC = 1.0/double(m_MBIG);
                         m_bInitUniformGenerator=false;};

       //!Le destructeur simple
       virtual ~CRandomGenerator() {};

       //!Fonction pour activer l'initialisation du generateur.
       void Initialize(){
            m_bInitUniformGenerator=true;};


       //!Fonction pour obtenir une valeur d'une serie de nombre aleatoire de loi uniforme comprise entre deux bornes.
       /*!
          \param Vmin La valeur minimale de la serie de nombre aleatoire.
          \param Vmax La valeur maximale de la serie de nombre aleatoire.
          \return La valeur aleatoire d'une serie de nombre aleatoire de loi uniforme.
       */
       T GetUniform(const T Vmin, const T Vmax){
                                 double range = double(Vmax-Vmin);
                                 return Vmin+T(range*GetRandomUniformValue(-1));};

       //!Fonction pour obtenir une valeur d'une serie de nombre aleatoire de loi normale.
       /*!
          \param ET L'ecart type de la serie.
          \param Mean La moyenne de la serie.
          \return La valeur aleatoire d'une de nombre aleatoire de loi normale.
       */
       T GetNormal(const T ET, const T Mean){
                                return (ET*T(GetRandomNormalValue())+Mean);};

};

#endif // !defined(CRANDOMGENERATOR_H)
