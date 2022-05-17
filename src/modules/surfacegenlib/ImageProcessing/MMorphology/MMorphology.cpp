#include "MMorphology.h"

namespace MMorpho
{
///Fonctions pour l'element structurant
    bool CEBin2D::Create(const CArray2Db& es)
    {
        //Center of the matrix
        size_t sr=es.GetSizeRow();
        size_t sc=es.GetSizeCol();
        int nrc=(int)ceil(sr/2.0);
        int ncc=(int)ceil(sc/2.0);

        //Number of value
        int nActive=0;
        for(size_t p=0; p<sr*sc; p++)
            if(es(p))
                nActive++;
        if(nActive==0)
            return false;
        //Create element
        (*this).Allocation(nActive);
        nActive=0;
        for(size_t r=0; r<sr; r++)
            for(size_t c=0; c<sc; c++)
                if(es(r,c))
                    (*this)(nActive++)=CPoint2Di(int(r)-nrc,int(c)-ncc);
        return true;
    }

    bool CEBin2D::Square(int row, int col)
    {
        if(row<=0 || col<=0)
            return false;
        (*this).Allocation(row*col);
        //Center of the element
        size_t rowc=(size_t)ceil(row/2);
        size_t colc=(size_t)ceil(col/2);
        size_t nActive=0;
        for(size_t r=0; r<size_t(row); r++)
            for(size_t c=0; c<size_t(col); c++)
                (*this)(nActive++)=CPoint2Di(int(r)-int(rowc),int(c)-int(colc));
        return true;
    }

    void CEBin2D::InitLine(CArray1Di& X, CArray1Di&Y, int x1, int y1, int x2, int y2)
    {
        int dx = int(fabs(x1-x2));
        int dy = int(fabs(y1-y2));

        if(dx==0 && dy==0)
            return;

        int t;
        float m;
        bool flip=false;

        if(dx >= dy)
        {
            if(x1 > x2)
            {
                t=x1; x1=x2; x2=t;
                t=y1; y1=y2; y2=t;
                flip = true;
            }
            m=float(y2-y1)/float(x2-x1);
            X.Allocation(x2-x1+1);
            Y.Allocation(x2-x1+1);
            for(int p=0; p<=x2-x1; p++)
            {
                X(p) = x1+p;
                Y(p) = (int)round(float(y1)+m*float(X(p)-x1));
            }
        }
        else
        {
            if(y1 > y2)
            {
                t=x1; x1=x2; x2=t;
                t=y1; y1=y2; y2=t;
                flip = true;
            }
            m = float(x2-x1)/float(y2-y1);
            X.Allocation(y2-y1+1);
            Y.Allocation(y2-y1+1);
            for(int p=0; p<=y2-y1; p++)
            {
                Y(p)=y1+p;
                X(p) = (int)round(float(x1)+m*float(Y(p)-y1));
            }
        }
        if(flip)
        {
            Y.Flip();
            X.Flip();
        }
    }

    bool CEBin2D::Line(int size, int deg)
    {
        float theta=float(BBDef::DegToRad(float(deg)));
        int x = (int)round(float(size-1)/2.0 * cos(theta));
        int y = -(int)round(float(size-1)/2.0 * sin(theta));
        CArray1Di X,Y;
        InitLine(X,Y,-x,-y,x,y);
        (*this).Allocation(X.GetSize());
        for(size_t p=0; p<X.GetSize(); p++)
            (*this)(p) = CPoint2Di(-Y(p),X(p));
        return true;

    }

    bool CEBin2D::Disk(int radius)
    {
        CArray2Db es(radius*2+1,radius*2+1);
        es.Zero();
        int r2=radius*radius;
        int xyc=radius;
        for(size_t yy=(xyc-radius); yy<=(xyc+radius); yy++)
            es(yy,xyc)=true;
        for(size_t x=1; x<=size_t(radius); x++)
        {
            size_t y=size_t(sqrt(double(r2)-double(x*x))+0.5);
            for(size_t yy=(xyc-y); yy<=(xyc+y); yy++)
            {
                es(yy,xyc-x)=true;
                es(yy,xyc+x)=true;
            }
        }
        return Create(es);
    }

///Fonctions pour la morphologie mathematique

    CMatrixb Dilation(CMatrixb& m, CEBin2D& e)
    {
        CMatrixb mout(m.GetSize());
        mout.Zero();
        //List of relative position
        //size_t srow=m.GetSizeRow();
        size_t scol=m.GetSizeCol();
        CArray1Di rp(e.GetSize());
        int emin=0, emax=0;
        for(size_t i=0; i<e.GetSize(); i++)
        {
            rp(i)=int(scol)*e(i)[0]+e(i)[1];
            emin=BBDef::Min(emin,rp(i));
            emax=BBDef::Max(emax,rp(i));
        }
        //Apply element to matrix
        size_t sm=m.GetSize();
        size_t se=e.GetSize();
        for(int p=0; p<int(sm); p++)
            if(m(p))
            {
                for(int pe=0; pe<int(se); pe++)
                {
                    int pm=p+rp(pe);
                    if(pm>=0 && pm<int(sm))
                        mout(pm)=true;
                }
            }
        return mout;
    }

    CMatrixb Erosion(CMatrixb& m, CEBin2D& e)
    {
        CMatrixb mout(m.GetSize());
        mout.Zero();
        //List of relative position
        //size_t srow=m.GetSizeRow();
        size_t scol=m.GetSizeCol();
        CArray1Di rp(e.GetSize());
        int emin=0, emax=0;
        for(size_t i=0; i<e.GetSize(); i++)
        {
            rp(i)=int(scol)*e(i)[0]+e(i)[1];
            emin=BBDef::Min(emin,rp(i));
            emax=BBDef::Max(emax,rp(i));
        }
        //Apply element to matrix
        size_t sm=m.GetSize();
        size_t se=e.GetSize();
        for(int p=0; p<int(sm); p++)
            if(m(p))
            {
                bool aux=true;
                int pe=0;
                while(pe<int(se) && aux)
                {
                    int pm=p+rp(pe);
                    if(pm>=0 && pm<int(sm))
                    {
                        if(!m(pm))
                            aux=false;
                    }
                    else
                        aux=false;
                    pe++;
                }
                mout(p)=aux;
            }
        return mout;
    }

    CMatrixb Opening(CMatrixb& m, CEBin2D& e)
    {
        CMatrixb mout=Erosion(m,e);
        return Dilation(mout,e);
    }

    CMatrixb Closing(CMatrixb& m, CEBin2D& e)
    {
        CMatrixb mout=Dilation(m,e);
        return Erosion(mout,e);
    }

}//namespace MMorpho
