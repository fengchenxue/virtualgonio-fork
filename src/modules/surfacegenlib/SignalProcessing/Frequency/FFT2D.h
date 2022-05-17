#if !defined(CFFT2D_H)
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
#define CFFT2D_H

#pragma once

#include "FFT1D.h"
#include "../../Math/Matrix.h"

#include "../../Thread/Thread.h"

template <typename Tin, typename Tout>
class CFFT2DT : public CThread
{
//Variables internes
protected:
    const CMatrix<Tin>* m_pDataIn;                  /*!<Le pointeur sur les donnees d'entree.*/
    CMatrix<CComplex<Tout> >* m_pDataOut;           /*!<Le pointeur sur les donnees de sortie.*/
    size_t m_IDT;                                   /*!<L'ID du thread.*/
    size_t m_NumT;                                  /*!<Le nombre de thread.*/
    bool m_RowCol;                                  /*!<Indicateur sur les lignes ou les colonnes.*/

    CFFT1D<Tin,Tout> m_CFFTr;                        /*!<Le module pour faire les calculs de FFT suivant les lignes.*/
    CFFT1D<CComplex<Tout>,Tout> m_CFFTc;             /*!<Le module pour faire les calculs de FFT suivant les colonnes.*/
//Fonctions internes
protected:
    void ToDo(){
            if(m_RowCol)//FFT suivant les lignes
            {
                CArray1D<Tin> sig;
                for(size_t r=this->m_IDT; r<m_pDataIn->GetSizeRow(); r+=this->m_NumT)
                {
                    m_pDataIn->GetRow(r,sig);
                    m_pDataOut->SetRow(r,this->m_CFFTr.FFT(sig));
                }
            }
            else//FFT suivant les colonnes
            {
                CArray1D<CComplex<Tout> > sig;
                for(size_t c=this->m_IDT; c<m_pDataIn->GetSizeCol(); c+=this->m_NumT)
                {
                    m_pDataOut->GetCol(c,sig);
                    m_pDataOut->SetCol(c,this->m_CFFTc.FFT(sig));
                }
            }};

    CFFT2DT(){};

//Fonctions externes
public:
    //!Le construteur.
    /*!
        \param pDataIn Le pointeur sur les donnees d'entree.
        \param pDataOut Le pointeur sur les donnees de sortie.
        \param id L'ID du thread qui permet de selectionner les pixels a calculer.
        \param numt Le nombre de threads.
        \param rowcol La fft suivant les lignes ou les colonnes.
    */
    CFFT2DT(const CMatrix<Tin>* pDataIn,
            CMatrix<CComplex<Tout> >* pDataOut,
            size_t id, size_t numt,
            bool rowcol=true){
            this->m_pDataIn=pDataIn;
            this->m_pDataOut=pDataOut;
            this->m_IDT=id;
            this->m_NumT=numt;
            this->m_RowCol=rowcol;};

      virtual ~CFFT2DT(){};

      //!Fonction pour choisir la fft suivant les lignes ou les colonnes.
      void SetRowCol(bool rc){
                this->m_RowCol=rc;};
};

template <typename Tin, typename Tout>
class CiFFT2DT : public CThread
{
//Variables internes
protected:
    const CMatrix<Tin>* m_pDataIn;                  /*!<Le pointeur sur les donnees d'entree.*/
    CMatrix<CComplex<Tout> >* m_pDataOut;           /*!<Le pointeur sur les donnees de sortie.*/
    size_t m_IDT;                                   /*!<L'ID du thread.*/
    size_t m_NumT;                                  /*!<Le nombre de thread.*/
    bool m_RowCol;                                  /*!<Indicateur sur les lignes ou les colonnes.*/

    CFFT1D<Tin,Tout> m_CFFTr;                        /*!<Le module pour faire les calculs de FFT suivant les lignes.*/
    CFFT1D<CComplex<Tout>,Tout> m_CFFTc;             /*!<Le module pour faire les calculs de FFT suivant les colonnes.*/

//Fonctions internes
protected:
    void ToDo(){
            if(m_RowCol)//FFT suivant les lignes
            {
                CArray1D<Tin> sig;
                for(size_t r=this->m_IDT; r<m_pDataIn->GetSizeRow(); r+=this->m_NumT)
                {
                    m_pDataIn->GetRow(r,sig);
                    m_pDataOut->SetRow(r,this->m_CFFTr.iFFT(sig));
                }
            }
            else//FFT suivant les colonnes
            {
                CArray1D<CComplex<Tout> > sig;
                for(size_t c=this->m_IDT; c<m_pDataIn->GetSizeCol(); c+=this->m_NumT)
                {
                    m_pDataOut->GetCol(c,sig);
                    m_pDataOut->SetCol(c,this->m_CFFTc.iFFT(sig));
                }
            }};

    CiFFT2DT(){};

//Fonctions externes
public:
    //!Le construteur.
    /*!
        \param pDataIn Le pointeur sur les donnees d'entree.
        \param pDataOut Le pointeur sur les donnees de sortie.
        \param id L'ID du thread qui permet de selectionner les pixels a calculer.
        \param numt Le nombre de threads.
        \param rowcol La fft suivant les lignes ou les colonnes.
    */
    CiFFT2DT(const CMatrix<Tin>* pDataIn,
            CMatrix<CComplex<Tout> >* pDataOut,
            size_t id, size_t numt,
            bool rowcol=true){
            this->m_pDataIn=pDataIn;
            this->m_pDataOut=pDataOut;
            this->m_IDT=id;
            this->m_NumT=numt;
            this->m_RowCol=rowcol;};

      virtual ~CiFFT2DT(){};

      //!Fonction pour choisir la fft suivant les lignes ou les colonnes.
      void SetRowCol(bool rc){
                this->m_RowCol=rc;};
};


template <typename Tin, typename Tout>
class CFFT2D
{
//Variables internes
protected:

//Fonctions internes
protected:

//Fonctions externes
public:
    //!Le constructeur
    CFFT2D() {};

    //!Fonction pour calculer la FFT d'une matrice.
    /*!
        \param matrix la matrice a transformer. Il peut �tre de type CComplex, int, float, double...
        \return La matrice de sortie de type CComplex<float> ou CComplex<double> en fonction de Tout.
    */
    CMatrix<CComplex<Tout> > FFT(const CMatrix<Tin>& matrix){
                CMatrix<CComplex<Tout> > mout(matrix.GetSize());
                //FFT suivant les lignes
                CArray1D<Tin> sigr;
                CFFT1D<Tin,Tout> cfftr;
                for(size_t r=0; r<matrix.GetSizeRow(); r++)
                {
                    matrix.GetRow(r,sigr);
                    mout.SetRow(r,cfftr.FFT(sigr));
                }
                //FFT suivant les colonnes
                CArray1D<CComplex<Tout> > sigc;
                CFFT1D<CComplex<Tout>,Tout> cfftc;
                for(size_t c=0; c<matrix.GetSizeCol(); c++)
                {
                    mout.GetCol(c,sigc);
                    mout.SetCol(c,cfftc.FFT(sigc));
                }
                return mout;};

    //!Fonction pour calculer la FFT inverse d'une matrice.
    /*!
        \param matrix la matrice a transformer. Il peut �tre de type CComplex, int, float, double...
        \return La matrice de sortie de type CComplex<float> ou CComplex<double> en fonction de Tout.
    */
    CMatrix<CComplex<Tout> > iFFT(const CMatrix<Tin>& matrix){
                CMatrix<CComplex<Tout> > mout(matrix.GetSize());
                //FFT suivant les lignes
                CArray1D<Tin> sigr;
                CFFT1D<Tin,Tout> cfftr;
                for(size_t r=0; r<matrix.GetSizeRow(); r++)
                {
                    matrix.GetRow(r,sigr);
                    mout.SetRow(r,cfftr.iFFT(sigr));
                }
                //FFT suivant les colonnes
                CArray1D<CComplex<Tout> > sigc;
                CFFT1D<CComplex<Tout>,Tout> cfftc;
                for(size_t c=0; c<matrix.GetSizeCol(); c++)
                {
                    mout.GetCol(c,sigc);
                    mout.SetCol(c,cfftc.iFFT(sigc));
                }
                return mout;};

    //!Fonction pour calculer la FFT d'une matrice (version multithread).
    /*!
        \param matrix la matrice a transformer. Il peut �tre de type CComplex, int, float, double...
        \param nmt Le nombre de thread pour le calcul.
        \return La matrice de sortie de type CComplex<float> ou CComplex<double> en fonction de Tout.
    */
    CMatrix<CComplex<Tout> > FFTMT(const CMatrix<Tin>& matrix, size_t nmt=2){
                CMatrix<CComplex<Tout> > mout(matrix.GetSize());
                CArray1D<CFFT2DT<Tin,Tout>*> tfft(nmt);
                for(size_t t=0; t<nmt; t++)//Suivant les lignes
                {
                    tfft(t)= BB_NEW CFFT2DT<Tin,Tout>(&matrix,&mout,t,nmt);
                    tfft(t)->RunThread();
                }

                for(size_t t=0; t<nmt; t++)
                    tfft(t)->WaitThread();
                for(size_t t=0; t<nmt; t++)//Suivant les colonnes
                {
                    tfft(t)->SetRowCol(false);
                    tfft(t)->RunThread();
                }
                for(size_t t=0; t<nmt; t++)
                {
                    tfft(t)->WaitThread();
                    BB_DELETE tfft(t);
                }
                return mout;};

    //!Fonction pour calculer la FFT inverse d'une matrice (version multithread).
    /*!
        \param matrix la matrice a transformer. Il peut �tre de type CComplex, int, float, double...
        \param nmt Le nombre de thread pour le calcul.
        \return La matrice de sortie de type CComplex<float> ou CComplex<double> en fonction de Tout.
    */
    CMatrix<CComplex<Tout> > iFFTMT(const CMatrix<Tin>& matrix, size_t nmt=2){
                CMatrix<CComplex<Tout> > mout(matrix.GetSize());
                CArray1D<CiFFT2DT<Tin,Tout>*> tfft(nmt);
                for(size_t t=0; t<nmt; t++)//Suivant les lignes
                {
                    tfft(t)= BB_NEW CiFFT2DT<Tin,Tout>(&matrix,&mout,t,nmt);
                    tfft(t)->RunThread();
                }
                for(size_t t=0; t<nmt; t++)
                    tfft(t)->WaitThread();

                for(size_t t=0; t<nmt; t++)//Suivant les colonnes
                {
                    tfft(t)->SetRowCol(false);
                    tfft(t)->RunThread();
                }
                for(size_t t=0; t<nmt; t++)
                {
                    tfft(t)->WaitThread();
                    BB_DELETE tfft(t);
                }
                return mout;};

        //!Fonction pour centrer la frequence nulle pour la transformee.
        CMatrix<CComplex<Tout> > Shift(const CMatrix<CComplex<Tout> >& matrix){
                    CMatrix<CComplex<Tout> > matout(matrix.GetSize());
                    size_t nr=matrix.GetSizeRow();
                    size_t nc=matrix.GetSizeCol();
                    size_t nr2=nr/2,nc2=nc/2;
                    for(size_t r=0; r<nr; r++)
                        for(size_t c=0; c<nc; c++)
                        {
                            //size_t kr=(r+nr2)%nr;
                            size_t kr=r+nr2;
                            if(kr>=nr) kr-=nr;
                            //size_t kc=(c+nc2)%nc;
                            size_t kc=c+nc2;
                            if(kc>=nc) kc-=nc;
                            matout(kr,kc)=matrix(r,c);
                        }
                    return matout;};

        //!Fonction pour centrer la frequence nulle pour la transformee.
        CMatrix<CComplex<Tout> > iShift(const CMatrix<CComplex<Tout> >& matrix){
                    CMatrix<CComplex<Tout> > matout(matrix.GetSize());
                    size_t nr=matrix.GetSizeRow();
                    size_t nc=matrix.GetSizeCol();
                    size_t nr2=(nr+1)/2,nc2=(nc+1)/2;
                    for(size_t r=0; r<nr; r++)
                        for(size_t c=0; c<nc; c++)
                        {
                            //size_t kr=(r+nr2)%nr;
                            size_t kr=r+nr2;
                            if(kr>=nr) kr-=nr;
                            //size_t kc=(c+nc2)%nc;
                            size_t kc=c+nc2;
                            if(kc>=nc) kc-=nc;
                            matout(kr,kc)=matrix(r,c);
                        }
                    return matout;};
};


#endif // !defined(CFFT2D_H)
