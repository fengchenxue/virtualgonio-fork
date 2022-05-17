#if !defined(CMATRIX_H)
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
#define CMATRIX_H

#pragma once

#include "../Containers/Array2D.h"

/*!Enumeration des mode pour la convolution*/
enum
{
    MATRIX_CONV_FULL=0,    /*!< Le resultat de la convolution de N par M est de taille N+M-1*/
    MATRIX_CONV_SAME,    /*!< Le resultat de la convolution de N par M est de taille N*/
    MATRIX_CONV_VALID    /*!< Le resultat de la convolution de N par M est de la taille de la zone valide (sans zero padding)*/
};

//!\brief Un classe pour gerer des matrices.
template <typename T>
class CMatrix : public CArray2D<T>
{
//Variables internes
protected:

//Les fonctions internes
protected:
    void cachetranpose(size_t rb, size_t re, size_t cb, size_t ce, T *psrc, T* pdest, size_t srows, size_t scols)
    {
        size_t r=re-rb, c=ce-cb;
        if(r<=32 && c<=32)
            for(size_t i=rb; i<re; i++)
                for(size_t j=cb; j<ce; j++)
                    *(pdest+j*srows+i)=*(psrc+i*scols+j);
        else if(r>=c)
        {
            size_t rmid=rb+r/2;
            cachetranpose(rb,rmid,cb,ce,psrc,pdest,srows,scols);
            cachetranpose(rmid,re,cb,ce,psrc,pdest,srows,scols);
        }
        else
        {
            size_t cmid=cb+c/2;
            cachetranpose(rb,re,cb,cmid,psrc,pdest,srows,scols);
            cachetranpose(rb,re,cmid,ce,psrc,pdest,srows,scols);
        }
    };

//Les fonctions publiques
public:
    //!Constructeur simple.
    CMatrix() : CArray2D<T>() {};

    //!Constructeur avec initialisation.
    /*!
        \param sizeRow Le nombre de lignes.
        \param sizeCol Le nombre de colonnes.
    */
    CMatrix(size_t sizeRow, size_t sizeCol) : CArray2D<T>(CSize2D(sizeRow,sizeCol)) {};

    //!Constructeur avec initialisation.
    /*!
        \param size La taille du conteneur.
    */
    CMatrix(const CSizeND<2>& size) : CArray2D<T>(size) {};

    //!Le constructeur avec initialisation.
    /*!
        \param source Un conteneur a recopier dans la classe.
    */
    CMatrix(const CArrayND<T,2>& source) : CArray2D<T>(source) {};

    //!Destructeur
    virtual ~CMatrix()
    {
    };

    //!Fonction pour obtenir la valeur maxiamle.
    T GetMax() const
    {
        if(this->GetFullSize()==0)
            return T(/*0*/);
        T vm = this->m_Value[0];
        size_t sizearray=this->GetFullSize();
        for(size_t i=1; i<sizearray; i++)
            vm=BBDef::Max(vm,this->m_Value[i]);
        return vm;
    };

    //!Fonction pour obtenir la valeur minimale.
    T GetMin() const
    {
        if(this->GetFullSize()==0)
            return T(0);
        T vm = this->m_Value[0];
        size_t sizearray=this->GetFullSize();
        for(size_t i=1; i<sizearray; i++)
            vm=BBDef::Min(vm,this->m_Value[i]);
        return vm;
    };

    //!Fonction pour obtenir la somme des elements
    T GetSum() const
    {
        if(this->GetFullSize()==0)
            return T(/*0*/);
        T vsum = this->m_Value[0];
        size_t sizearray=this->GetFullSize();
        for(size_t i=1; i<sizearray; i++)
            vsum+=this->m_Value[i];
        return vsum;
    }

    //!Fonction pour calculer la convolution par une autre matrice.
    /*!
        \param Kernel Le filtre.
        \param mode Le mode :   - MATRIX_CONV_FULL : renvoie toute la convolution 2D.
                                - MATRIX_CONV_SAME : renvoie le centre de la convolution 2D.
                                - MATRIX_CONV_VALID : renvoie la zone valide de la convolution 2D (sans zero padding).
    */
    template <typename U>
    CMatrix<T> Convolve(const CMatrix<U>& Kernel, int mode=MATRIX_CONV_FULL) const
    {
        int Tcols = int(this->GetSizeCol());
        int Kcols = int(Kernel.GetSizeCol());
        int Trows = int(this->GetSizeRow());
        int Krows = int(Kernel.GetSizeRow());
        int Ccols = Tcols+Kcols-1;
        int Crows = Trows+Krows-1;
        CMatrix<T> mC;
        const U* pkernel=Kernel.GetPtr();
        int Srow,Erow;
        int Scol,Ecol;
        if(mode==MATRIX_CONV_SAME)
        {
            mC.Allocation(Trows,Tcols);
            Srow=(int)round(((double)Crows-(double)Trows)/2.0f);
            Scol=(int)round(((double)Ccols-(double)Tcols)/2.0f);
            Erow=Trows+Srow;
            Ecol=Tcols+Scol;
        }
        else if(mode==MATRIX_CONV_VALID)
        {
            CSize2D sizeout=(this->GetSize()-Kernel.GetSize());
            ++sizeout;
            mC.Allocation(sizeout);
            Srow=Krows-1;
            Scol=Kcols-1;
            Erow=Srow+int(sizeout[0]);
            Ecol=Scol+int(sizeout[1]);
        }
        else //MATRIX_CONV_FULL
        {
            mC.Allocation(Crows,Ccols);
            Srow=0;
            Scol=0;
            Erow=Crows;
            Ecol=Ccols;
        }
        T* pc = mC.m_Value;
        for(int r=Srow; r<Erow; r++)
        {
            int k1min=BBDef::Max(0,r-Krows+1);
            int k1max=BBDef::Min(r,Trows-1);
            T *ptr=this->m_Value+k1min*Tcols;
            const U *pkr=pkernel+(r-k1min)*Kcols;
            for(int c=Scol; c<Ecol; c++)
            {
                T sum=T();
                T *pt=ptr;
                const U *pk=pkr+c;
                int k2min=BBDef::Max(0,c-Kcols+1);
                int k2max=BBDef::Min(c,Tcols-1);
                for(int k1=k1min; k1<=k1max; k1++)
                {
                    for(int k2=k2min; k2<=k2max; k2++)
                        sum += (*(pt+k2)) * static_cast<T>(*(pk-k2));
                    pt+=Tcols;
                    pk-=Kcols;
                }
                (*pc)=sum;
                pc++;
            }
        }
        return mC;};

     //!Fonction pour calculer la correlation par une autre matrice.
    /*!
        \param Kernel Le filtre.
        \param mode Le mode :   - MATRIX_CONV_FULL : renvoie toute la convolution 2D.
                                - MATRIX_CONV_SAME : renvoie le centre de la convolution 2D.
                                - MATRIX_CONV_VALID : renvoie la zone valide de la convolution 2D (sans zero padding).
    */
    template <typename U>
    CMatrix<T> Correlate(const CMatrix<U>& Kernel, int mode=MATRIX_CONV_FULL)
    {
            CMatrix<U> KernelFlip(Kernel);
            KernelFlip.FlipLRUD();
            return this->Convolve(KernelFlip,mode);
    }

    //!Operateur *=
    CMatrix<T>& operator *=(const CMatrix<T>& m)
    {
        CMatrix<T> mtmp=(*this)*m;
        (*this)=mtmp;
        return *this;
    };

    //!Operateur *
    CMatrix<T> operator*(const CMatrix<T>& m)
    {
        BB_ASSERT(this->GetSizeCol()==m.GetSizeRow());
        //Matrice tmp
        CMatrix<T> mtmp(CSize2D(this->GetSizeRow(),m.GetSizeCol()));
        T *p0=mtmp.m_Value,
              *p1=this->m_Value,
              *p2=m.m_Value;
        size_t fullsizep2=m.GetFullSize()-1;
        size_t sizer=this->GetSizeRow();
        size_t sizec=this->GetSizeCol();
        size_t sizecn=m.GetSizeCol();
        for(size_t r=0; r<sizer; r++)
        {
            for(size_t c=0; c<sizecn; c++)
            {
                T sum=T();
                for(size_t k=0; k<sizec; k++)
                {
                    sum+=(*(p1+k)) * (*p2);
                    p2+=sizecn;
                }
                p2-=fullsizep2;
                (*p0)=sum;
                p0++;
            }
            p1+=sizec;
            p2-=sizecn;
        }
        return mtmp;
    };

    //!Operateur *=
    CArrayND<T,2>& operator *=(const T& val)
    {
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            this->m_Value[p] *= val;
        return *this;
    };

    //!Operateur *
    CArrayND<T,2> operator*(const T& A2)
    {
        CMatrix<T> A;
        A.Allocation(this->m_Size);
        size_t sizearray=size_t(this->m_Size);
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = this->m_Value[p]*A2;
        return A;
    };

    //!Operateur *
    friend CArrayND<T,2> operator*(const T& A2, const CMatrix& A1)
    {
        CMatrix<T> A;
        A.Allocation(A1.GetSize());
        size_t sizearray=size_t(A1.GetFullSize());
        for(size_t p=0; p<sizearray; p++)
            A.m_Value[p] = A2*A1.m_Value[p];
        return A;
    };

    //!Fonction pour transposer la matrice.
    void Transpose()
    {
        size_t sc=this->GetSizeCol();
        size_t sr=this->GetSizeRow();
        CMatrix<T> mtmp(CSize2D(sc,sr));
        T *p0=this->m_Value,
              *p1=mtmp.m_Value;
        cachetranpose(0,sr,0,sc,p0,p1,sr,sc);
        (*this)=mtmp;
    };

    //!Fonction pour faire une decomposition LU
    /*!
        \brief Cette fonction utilise de code de Numerical Recipes in C 2nd 1992: chap 2.3.
        \param indx Un vecteur contenant les permutations de lignes.
        \param parity La parite du nombre de lignes permutees.
        \return true Decomposition realisee; false sinon.
    */
    bool LUdcmp(CArray1D<int>& indx, int* parity)
    {
        int sr=int(this->GetSizeRow());
        BB_ASSERT(sr==int(this->GetSizeCol()));
        indx.Allocation(sr);
        CArray1D<T> vv(sr);
        (*parity)=1;
        T big,dum,sum,temp;
        T* p0=this->m_Value;
        int imax=0;
        for(int i=0; i<sr; i++)
        {
            big=T(/*0*/);
            for(int j=0; j<sr; j++)
            {
                if((temp=fabs((*p0)))>big)
                    big=temp;
                p0++;
            }
            if(big==T())
                return false;
            vv(i)=1.0/big;
        }
        T *p1,*p2;
        p0=this->m_Value;
        for(int j=0; j<sr; j++)
        {
            p1=p0;
            for(int i=0; i<j; i++)
            {
                sum=(*(p1+j));
                p2=p0+j;
                for(int k=0; k<i; k++)
                {
                    sum-=(*(p1+k))*(*p2);
                    p2+=sr;
                }
                (*(p1+j))=sum;
                p1+=sr;
            }
            big=T(/*0*/);
            for(int i=j; i<sr; i++)
            {
                sum=(*(p1+j));
                p2=p0+j;
                for(int k=0; k<j; k++)
                {
                    sum-=(*(p1+k))*(*p2);
                    p2+=sr;
                }
                (*(p1+j))=sum;
                p1+=sr;
                if((dum=vv(i)*fabs(sum))>=big)
                {
                    big=dum;
                    imax=i;
                }
            }
            if(j!=imax)
            {
                p1=p0+j*sr;
                p2=p0+imax*sr;
                for(int k=0; k<sr; k++)
                {
                    BBDef::Swap((*p1),(*p2));
                    p1++;
                    p2++;
                }
                (*parity)=-(*parity);
                vv(imax)=vv(j);
            }
            indx(j)=imax;
            p1=p0+j*sr+j;
            if(fabs(*p1)<EPS150)
                (*p1)=EPS20;
            if(j!=sr-1)
            {
                dum=1.0/(*p1);
                p2=p1+sr;
                for(int i=j+1; i<sr; i++)
                {
                    (*p2)*=dum;
                    p2+=sr;
                }
            }
        }
        return true;
    };

    //!Fonction pour effectuer les pivots sur la matrice avant decomposition LU
    /*!
        \param indx Un vecteur contenant les permutations de lignes.
    */
    void LUpivoting(const CArray1D<int>& indx){
        size_t sr=this->m_Size[0];
        BB_ASSERT(sr==size_t(indx.GetSize()));
        for(size_t r=0; r<sr; r++)
        {
            size_t rr=size_t(indx(r));
            if(rr!=r)
                this->SwapRow(r,rr);
        }};


    //!Fonction de resolution de A.X = B
    /*!
       \brief La matrice A doit etre factoriser par la fonction LUdcmp. Le resultat
        X est stocke dans la matrice B. La matrice A est la matrice actuelle.
       \param B La matrice B
       \param indx Un vecteur contenant les permutations de lignes.
    */
    void LUbksb(CMatrix<T>& B, const CArray1D<int>& indx)
    {
        int sr=int(this->GetSizeRow());
        BB_ASSERT(sr==int(this->GetSizeCol()) && sr==int(B.GetSizeRow()));
        T sum;
        int ii=-1,ip;
        T* p0=this->m_Value;
        for(int i=0; i<sr; i++)
        {
            ip=indx(i);
            sum=B(ip);
            B(ip)=B(i);
            if((ii+1))
            {
                for(int j=ii; j<=i-1; j++)
                    sum-=(*(p0+j))*B(j);
            }
            else if(sum)
                ii=i;
            B(i)=sum;
            p0+=sr;
        }
        p0=this->m_Value+sr*(sr-1);
        for(int i=sr-1; i>=0; i--)
        {
            sum=B(i);
            for(int j=i+1; j<sr; j++)
                sum-=(*(p0+j))*B(j);
            B(i)=sum/(*(p0+i));
            p0-=sr;
        }
    };

    //!Fonction pour calculer la matrice inverse.
    bool Inverse()
    {
        int parity;
        CArray1D<int> indx;
        if(!this->LUdcmp(indx,&parity))
            return false;
        size_t sr=this->GetSizeRow();
        size_t sr2=sr*sr-1;
        CMatrix col(sr,1);
        CMatrix thisinv(this->GetSize());
        T* p0=thisinv.m_Value;
        for(size_t j=0; j<sr; j++)
        {
            for(size_t i=0; i<sr; i++)
                col(i)=T(/*0*/);
            col(j)=T(1);
            this->LUbksb(col,indx);
            for(size_t i=0; i<sr; i++)
            {
                (*p0)=col(i);
                p0+=sr;
            }
            p0-=sr2;
        }
        (*this)=thisinv;
        return true;
    };

    //!Fonction pour calculer le determinant de la matrice.
    /*!
        \brief Cette fonction modifie la matrice actuelle.
    */
    T Determinant()
    {
        T det;
        int d;
        CArray1D<int> indx;
        if(!this->LUdcmp(indx,&d))
            return T(/*0*/);
        det=T(d);
        T *p=this->m_Value;
        int dep=this->GetSizeCol()+1;
        size_t sizec=this->GetSizeCol();
        for(size_t i=0; i<sizec; i++)
        {
            det*=(*p);
            p+=dep;
        }
        return det;
    };

    //!Fonction pour creer une matrice diagonale a partir d'un vecteur.
    /*!
        \param diag Le vecteur pour remplir la diagonale.
    */
    template <typename U>
    void Diagonal(const CArray1D<U>& diag){
            size_t size=diag.GetSize();
            this->Zero(size,size);
            for(size_t p=0; p<size; p++)
              (*this)(p,p) = T(diag(p));
          };

    //!Fonction pour creer une matrice identite.
    void Identity(){
            this->Zero();
            T* pstart = this->m_Value;
            size_t sr=this->m_Size[0];
            size_t sc=this->m_Size[1];
            BB_ASSERT(sr==sc);
            for(size_t r=0; r<sr; r++)
            {
                *pstart=T(1);
                pstart+=(sc+1);
            }};

    void Identity(const CSize2D& size){
            this->Zero(size);
            T* pstart = this->m_Value;
            size_t sr=this->m_Size[0];
            size_t sc=this->m_Size[1];
            BB_ASSERT(sr==sc);
            for(size_t r=0; r<sr; r++)
            {
                *pstart=T(1);
                pstart+=(sc+1);
            }};

    //!Fonction pour calculer la somme d'une ligne.
    /*!
        \param nRow La ligne a sommer.
    */
    T SumRow(size_t nRow) const{
        BB_ASSERT(nRow<this->m_Size[0]);
        T* pstart = this->m_Value+nRow*this->m_Size[1];
        T V=*(pstart);
        size_t sc=this->m_Size[1];
        for(size_t p=1; p<sc; p++)
            V += *(pstart+p);
        return V;};

    //!Fonction pour calculer la somme d'une colonne.
    /*!
        \param nCol La colonne a sommer.
    */
    T SumCol(size_t nCol) const {
        BB_ASSERT(nCol<this->m_Size[1]);
        T* pstart = this->m_Value+nCol;
        T V = *(pstart);
        size_t sr=this->m_Size[0];
        size_t sc=this->m_Size[1];
        for(size_t p=1; p<sr; p++)
        {
            pstart+=sc;
            V += *(pstart);
        }
        return V;};

    //!Fonction pour obtenir la partie superieure triangulaire.
    /*!
        \param k L'indice de depart, 0 indique un depart sur la diagonale.
    */
    CMatrix<T> UpperTriangularize(int k) const{
        CMatrix<T> mup;
        mup.Zero(this->m_Size);
        T* psrc=this->m_Value;
        T* pdest=mup.m_Value;
        size_t sr=this->m_Size[0];
        size_t sc=this->m_Size[1];
        for(size_t p=0; p<sr; p++)
        {
            size_t delta=size_t(BBDef::Max(0,int(p)+k));
            for(size_t c=delta; c<sc; c++)
                *(pdest+c)=*(psrc+c);
            pdest+=sc; psrc+=sc;
        }
        return mup;};

    //!Fonction pour obtenir la partie infeireure triangulaire.
    /*!
        \param k L'indice de depart, 0 indique un depar sur la diagonale.
    */
    CMatrix<T> LowerTriangularize(int k) const{
        CMatrix<T> mup;
        mup.Zero(this->m_Size);
        T* psrc=this->m_Value;
        T* pdest=mup.m_Value;
        size_t sr=this->m_Size[0];
        size_t sc=this->m_Size[1];
        int sc1=int(sc)-1;
        for(size_t p=0; p<sr; p++)
        {
            int delta=BBDef::Min(int(p)+k,sc1)+1;
            for(int c=0; c<delta; c++)
                *(pdest+c)=*(psrc+c);
            pdest+=sc; psrc+=sc;
        }
        return mup;};

};

///Les definitions
typedef CMatrix<float>                   CMatrixf;
typedef CMatrix<double>                  CMatrixd;
typedef CMatrix<char>                    CMatrixc;
typedef CMatrix<unsigned char>           CMatrixuc;
typedef CMatrix<int>                     CMatrixi;
typedef CMatrix<unsigned int>            CMatrixui;
typedef CMatrix<bool>                    CMatrixb;

#endif // !defined(CMATRIX_H)
