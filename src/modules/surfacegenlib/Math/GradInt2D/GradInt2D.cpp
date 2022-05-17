#include "GradInt2D.h"

namespace GradInt2D
{

    //!Integration des gradients suivant la methode de HORN
    /*!
        \param surf La surface. Il est possible de donner une estimation de la surface en entree.
        \param gx Les gradients suivant X.
        \param gy Les gradients suivant Y.
        \param mask Le masque pour le calcul de la surface (peut etre a 0).
        \param iter Le nombre d'iteration pour l'integration.
    */
    //template <typename T>
    void Horn(CMatrix<double>& surf, CMatrix<double> gx, CMatrix<double> gy, CMatrix<double>& mask, size_t iter)
    {
        BB_ASSERT(gx.GetSize()==gy.GetSize());
        size_t sizeall=gx.GetSize();
        if(mask.GetSize()!=gx.GetSize())
        {
            mask.Allocation(gx.GetSize());
            //mask.SetToAll(T(1.0));
            mask.SetToAll(1.0);
        }
        else
        {
            for(size_t p=0; p<sizeall; p++)
            {
                gx(p)*=mask(p);
                gy(p)*=mask(p);
            }
        }
        CMatrix<double> Filter_A;
        Filter_A.Zero(3,3); Filter_A(0,1) = 1.0;//y-1
        CMatrix<double> Filter_B;
        Filter_B.Zero(3,3); Filter_B(1,0) = 1.0;//x-1
        CMatrix<double> Filter_C;
        Filter_C.Zero(3,3); Filter_C(1,2) = 1.0;//x+1
        CMatrix<double> Filter_D;
        Filter_D.Zero(3,3); Filter_D(1,1) = 1.0;//y+1
        CMatrix<double> Filter_Full(3,3);
        Filter_Full(0,0) = 0.0;   Filter_Full(0,1) = 1.0; Filter_Full(0,2) = 0.0;
        Filter_Full(1,0) = 1.0;   Filter_Full(1,1) = 0.0; Filter_Full(1,2) = 1.0;
        Filter_Full(2,0) = 0.0;   Filter_Full(2,1) = 1.0; Filter_Full(2,2) = 0.0;

        CMatrix<double> mT=mask.Convolve(Filter_Full,MATRIX_CONV_SAME);
        for(size_t p=0; p<sizeall; p++)
        {
            mT(p)*=mask(p);
            if(mT(p)<=EPS20)
                //mT(p)=T(1.0);
                mT(p)=1.0;
            //mT(p)=T(1.0)/mT(p);
            mT(p)=1.0/mT(p);
        }

        CMatrix<double> mC,mD;
        mC=mask.Convolve(Filter_C,MATRIX_CONV_SAME);
        mD=mask.Convolve(Filter_D,MATRIX_CONV_SAME);

        CMatrix<double> mtr(mask.GetSize());
        for(size_t p=0; p<sizeall; p++)
            mtr(p)=mC(p)*gx(p)+mD(p)*gy(p);

        mC=gx.Convolve(Filter_B,MATRIX_CONV_SAME);
        mD=gy.Convolve(Filter_A,MATRIX_CONV_SAME);
        for(size_t p=0; p<sizeall; p++)
        {
            mtr(p)+=-mC(p)-mD(p);
            mT(p)*=mask(p);
            mtr(p)*=mT(p);
        }
        if(surf.GetSize()==gx.GetSize())
        {
            for(size_t p=0; p<sizeall; p++)
            {
                if(mask(p)>EPS20)
                    mD(p)=surf(p);
                else
                    mD(p)=0.0;
            }
        }
        else
            mD.SetZero();

        mD.PadArray(CSize2D(1,1));
        size_t smdr=mD.GetSizeRow()-1;
        size_t smdc=mD.GetSizeCol()-1;
        size_t smcr=mC.GetSizeRow();
        size_t smcc=mC.GetSizeCol();
        for(size_t k=0; k<iter; k++)
        {
            for(size_t r=1; r<smdr; r++)
                for(size_t c=1; c<smdc; c++)
                    if(mask(r-1,c-1)>EPS20)
                        mC(r-1,c-1)=mD(r-1,c)+mD(r+1,c)+mD(r,c-1)+mD(r,c+1);
            for(size_t r=0; r<smcr; r++)
                for(size_t c=0; c<smcc; c++)
                    if(mask(r,c)>EPS20)
                        mD(r+1,c+1)=mC(r,c)*mT(r,c)+mtr(r,c);
        }
        surf.Allocation(mC.GetSize());
        for(size_t r=0; r<smcr; r++)
            for(size_t c=0; c<smcc; c++)
                surf(r,c)=mD(r+1,c+1);
    };

    //!Integration des gradients suivant la methode de FRANKOT et CHELLAPPA
    /*!
        \param surf La surface.
        \param gx Les gradients suivant X.
        \param gy Les gradients suivant Y.
    */
    //template <typename T>
    void FrankotChellappa(CMatrix<double>& surf, const CMatrix<double>& gx, const CMatrix<double>& gy)
    {
        BB_ASSERT(gx.GetSize()==gy.GetSize());
        int sizerow=int(gx.GetSizeRow());
        int sizecol=int(gx.GetSizeCol());
        size_t sizeall=sizerow*sizecol;

        CFFT2D<double,double> coreFFT;
        CFFT2D<CComplex<double>, double> coreiFFT;
        CMatrix<CComplex<double> > mX, mY;
        CComplex<double> Xmin=-PI_2,Xmax=PI_2;
        CComplex<double> Ymin=-PI_2,Ymax=PI_2;
        //Grid::MeshGrid<CComplex<double> >(Grid::LinSpaceStep<CComplex<double> >(Xmin,Xmax,Xstep),
        //                       Grid::LinSpaceStep<CComplex<double> >(Ymin,Ymax,Ystep),mX,mY);
        Grid::MeshGrid<CComplex<double> >(Grid::LinSpace<CComplex<double> >(sizecol,Xmin,Xmax),
                               Grid::LinSpace<CComplex<double> >(sizerow,Ymin,Ymax),mX,mY);
        mX = coreiFFT.iShift(mX);
        mY = coreiFFT.iShift(mY);
        CMatrix<CComplex<double> > GX,GY;
#if defined(USE_POSIX_THREAD)
        GX=coreFFT.FFTMT(gx,8);
        GY=coreFFT.FFTMT(gy,8);
#else
        GX=coreFFT.FFT(gx);
        GY=coreFFT.FFT(gy);
#endif  //USE_POSIX_THREAD
        CComplex<double> jc(0.0,-1.0);
        CMatrix<CComplex<double> > SURF(gx.GetSize());
        for(size_t p=0; p<sizeall; p++)
            SURF(p)=(jc*GX(p)*mX(p).Real()+jc*GY(p)*mY(p).Real())
                    /(mX(p).Real()*mX(p).Real()+mY(p).Real()*mY(p).Real()+EPS20);

#if defined(USE_POSIX_THREAD)
        SURF=coreiFFT.iFFTMT(SURF,8);
#else
        SURF=coreiFFT.iFFT(SURF);
#endif  //USE_POSIX_THREAD
        surf.Allocation(SURF.GetSize());
        double zmin=MAX_REAL_NUMBER;
        for(size_t p=0; p<sizeall; p++)
        {
            surf(p)=SURF(p);
            zmin=BBDef::Min(surf(p),zmin);
        }
        for(size_t p=0; p<sizeall; p++)
            surf(p)=(surf(p)-zmin)/2.0;
    };

    //!Integration des gradients suivant la methode de SIMCHONY et CHELLAPPA
    /*!
        \param surf La surface.
        \param gx Les gradients suivant X.
        \param gy Les gradients suivant Y.
    */
    void SimchonyChellappa(CMatrix<double>& surf, const CMatrix<double>& gx, const CMatrix<double>& gy)
    {
        CSize2D sizesurf=gx.GetSize();
        size_t sizer=sizesurf[0];
        size_t sizec=sizesurf[1];
        CMatrixd gxx(sizesurf),gyy(sizesurf);
        //Compute div
        for(int r=0; r<int(sizer); r++)
        {
            int r0=BBDef::Min(r+1,int(sizer)-1);
            int r1=BBDef::Max(r-1,0);
            for(int c=0; c<int(sizec); c++)
            {
                int c0=BBDef::Min(c+1,int(sizec)-1);
                int c1=BBDef::Max(c-1,0);
                gyy(r,c)=0.5*(gy(r0,c)-gy(r1,c));
                gxx(r,c)=0.5*(gx(r,c0)-gx(r,c1));
            }
        }
        //Boundary conditions
        CMatrixd f=gxx+gyy;
        for(size_t r=1; r<sizer-1; r++)
        {
            f(r,0)=0.5*(gx(r,0)+gx(r,1));
            f(r,sizec-1)=0.5*(-gx(r,sizec-1)-gx(r,sizec-2));
        }
        for(size_t c=1; c<sizec-1; c++)
        {
            f(0,c)=0.5*(gy(0,c)-gy(1,c));
            f(sizer-1)=0.5*(-gy(sizer-1,c)-gy(sizer-2,c));
        }
        f(0,0)=0.5*(gy(0,0)+gy(1,0)+gx(0,0)+gx(0,1));
        f(sizer-1,0)=0.5*(-gy(sizer-1,0)-gy(sizer-2,0)+gx(sizer-1,0)+gx(sizer-1,1));
        f(0,sizec-1)=0.5*(gy(0,sizec-1)+gy(1,sizec-1)-gx(0,sizec-1)-gx(0,sizec-2));
        f(sizer-1,sizec-1)=0.5*(-gy(sizer-1,sizec-1)-gy(sizer-2,sizec-1)-gx(sizer-1,sizec-1)-gx(sizer-1,sizec-2));

        //Sine transform
        CDCT2D<double> coreDCT;
        CMatrix<double> F;
#if defined(USE_POSIX_THREAD)
        F=coreDCT.DCTMT(f,8);
#else
        F=coreDCT.DCT(f);
#endif  //USE_POSIX_THREAD
        for(size_t r=0; r<sizer; r++)
            for(size_t c=0; c<sizec; c++)
            {
                double d = 2.0*cos(PI*double(c)/double(sizec))-2.0;
                d += 2.0*cos(PI*double(r)/double(sizer))-2.0;
                F(r,c) /= d;
            }
        F(0,0)=0.5*F(0,1)+0.5*F(1,0);
#if defined(USE_POSIX_THREAD)
        surf=coreDCT.iDCTMT(F,8);
#else
        surf=coreDCT.iDCT(F);
#endif  //USE_POSIX_THREAD
    };
};
