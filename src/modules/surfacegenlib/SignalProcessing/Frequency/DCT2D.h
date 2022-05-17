#if !defined(CDCT2D_H)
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
#define CDCT2D_H

#pragma once

#include "DCT1D.h"
#include "../../Math/Matrix.h"

#include "../../Thread/Thread.h"

template <typename T>
class CDCT2DT : public CThread
{
//Variables internes
protected:
    const CMatrix<T>* m_pDataIn;                    /*!<Le pointeur sur les donnees d'entree.*/
    CMatrix<T>* m_pDataOut;                         /*!<Le pointeur sur les donnees de sortie.*/
    size_t m_IDT;                                   /*!<L'ID du thread.*/
    size_t m_NumT;                                  /*!<Le nombre de thread.*/
    bool m_RowCol;                                  /*!<Indicateur sur les lignes ou les colonnes.*/

    CDCT1D<T> m_CDCT;                               /*!<Le module pour faire les calculs de DCT.*/
//Fonctions internes
protected:
    void ToDo(){
            CArray1D<T> sig;
            if(m_RowCol)//DCT suivant les lignes
                for(size_t r=this->m_IDT; r<m_pDataIn->GetSizeRow(); r+=this->m_NumT)
                {
                    m_pDataIn->GetRow(r,sig);
                    m_pDataOut->SetRow(r,this->m_CDCT.DCT(sig));
                }
            else//DCT suivant les colonnes
                for(size_t c=this->m_IDT; c<m_pDataIn->GetSizeCol(); c+=this->m_NumT)
                {
                    m_pDataOut->GetCol(c,sig);
                    m_pDataOut->SetCol(c,this->m_CDCT.DCT(sig));
                }
            };

    CDCT2DT(){};

//Fonctions externes
public:
    //!Le construteur.
    /*!
        \param pDataIn Le pointeur sur les donnees d'entree.
        \param pDataOut Le pointeur sur les donnees de sortie.
        \param id L'ID du thread qui permet de selectionner les pixels a calculer.
        \param numt Le nombre de threads.
        \param rowcol La DCT suivant les lignes ou les colonnes.
    */
    CDCT2DT(const CMatrix<T>* pDataIn,
            CMatrix<T>* pDataOut,
            size_t id, size_t numt,
            bool rowcol=true){
            this->m_pDataIn=pDataIn;
            this->m_pDataOut=pDataOut;
            this->m_IDT=id;
            this->m_NumT=numt;
            this->m_RowCol=rowcol;};

      virtual ~CDCT2DT(){};

      //!Fonction pour choisir la DCT suivant les lignes ou les colonnes.
      void SetRowCol(bool rc){
                this->m_RowCol=rc;};
};

template <typename T>
class CiDCT2DT : public CThread
{
//Variables internes
protected:
    const CMatrix<T>* m_pDataIn;                    /*!<Le pointeur sur les donnees d'entree.*/
    CMatrix<T>* m_pDataOut;                       /*!<Le pointeur sur les donnees de sortie.*/
    size_t m_IDT;                                   /*!<L'ID du thread.*/
    size_t m_NumT;                                  /*!<Le nombre de thread.*/
    bool m_RowCol;                                  /*!<Indicateur sur les lignes ou les colonnes.*/

    CDCT1D<T> m_CDCT;                               /*!<Le module pour faire les calculs de DCT suivant les lignes.*/

//Fonctions internes
protected:
    void ToDo(){
            CArray1D<T> sig;
            if(m_RowCol)//DCT suivant les lignes
                for(size_t r=this->m_IDT; r<m_pDataIn->GetSizeRow(); r+=this->m_NumT)
                {
                    m_pDataIn->GetRow(r,sig);
                    m_pDataOut->SetRow(r,this->m_CDCT.iDCT(sig));
                }
            else//DCT suivant les colonnes
                for(size_t c=this->m_IDT; c<m_pDataIn->GetSizeCol(); c+=this->m_NumT)
                {
                    m_pDataOut->GetCol(c,sig);
                    m_pDataOut->SetCol(c,this->m_CDCT.iDCT(sig));
                }
            };

    CiDCT2DT(){};

//Fonctions externes
public:
    //!Le construteur.
    /*!
        \param pDataIn Le pointeur sur les donnees d'entree.
        \param pDataOut Le pointeur sur les donnees de sortie.
        \param id L'ID du thread qui permet de selectionner les pixels a calculer.
        \param numt Le nombre de threads.
        \param rowcol La DCT suivant les lignes ou les colonnes.
    */
    CiDCT2DT(const CMatrix<T>* pDataIn,
            CMatrix<T>* pDataOut,
            size_t id, size_t numt,
            bool rowcol=true){
            this->m_pDataIn=pDataIn;
            this->m_pDataOut=pDataOut;
            this->m_IDT=id;
            this->m_NumT=numt;
            this->m_RowCol=rowcol;};

      virtual ~CiDCT2DT(){};

      //!Fonction pour choisir la fft suivant les lignes ou les colonnes.
      void SetRowCol(bool rc){
                this->m_RowCol=rc;};
};


template <typename T>
class CDCT2D
{
//Variables internes
protected:

//Fonctions internes
protected:

//Fonctions externes
public:
    //!Le constructeur
    CDCT2D() {};

    //!Fonction pour calculer la DCT d'une matrice.
    /*!
        \param matrix la matrice a transformer. Il peut �tre de type int, float, double...
        \return La matrice de sortie.
    */
    CMatrix<T> DCT(const CMatrix<T>& matrix){
                CMatrix<T> mout(matrix.GetSize());
                //DCT suivant les lignes
                CArray1D<T> sig;
                CDCT1D<T> cdct;
                for(size_t r=0; r<matrix.GetSizeRow(); r++)
                {
                    matrix.GetRow(r,sig);
                    mout.SetRow(r,cdct.DCT(sig));
                }
                //DCT suivant les colonnes
                for(size_t c=0; c<matrix.GetSizeCol(); c++)
                {
                    mout.GetCol(c,sig);
                    mout.SetCol(c,cdct.DCT(sig));
                }
                return mout;};

    //!Fonction pour calculer la DCT inverse d'une matrice.
    /*!
        \param matrix la matrice a transformer. Il peut �tre de type CComplex, int, float, double...
        \return La matrice de sortie.
    */
    CMatrix<T> iDCT(const CMatrix<T>& matrix){
                CMatrix<T> mout(matrix.GetSize());
                //DCT suivant les lignes
                CArray1D<T> sig;
                CDCT1D<T> cdct;
                for(size_t r=0; r<matrix.GetSizeRow(); r++)
                {
                    matrix.GetRow(r,sig);
                    mout.SetRow(r,cdct.iDCT(sig));
                }
                //DCT suivant les colonnes
                for(size_t c=0; c<matrix.GetSizeCol(); c++)
                {
                    mout.GetCol(c,sig);
                    mout.SetCol(c,cdct.iDCT(sig));
                }
                return mout;};

    //!Fonction pour calculer la DCT d'une matrice (version multithread).
    /*!
        \param matrix la matrice a transformer. Il peut �tre de type CComplex, int, float, double...
        \param nmt Le nombre de thread pour le calcul.
        \return La matrice de sortie.
    */
    CMatrix<T> DCTMT(const CMatrix<T>& matrix, size_t nmt=2){
                CMatrix<T> mout(matrix.GetSize());
                CArray1D<CDCT2DT<T>*> tdct(nmt);
                for(size_t t=0; t<nmt; t++)//Suivant les lignes
                {
                    tdct(t)= BB_NEW CDCT2DT<T>(&matrix,&mout,t,nmt);
                    tdct(t)->RunThread();
                }
                for(size_t t=0; t<nmt; t++)
                    tdct(t)->WaitThread();
                for(size_t t=0; t<nmt; t++)//Suivant les colonnes
                {
                    tdct(t)->SetRowCol(false);
                    tdct(t)->RunThread();
                }
                for(size_t t=0; t<nmt; t++)
                {
                    tdct(t)->WaitThread();
                    BB_DELETE tdct(t);
                }
                return mout;};

    //!Fonction pour calculer la DCT inverse d'une matrice (version multithread).
    /*!
        \param matrix la matrice a transformer. Il peut �tre de type CComplex, int, float, double...
        \param nmt Le nombre de thread pour le calcul.
        \return La matrice de sortie.
    */
    CMatrix<T> iDCTMT(const CMatrix<T>& matrix, size_t nmt=2){
                CMatrix<T> mout(matrix.GetSize());
                CArray1D<CiDCT2DT<T>*> tdct(nmt);
                for(size_t t=0; t<nmt; t++)//Suivant les lignes
                {
                    tdct(t)= BB_NEW CiDCT2DT<T>(&matrix,&mout,t,nmt);
                    tdct(t)->RunThread();
                }
                for(size_t t=0; t<nmt; t++)
                    tdct(t)->WaitThread();

                for(size_t t=0; t<nmt; t++)//Suivant les colonnes
                {
                    tdct(t)->SetRowCol(false);
                    tdct(t)->RunThread();
                }
                for(size_t t=0; t<nmt; t++)
                {
                    tdct(t)->WaitThread();
                    BB_DELETE tdct(t);
                }
                return mout;};

};


#endif // !defined(CDCT2D_H)
