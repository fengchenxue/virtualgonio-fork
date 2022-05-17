#if !defined(CFFT1D_H)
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
#define CFFT1D_H

#pragma once

#include "../../Definition.h"
#include "../../Containers/Array1D.h"
#include "../../Containers/Stack.h"
#include "../../Math/Complex.h"

template <typename Tin, typename Tout>
class CFFT1D
{
//Variables internes
protected:
    Tout  m_c3_1;					            /*!<  c3_1 = cos(2*pi/3)-1;          */
	Tout  m_c3_2;					            /*!<  c3_2 = sin(2*pi/3);            */
	Tout  m_u5;					                /*!<  u5   = 2*pi/5;                 */
	Tout  m_c5_1;					            /*!<  c5_1 = (cos(u5)+cos(2*u5))/2-1;*/
	Tout  m_c5_2;					            /*!<  c5_2 = (cos(u5)-cos(2*u5))/2;  */
	Tout  m_c5_3;					            /*!<  c5_3 = -sin(u5);               */
	Tout  m_c5_4;					            /*!<  c5_4 = -(sin(u5)+sin(2*u5));   */
	Tout  m_c5_5;					            /*!<  c5_5 = (sin(u5)-sin(2*u5));    */
	Tout  m_c8;					                /*!<  c8 = 1/sqrt(2);    */

    size_t m_Size;                              /*!<La taille du signal actuellement traite.*/
    CStack<int> m_Factor;                       /*!< La factorisation de la taille du signal.*/

    size_t m_SizeTable;                         /*!<La taille des tables.*/
    CArray1D<int> m_TableToDo;                  /*!<La table des facteurs a faire.*/
    CArray1D<int> m_TableBeDo;                  /*!<La table des facteurs deja fait.*/
    CArray1D<int> m_Count;                      /*!<Variable temporaire pour la fonction permute.*/

    CArray1D<CComplex<Tout> > m_DataSignal;     /*!<Les donnees temporaires pour les calculs.*/

    size_t m_sizeDataMax;
    CArray1D<CComplex<Tout> > m_Data,m_DataZ;   /*!<Les donnees temporaires pour les calculs.*/
    CArray1D<CComplex<Tout> > m_DR10a,m_DR10b;  /*!<Un vecteur temporaire pour le Radix10.*/

    CArray1D<Tout> m_CosTable, m_SinTable;      /*!<Les matrices de facteur cos et sin pour le radix de taille quelconque.*/
    CArray1D<CComplex<Tout> > m_VOdd, m_WOdd;
//Fonctions internes
protected:
    void Initialize(size_t size){
            if(m_Size!=size)
            {
                size_t sizemaxold=m_sizeDataMax;
                m_DataSignal.Zero(size);
                size_t sizeold=m_SizeTable;
                m_Size=size;
                Factorization();
                size_t sizenew=size_t(m_Factor.GetSize())+1;
                if(sizeold<sizenew)
                {
                    m_SizeTable=sizenew;
                    m_TableToDo.Allocation(m_SizeTable);
                    m_TableBeDo.Allocation(m_SizeTable);
                    m_Count.Allocation(m_SizeTable);
                }
                if(size_t(m_Factor.GetSize())!=0)
                {
                    m_sizeDataMax=m_Factor(0);
                    for(size_t i=1; i<m_Factor.GetSize(); i++)
                        m_sizeDataMax=BBDef::Max(m_sizeDataMax,size_t(m_Factor(i)));
                }
                if(m_sizeDataMax>sizemaxold)
                {
                    m_Data.Allocation(m_sizeDataMax);
                    m_DataZ.Allocation(m_sizeDataMax);
                }
                SetupTable();
            }};

    void Factorization(){
            m_Factor.Empty();
            if(m_Size==1)
            {
                m_Factor.Push(int(m_Size));
                return;
            }
            int i=5,j=0,ntmp,vf=int(m_Size);
            int Factor[]={2,3,4,5,8,10};
            while((vf>1) && (i>0))
            {
                if((vf%Factor[i]) == 0)
                {
                    vf/=Factor[i];
                    j++;
                    m_Factor.Push(Factor[i]);
                }
                else
                    i--;
            }
            if(j==0)
                m_Factor.Push(vf);
            else
            {
                ntmp=m_Factor[j-1];
                if(ntmp==2)
                {
                    i=j-1;
                    while((i>0) && (ntmp !=8))
                    {
                        i--;
                        ntmp=m_Factor[i];
                    }
                    if(i>=0)
                    {
                        m_Factor[j-1]=4;
                        m_Factor[i]=4;
                    }
                }
                if(vf>1)
                {
                    for(int k=2; k<(sqrt(vf)+1); k++)
                        while((vf%k) == 0)
                        {
                            vf/=k;
                            m_Factor.Push(k);
                        }
                    if(vf>1)
                        m_Factor.Push(vf);
                }
            }};

    void SetupTable(){
            m_TableToDo[0]=int(m_Size);
            m_TableBeDo[0]=0;
            m_TableBeDo[1]=1;
            m_TableToDo[1]=int(m_Size)/m_Factor[0];
            for(size_t i=2; i<m_SizeTable; i++)
            {
                m_TableBeDo[i]=m_TableBeDo[i-1]*m_Factor[i-2];
                m_TableToDo[i]=m_TableToDo[i-1]/m_Factor[i-1];
            }};

    void Permute(const Tin* pDataIn){
            m_Count.Zero();
            int j,k=0;
            for(int i=0; i<=int(m_Size)-2; i++)
            {
                m_DataSignal(i)=CComplex<Tout>(*(pDataIn+k));
                j=1;
                k+=m_TableToDo(j);
                m_Count[1]++;
                while(m_Count(j)>= m_Factor(j-1))
                {
                    m_Count(j)=0;
                    k-=(m_TableToDo(j-1)-m_TableToDo(j+1));
                    j++;
                    m_Count(j)=m_Count(j)+1;
                }
            }
            m_DataSignal(m_Size-1)=CComplex<Tout>(*(pDataIn+m_Size-1));};

    void iPermute(const Tin* pDataIn){
            m_Count.Zero();
            int j,k=0;
            for(int i=0; i<=int(m_Size)-2; i++)
            {
                m_DataSignal(i)=CComplex<Tout>(*(pDataIn+k));
                m_DataSignal(i).Conj();
                j=1;
                k+=m_TableToDo(j);
                m_Count[1]++;
                while(m_Count(j)>= m_Factor(j-1))
                {
                    m_Count(j)=0;
                    k-=(m_TableToDo(j-1)-m_TableToDo(j+1));
                    j++;
                    m_Count(j)=m_Count(j)+1;
                }
            }
            m_DataSignal(m_Size-1)=CComplex<Tout>(*(pDataIn+m_Size-1));
            m_DataSignal(m_Size-1).Conj();};

    void Radix2(CArray1D<CComplex<Tout> >& Data){
            CComplex<Tout> gem=Data[0]+Data[1];
            Data[1]=Data[0]-Data[1];
            Data[0]=gem;};

    void Radix3(CArray1D<CComplex<Tout> >& Data){
            CComplex<Tout> t1=Data[1]+Data[2];
            Data[0]+=t1;
            CComplex<Tout> m1=t1*m_c3_1;
            CComplex<Tout> m2(m_c3_2*(Data[1].Im()-Data[2].Im()),
                                m_c3_2*(Data[2].Real()-Data[1].Real()));
            CComplex<Tout> s1=Data[0]+m1;
            Data[1]=s1+m2;
            Data[2]=s1-m2;};

    void Radix4(CArray1D<CComplex<Tout> >& Data){
            CComplex<Tout> t1=Data[0]+Data[2];
            CComplex<Tout> t2=Data[1]+Data[3];
            CComplex<Tout> m2=Data[0]-Data[2];
            CComplex<Tout> m3(Data[1].Im()-Data[3].Im(),
                                Data[3].Real()-Data[1].Real());
            Data[0]=t1+t2;
            Data[2]=t1-t2;

            Data[1]=m2+m3;
            Data[3]=m2-m3;};

    void Radix5(CArray1D<CComplex<Tout> >& Data){
            CComplex<Tout> t1=Data[1]+Data[4];
            CComplex<Tout> t2=Data[2]+Data[3];
            CComplex<Tout> t3=Data[1]-Data[4];
            CComplex<Tout> t4=Data[3]-Data[2];
            CComplex<Tout> t5=t1+t2;

            Data[0]+=t5;

            CComplex<Tout> m1=t5*m_c5_1;
            CComplex<Tout> m2=(t1-t2)*m_c5_2;

            CComplex<Tout> m3;
            m3.Real()=-m_c5_3*(t3.Im()+t4.Im());
            m3.Im()=m_c5_3*(t3.Real()+t4.Real());

            CComplex<Tout> m4(-m_c5_4*t4.Im(),
                                m_c5_4*t4.Real());
            CComplex<Tout> m5(-m_c5_5*t3.Im(),
                                m_c5_5*t3.Real());

            CComplex<Tout> s3=m3-m4;
            CComplex<Tout> s5=m3+m5;

            CComplex<Tout> s1=Data[0]+m1;

            CComplex<Tout> s2=s1+m2;
            CComplex<Tout> s4=s1-m2;

            Data[1]=s2+s3;
            Data[2]=s4+s5;
            Data[3]=s4-s5;
            Data[4]=s2-s3;};

    void Radix8(CArray1D<CComplex<Tout> >& Data){
            for(int i=0; i<4; i++)
            {
                m_DR10a[i]=Data[i*2];
                m_DR10b[i]=Data[i*2+1];
            }
            Radix4(m_DR10a);Radix4(m_DR10b);

            Tout gem=m_c8*(m_DR10b[1].Real()+m_DR10b[1].Im());
            m_DR10b[1].Im()=m_c8*(m_DR10b[1].Im()-m_DR10b[1].Real());
            m_DR10b[1].Real()=gem;

            gem=m_DR10b[2].Im();
            m_DR10b[2].Im()=-m_DR10b[2].Real();
            m_DR10b[2].Real()=gem;

            gem=m_c8*(m_DR10b[3].Im()-m_DR10b[3].Real());
            m_DR10b[3].Im()=-m_c8*(m_DR10b[3].Real()+m_DR10b[3].Im());
            m_DR10b[3].Real()=gem;

            for(int i=0; i<4; i++)
            {
                Data[i]=m_DR10a[i]+m_DR10b[i];
                Data[4+i]=m_DR10a[i]-m_DR10b[i];
            }};

    void Radix10(CArray1D<CComplex<Tout> >& Data){
            for(int i=0; i<5; i++)
                m_DR10a[i]=Data[i*2];

            m_DR10b[0]=Data[5];
            m_DR10b[1]=Data[7];
            m_DR10b[2]=Data[9];
            m_DR10b[3]=Data[1];
            m_DR10b[4]=Data[3];

            Radix5(m_DR10a); Radix5(m_DR10b);

            Data[0]=m_DR10a[0]+m_DR10b[0];
            Data[6]=m_DR10a[1]+m_DR10b[1];
            Data[2]=m_DR10a[2]+m_DR10b[2];
            Data[8]=m_DR10a[3]+m_DR10b[3];
            Data[4]=m_DR10a[4]+m_DR10b[4];

            Data[5]=m_DR10a[0]-m_DR10b[0];
            Data[1]=m_DR10a[1]-m_DR10b[1];
            Data[7]=m_DR10a[2]-m_DR10b[2];
            Data[3]=m_DR10a[3]-m_DR10b[3];
            Data[9]=m_DR10a[4]-m_DR10b[4];};

    void SinCosTable(int size){
            if(size==int(m_SinTable.GetSize()))
                return;
            m_SinTable.Allocation(size);
            m_CosTable.Allocation(size);

            Tout w=2.0*PI/Tout(size);
            m_CosTable[0]=1.0;
            m_SinTable[0]=0.0;

            Tout xre=cos(w);
            Tout xim=-sin(w);

            m_CosTable[1]=xre;
            m_SinTable[1]=xim;
            for(int i=2; i<size; i++)
            {
                    m_CosTable[i]=xre*m_CosTable[i-1] - xim*m_SinTable[i-1];
                    m_SinTable[i]=xim*m_CosTable[i-1] + xre*m_SinTable[i-1];
            }
            int max=(size+1)/2;
            m_VOdd.Allocation(max);
            m_WOdd.Allocation(max);};

    void RadixOdd(CArray1D<CComplex<Tout> >& Data){
            int n=m_CosTable.GetSize();
            int max=(n+1)/2;

            for(int j=1; j<max; j++)
            {
                m_VOdd[j].Real()=Data[j].Real()+Data[n-j].Real();
                m_VOdd[j].Im()=Data[j].Im()-Data[n-j].Im();
                m_WOdd[j].Real()=Data[j].Real()-Data[n-j].Real();
                m_WOdd[j].Im()=Data[j].Im()+Data[n-j].Im();
            }
            for(int j=1; j<max; j++)
            {
                Data[j]=Data[0];
                Data[n-j]=Data[0];
                int k=j;
                for(int i=1; i<max; i++)
                {
                    Tout rere = m_CosTable[k]*m_VOdd[i].Real();
                    Tout imim = m_SinTable[k]*m_VOdd[i].Im();
                    Tout reim = m_CosTable[k]*m_WOdd[i].Im();
                    Tout imre = m_SinTable[k]*m_WOdd[i].Real();

                    Data[n-j].Real() += (rere+imim);
                    Data[n-j].Im() += (reim-imre);
                    Data[j].Real() += (rere-imim);
                    Data[j].Im() += (reim+imre);

                    k+=j;
                    if(k>=n)
                        k-=n;
                }
            }
            for(int j=1; j<max; j++)
            {
                Data[0].Real() += m_VOdd[j].Real();
                Data[0].Im() += m_WOdd[j].Im();
            }};

    void TransformTurn(const int FactorBeDo,
                       const int Factor,
                       const int FactorToDo){
                            Tout omega = 2.0*PI/Tout(FactorBeDo*Factor);
                            Tout CosW  = cos(omega);
                            Tout SinW  = -sin(omega);

                            Tout tw_re=1.0,tw_im=0.0;

                            int dataOffset=0;
                            int groupOffset=0;
                            int adr=0;
                            int blockNo;
                            for(int dataNo=0; dataNo<FactorBeDo; dataNo++)
                            {
                                if(FactorBeDo>1)
                                {
                                    m_Data[0]=1.0;
                                    m_Data[1].Real()=tw_re; m_Data[1].Im()=tw_im;
                                    for(int turnNo=2; turnNo<Factor; turnNo++)
                                    {
                                        m_Data[turnNo].Real()= tw_re*m_Data[turnNo-1].Real()
                                                              - tw_im*m_Data[turnNo-1].Im();
                                        m_Data[turnNo].Im()= tw_im*m_Data[turnNo-1].Real()
                                                            + tw_re*m_Data[turnNo-1].Im();
                                    }
                                    Tout gem=CosW*tw_re-SinW*tw_im;
                                    tw_im = SinW*tw_re + CosW*tw_im;
                                    tw_re = gem;
                                }
                                for(int groupNo=0; groupNo<FactorToDo; groupNo++)
                                {
                                    if((FactorBeDo>1) && (dataNo>0))
                                    {
                                        m_DataZ[0]=m_DataSignal(adr);
                                        blockNo=1;
                                        do
                                        {
                                            adr+=FactorBeDo;
                                            m_DataZ[blockNo].Real()=m_Data[blockNo].Real()*m_DataSignal(adr).Real()
                                                                    - m_Data[blockNo].Im()*m_DataSignal(adr).Im();
                                            m_DataZ[blockNo].Im()=m_Data[blockNo].Real()*m_DataSignal(adr).Im()
                                                                    + m_Data[blockNo].Im()*m_DataSignal(adr).Real();
                                            blockNo++;
                                        }
                                        while(blockNo<Factor);
                                    }
                                    else
                                    {
                                        for(blockNo=0; blockNo<Factor; blockNo++)
                                        {
                                            m_DataZ[blockNo] = m_DataSignal(adr);
                                            adr+=FactorBeDo;
                                        }
                                    }

                                    switch(Factor)
                                    {
                                        case 2 :    Radix2(m_DataZ);
                                                    break;
                                        case 3 :    Radix3(m_DataZ);
                                                    break;
                                        case 4 :    Radix4(m_DataZ);
                                                    break;
                                        case 5 :    Radix5(m_DataZ);
                                                    break;
                                        case 8 :    Radix8(m_DataZ);
                                                    break;
                                        case 10 :   Radix10(m_DataZ);
                                                    break;
                                        default :   SinCosTable(Factor);
                                                    RadixOdd(m_DataZ);
                                                    break;
                                    }
                                    adr=groupOffset;
                                    for(blockNo=0; blockNo<Factor; blockNo++)
                                    {
                                        m_DataSignal(adr)=m_DataZ[blockNo];
                                        adr+=FactorBeDo;
                                    }
                                    groupOffset+=(FactorBeDo*Factor);
                                    adr=groupOffset;
                                }
                                dataOffset++;
                                adr=groupOffset=dataOffset;
                            }};

//Fonctions externes
public:
    //!Le constructeur.
    CFFT1D() : m_DR10a(5), m_DR10b(5) {
            m_c3_1 = cos(2.0*PI/3.0)-1.0;
            m_c3_2 = sin(2.0*PI/3.0);
            m_u5 = 2.0*PI/5.0;
            Tout u52=2.0*m_u5;
            m_c5_1 = (cos(m_u5)+cos(u52))/2.0-1.0;
            m_c5_2 = (cos(m_u5)-cos(u52))/2.0;
            m_c5_3 = -sin(m_u5);
            m_c5_4 = -(sin(m_u5)+sin(u52));
            m_c5_5 = sin(m_u5)-sin(u52);
            m_c8 = 1.0/sqrt(2.0);

            m_Size=0;
            m_SizeTable=0;
            m_sizeDataMax=0;
        };

    //!Fonction pour calculer la FFT d'un signal.
    /*!
        \param signal Le signal a transformer. Ile peut etre de type CComplex, int, float, double...
        \return Le signal de sortie de type CComplex<float> ou CComplex<double> en fonction de Tout.
    */
    const CArray1D<CComplex<Tout> >& FFT(const CArray1D<Tin>& signal){
                size_t sizesignal=signal.GetFullSize();
                if(sizesignal<=1)
                    return m_DataSignal;
                Initialize(sizesignal);
                Permute(signal.GetPtr());
                for(int count=1; count<=m_Factor.GetSize(); count++)
                    TransformTurn(m_TableBeDo(count),
                                  m_Factor(count-1),
                                  m_TableToDo(count));
                return m_DataSignal;};

    //!Fonction pour calculer la FFt inverse d'un signal.
    /*!
        \param signal Le signal a transformer. Ile peut etre de type CComplex, int, float, double...
        \return Le signal de sortie de type CComplex<float> ou CComplex<double> en fonction de Tout.
    */
    const CArray1D<CComplex<Tout> >& iFFT(const CArray1D<Tin>& signal){
                size_t sizesignal=signal.GetFullSize();
                if(sizesignal<=1)
                    return m_DataSignal;

                Initialize(sizesignal);
                iPermute(signal.GetPtr());
                for(int count=1; count<=m_Factor.GetSize(); count++)
                    TransformTurn(m_TableBeDo(count),
                                  m_Factor(count-1),
                                  m_TableToDo(count));
                Tout iN=Tout(1)/Tout(m_Size);
                for(size_t i=0; i<m_Size; i++)
                {
                    m_DataSignal(i).Conj();
                    m_DataSignal(i)*=iN;
                }
                return m_DataSignal;};

        //!Fonction pour centrer la frequence nulle pour la transformee.
        CArray1D<CComplex<Tout> > Shift(const CArray1D<CComplex<Tout> >& signal){
                    CArray1D<CComplex<Tout> > sigout(signal.GetSize());
                    size_t n=signal.GetSize();
                    size_t n2=n/2;
                    for(size_t p=0; p<n; p++)
                    {
                        //size_t k=(p+n2)%n;
                        size_t k=p+n2;
                        if(k>=n) k-=n;
                        sigout[k]=signal(p);
                    }
                    return sigout;};

        //!Fonction pour inverser la fonction Shift
        CArray1D<CComplex<Tout> > iShift(const CArray1D<CComplex<Tout> >& signal){
                    CArray1D<CComplex<Tout> > sigout(signal.GetSize());
                    size_t n=signal.GetSize();
                    size_t n2=(n+1)/2;
                    for(size_t p=0; p<n; p++)
                    {
                        //size_t k=(p+n2)%n;
                        size_t k=p+n2;
                        if(k>=n) k-=n;
                        sigout[k]=signal(p);
                    }
                    return sigout;};

};


#endif // !defined(CFFT1D_H)
