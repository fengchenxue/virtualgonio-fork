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
#include "Microfacet.hpp"

//===============================================================================
//== Private Methods
//===============================================================================
scalar PiecewiseLinearNDF::dx(size_t index, scalar theta) const
{
    return(m_dx[index].a*theta + m_dx[index].b);
}

scalar PiecewiseLinearNDF::dy(size_t index, scalar theta) const
{
    return(m_dy[index].a*theta + m_dy[index].b);
}

void PiecewiseLinearNDF::createLinearFunctions(std::vector<ThetaSector> & axis, const std::vector<float> & values)
{
    axis.clear();
    m_delta_theta = m_pi_2 / (static_cast<scalar>(values.size())-1.f);
    /* computing the isotropic normalization factor */
    scalar iso_norm_factor = 0.0f;
    scalar currentTheta = 0.0f;
    for(size_t i=0; i<values.size()-1; i++)
    {
        ThetaSector sector;
        scalar nextTheta = currentTheta + m_delta_theta;
        sector.a = (values[i+1]-values[i])/m_delta_theta;
        sector.b = values[i] - sector.a*currentTheta;

        iso_norm_factor += 2.0f*(sector.a * currentTheta + sector.b) * std::cos(2.0f * currentTheta);
        iso_norm_factor -= 2.0f*(sector.a * nextTheta + sector.b) * std::cos(2.0f * nextTheta);
        iso_norm_factor += sector.a * (std::sin(2.0f * nextTheta) - std::sin(2.0f * currentTheta));

        axis.push_back(sector);
        currentTheta = nextTheta;
    }
    iso_norm_factor *= m_pi_4;
    /* applying the isotropic normalization */
    if(iso_norm_factor > 0.0f)
    {
        for(size_t i=0; i<axis.size(); i++)
        {
            axis[i].a /= iso_norm_factor;
            axis[i].b /= iso_norm_factor;
        }
    }
}

void PiecewiseLinearNDF::normalization(void)
{
    m_dx0 = m_dx[0].b;
    m_dy0 = m_dy[0].b;
    if( Real::equivf(m_dx0+m_dy0,0.0f) )
    {
        m_dx0 = m_dy0 = 1.0f;
    }

    m_normalization = 0.5f*(m_dx0+m_dy0);
    scalar Ax = 0.f;
    scalar Ay = 0.f;
    scalar Vx = 0.f;
    scalar Vy = 0.f;
    scalar currentTheta = 0.f;
    for(size_t i=0; i<m_dy.size(); i++)
    {
        scalar nextTheta = currentTheta + m_delta_theta;
        scalar cosCurrentTheta = std::cos(2.f*currentTheta);
        scalar cosNextTheta = std::cos(2.f*nextTheta);
        scalar sinCurrentTheta = std::sin(2.f*currentTheta);
        scalar sinNextTheta = std::sin(2.f*nextTheta);

        scalar valX = 2.0f*(m_dx[i].a * currentTheta + m_dx[i].b) * cosCurrentTheta;
        valX -= 2.0f*(m_dx[i].a * nextTheta + m_dx[i].b) * cosNextTheta;
        valX += m_dx[i].a * (sinNextTheta - sinCurrentTheta);
        Vx += valX;
        m_dx[i].factor_cdf_theta = m_pi_4 * Vx * m_dy0 / m_normalization;

        scalar valY = 2.f*(m_dy[i].a * currentTheta + m_dy[i].b) * cosCurrentTheta;
        valY -= 2.f*(m_dy[i].a * nextTheta + m_dy[i].b) * cosNextTheta;
        valY += m_dy[i].a * (sinNextTheta - sinCurrentTheta);
        Vy +=  valY;
        m_dy[i].factor_cdf_theta = m_pi_4 * Vy * m_dx0 / m_normalization;

        Ax += m_dx[i].a * cosCurrentTheta - m_dx[i].a * cosNextTheta;
        Ax += 2.0f * (nextTheta - currentTheta) * (m_dx[i].a * (nextTheta + currentTheta) + 2.0f*m_dx[i].b);
        Ax += 2.0f * (m_dx[i].a * currentTheta + m_dx[i].b) * sinCurrentTheta - 2.0f * (m_dx[i].a * nextTheta + m_dx[i].b) * sinNextTheta;
        m_dx[i].A_GAF = Ax/8.0f;

        Ay += m_dy[i].a * cosCurrentTheta - m_dy[i].a * cosNextTheta;
        Ay += 2.0f * (nextTheta - currentTheta) * (m_dy[i].a * (nextTheta + currentTheta) + 2.0f*m_dy[i].b);
        Ay += 2.0f * (m_dy[i].a * currentTheta + m_dy[i].b) * sinCurrentTheta - 2.0f * (m_dy[i].a * nextTheta + m_dy[i].b) * sinNextTheta;
        m_dy[i].A_GAF = Ay/8.0f;

        currentTheta = nextTheta;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------
//--- Lambda helpers functions ------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------
scalar PiecewiseLinearNDF::samplePhi(float sample) const 
{
    scalar fact = (m_dy0-m_dx0)/(4.f*m_pi*(m_dy0+m_dx0));
    scalar a, c;

    if(sample >= 0.75f) 
    {
        a = m_3_pi_2;
        c = m_2_pi;
    } 
    else if(sample >= 0.5f) 
    {
        a = m_pi;
        c = m_3_pi_2;
    } 
    else if(sample >= 0.25f) 
    {
        a = m_pi_2;
        c = m_pi;
    } 
    else 
    {
        a = 0.0f;
        c = m_pi_2;
    }

    scalar phi = sample*m_2_pi;
    int it = 0;
    while (++it < 10) 
    {
        if(!(phi >= a && phi <= c)) {phi = 0.5f * (a + c);}
        scalar value = (phi/m_2_pi + fact*std::sin(2.0f*phi)) - sample;
        if(fabs(value) < 1e-5f){break;}

        /* Update bisection intervals */
        if (value > 0.f)
            c = phi;
        else
            a = phi;

        scalar derivative = 1.f/m_2_pi+2.f*fact*std::cos(2.f*phi);
        phi -= value/derivative;
    }

    return phi;
}
        
scalar PiecewiseLinearNDF::sampleTheta(float sample, scalar phi) const 
{
    scalar cos2phi = std::cos(phi);
    cos2phi *= cos2phi;
    scalar sin2phi = 1.f - cos2phi;

    scalar cdfprev = 0.f;
    scalar cdfcurr = 0.f;
    scalar chi = sample*(m_dy0*cos2phi+m_dx0*sin2phi)/m_normalization;
    int i = 0;

    do 
    {
        cdfprev = cdfcurr;
        cdfcurr = cos2phi*m_dx[i].factor_cdf_theta + sin2phi*m_dy[i].factor_cdf_theta;
        i++;
    } while(chi > cdfcurr && i < (int)m_dx.size());
    --i;

    scalar Aaniso = cos2phi*m_dy0*m_dx[i].a + sin2phi*m_dx0*m_dy[i].a;
    scalar Baniso = cos2phi*m_dy0*m_dx[i].b + sin2phi*m_dx0*m_dy[i].b;
    scalar C = m_normalization*(chi-cdfprev)/m_2_pi;

    scalar bmin = i*m_delta_theta;
    scalar bmax = bmin+m_delta_theta;
    scalar a = (cdfcurr-cdfprev)/m_delta_theta;
    scalar b = cdfprev-a*bmin;
    scalar theta = (chi-b)/a;

    scalar part1 = 2.f*(Aaniso*bmin+Baniso)*std::cos(2.f*bmin);
    scalar sinStart = std::sin(2.f*bmin);

    int it = 0;
    while (++it < 10) 
    {
        if (!(theta >= bmin && theta <= bmax))
            theta = 0.5f * (bmin + bmax);

        scalar cos2theta = std::cos(2.f*theta);
        scalar sin2theta = std::sin(2.f*theta);
        scalar value = part1 - 2.0f*(Aaniso*theta+Baniso)*cos2theta + Aaniso*(sin2theta - sinStart);
        value = value/8.0f - C;

        if (fabs(value) < 1e-5f)
            break;

        if (value > 0.0f)
            bmax = theta;
        else
            bmin = theta;

        scalar derivative = (Aaniso*theta + Baniso)*sin2theta/2.0f;
        theta -= value/derivative;
    }

    return theta;
}

//-----------------------------------------------------------------------------------------------------------------------------
//--- Lambda helpers functions ------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------
scalar PiecewiseLinearNDF::CFunc(const scalar &thetaO, const scalar &tanThetaO, const scalar &thetaM) const 
{
    if(thetaM >= m_pi_2)
        return(m_pi_2);
    if(thetaO >= m_pi_2 && thetaM <= 0.0)
        return(m_pi);

    scalar val = -1.0f/(tanThetaO*std::tan(thetaM));
    if(val > 1.0f)
        return(0.0);
    else if(val < (-1.0f))
        return(m_pi);
    return(std::acos(val));
}

scalar PiecewiseLinearNDF::part1(const scalar &C, const scalar &theta, const scalar & cos2phiO) const 
{
    scalar sinTheta = std::sin(theta);
    scalar sinTheta2 = sinTheta*sinTheta;
    scalar cos2C = std::cos(2.0f*C);
    scalar sinC = std::sin(C);

    scalar p1 = D(theta, 0.0f)*sinTheta2*(3.0f +cos2phiO*(cos2C - 2.0f*sinC)) * (sinC - 1.0f);
    p1 += D(theta, m_pi_2) * sinTheta2 * (3.0f - cos2phiO * (cos2C - 2.0f* sinC)) *  (sinC - 1.0f);
    return(p1);
}

scalar PiecewiseLinearNDF::part2(const scalar &C, const scalar &theta, const scalar & cos2phiO) const 
{
    scalar cosTheta = std::cos(theta);
    scalar sinTheta = std::sin(theta);
    scalar sin2C = std::sin(2.0f*C);

    scalar p2 = (D(theta, 0.0f)*cosTheta*sinTheta * (C + 0.5f*sin2C*cos2phiO));
    p2 += (D(theta, m_pi_2)*cosTheta*sinTheta * (C - 0.5f* sin2C * cos2phiO));
    return(p2);
}

scalar PiecewiseLinearNDF::lambda(
        const scalar &angle, 
        const int &k1, 
        const scalar &thetaK1, 
        const scalar &thetaO,
        const scalar &sinThetaO, 
        const scalar &cosThetaO,
        const scalar &cos2phiO
    ) const 
{
    scalar lamb = 0.0f;
    scalar tanThetaO = sinThetaO/cosThetaO;
    if(angle < m_pi_2) 
    {
        scalar val1 = 0.0f;
        scalar val2 = 0.0f;

        scalar CIcurr = CFunc(thetaO, tanThetaO, angle);
        scalar CInext = CFunc(thetaO, tanThetaO, thetaK1);
        scalar step = thetaK1 - angle;

        scalar part1Curr = part1(CIcurr, angle, cos2phiO);
        scalar part1Next = part1(CInext, thetaK1, cos2phiO);
        scalar part2Curr = part2(CIcurr, angle, cos2phiO);
        scalar part2Next = part2(CInext, thetaK1, cos2phiO);
        val1 += step*(part1Curr + part1Next);
        val2 += step*(part2Curr + part2Next);

        size_t i = k1;
        scalar thetaCurr = thetaK1;
        while(i < m_dx.size()) 
        {
            // === save previous step
            CIcurr = CInext;
            part1Curr = part1Next;
            part2Curr = part2Next;

            // === compute next step
            scalar thetaNext = thetaCurr + m_delta_theta;
            CInext = CFunc(thetaO, tanThetaO, thetaNext);
            part1Next = part1(CInext, thetaNext, cos2phiO);
            part2Next = part2(CInext, thetaNext, cos2phiO);

            val1 += m_delta_theta*(part1Curr + part1Next);
            val2 += m_delta_theta*(part2Curr + part2Next);

            thetaCurr = thetaNext;
            i++;
        }

        lamb = 0.5f*(val1*sinThetaO/3.0f + val2*cosThetaO);
    }
    return(lamb);
}



//===============================================================================
//== PUBLIC Methods
//===============================================================================
PiecewiseLinearNDF::PiecewiseLinearNDF(const std::vector<float> &X, const std::vector<float> &Y)
{
    createLinearFunctions(m_dx,X);
    createLinearFunctions(m_dy,Y);
    normalization();
}


/**
 * @brief Slope distribution evaluation function STUB
 */
scalar PiecewiseLinearNDF::P22(scalar  x, scalar y) const
{
    scalar dothh = x*x + y*y + 1.f;
    Vec3f wh = (1.f / std::sqrt(dothh)) * Vec3f(-x,-y,1.f);
    
    scalar cos_theta = Frame3f::cos_theta(wh);
    if(cos_theta<=0.)
        return(0.);
    
    scalar cos_theta_sqr = cos_theta*cos_theta;
    return( D(wh) * cos_theta_sqr * cos_theta_sqr );
}


/**
 * @brief Normal distribution evaluation function
 * 
 * 
 * @param wh        The microfacet normal (half-vector)
 * @return float    \f$  D(\omega_h) \f$   
 */
scalar PiecewiseLinearNDF::D(const Vec3f & wh) const
{
    scalar cos_theta = Frame3f::cos_theta(wh);
    if(cos_theta<=0.)
        return(0.);
    
    scalar theta = std::acos(cos_theta);
    size_t index = Real::min( static_cast<size_t>(std::floor(theta/m_delta_theta)) , m_dx.size()-1 );
    scalar cos_phi_sqr = Frame3f::cos_2_phi(wh);
    scalar sin_phi_sqr = 1.0f - cos_phi_sqr;

    return( (cos_phi_sqr*m_dy0*dx(index,theta) + sin_phi_sqr*m_dx0*dy(index,theta))/m_normalization );
}

/**
 * @brief Normal distribution evaluation function using spherical coordinates
 */
scalar PiecewiseLinearNDF::D(const scalar & theta, const scalar & phi) const
{
    int index = static_cast<int>( Real::min( (size_t)std::floor(theta/m_delta_theta), m_dx.size()-1 ) );
    scalar cos_phi = std::cos(phi);
    scalar cos_phi_sqr = cos_phi*cos_phi;
    scalar sin_phi_sqr = 1.0f - cos_phi_sqr;
    return( (cos_phi_sqr*m_dy0*dx(index,theta) + sin_phi_sqr*m_dx0*dy(index,theta))/m_normalization );
}
        
/**
 * @brief Smith's shadowing-masking term for a single direction
 * 
 * @param w         a direction vector
 * @param wh        the microfacet normal
 * @return scalar    \f$ G(\omega,\omega_h) \f$
 */
scalar PiecewiseLinearNDF::G1(const Vec3f & w, const Vec3f & wh) const
{
    scalar cos_theta = Frame3f::cos_theta(w);
    if(cos_theta<=0.f)
        return(0.f);
    if(cos_theta>=1.f)
        return(1.f);

    scalar theta = std::acos(cos_theta);
    scalar sin_theta = Frame3f::sin_theta(w);
    // we compute cos(2*phi)
    scalar cos_2_phi = 1.f - 2.f*(w.y*w.y) / Frame3f::sin_2_theta(w);

    /* Get the angle sector index */
    scalar angle = m_pi_2-theta;
    int k = (int)(angle/m_delta_theta);
    /* prepare the needed elements */
    scalar thetaK  = k*m_delta_theta;
    scalar thetaK1 = thetaK + m_delta_theta;

    scalar cos2k  = std::cos(2.0f * thetaK);
    scalar sin2k  = std::sin(2.0f * thetaK);
    scalar cos2k1 = std::cos(2.0f * thetaK1);
    scalar sin2k1 = std::sin(2.0f * thetaK1);
    scalar cos2o  = std::cos(2.0f * theta);
    scalar sin2o  = std::sin(2.0f * theta);

    scalar fact1 = (sin_theta*m_dy0*(3.0f + cos_2_phi))/(3.0f * m_normalization);
    scalar fact2 = (sin_theta*m_dx0*(3.0f - cos_2_phi))/(3.0f * m_normalization);
    scalar fact3 = cos_theta/2.0f;

    /* Compute parts of the GAF integral */
    scalar I1 = m_dx.back().A_GAF - (k>0?m_dx[k-1].A_GAF:0.0f);
    I1 -= 0.125f*(m_dx[k].a * (cos2k + cos2o) + \
                    2.0f*(angle - thetaK)*(m_dx[k].a * (thetaK + angle) + 2.0f*m_dx[k].b) + \
                    2.0f*(m_dx[k].a*thetaK + m_dx[k].b)*sin2k - \
                    2.0f*(m_dx[k].a*angle + m_dx[k].b)*sin2o \
                    );
    I1 *= fact1;

    scalar I2 = m_dy.back().A_GAF - (k>0?m_dy[k-1].A_GAF:0.0f);
    I2 -= 0.125f*(m_dy[k].a * (cos2k + cos2o) + \
                    2.0f*(angle - thetaK)*(m_dy[k].a * (thetaK + angle) + 2.0f*m_dy[k].b) + \
                    2.0f*(m_dy[k].a*thetaK + m_dy[k].b)*sin2k - \
                    2.0f*(m_dy[k].a*angle + m_dy[k].b)*sin2o \
                    );
    I2 *= fact2;

    scalar I3 = 1.0f + 0.5f*((k>0?m_dx[k-1].factor_cdf_theta:0.0f) -  (k>=((int)m_dx.size()-1)?0.0f:(m_dx[m_dx.size()-1].factor_cdf_theta - m_dx[k].factor_cdf_theta)));
    I3 += 0.5f*((k>0?m_dy[k-1].factor_cdf_theta:0.0f) -  (k>=((int)m_dy.size()-1)?0.0f:(m_dy[m_dy.size()-1].factor_cdf_theta - m_dy[k].factor_cdf_theta)));
    I3 += m_pi * m_dy0 * (4.0f * (m_dx[k].a*angle + m_dx[k].b) * cos2o + \
                                    m_dx[k].a*(2.0f*sin2o - sin2k - sin2k1) + \
                                    2.0f*(m_dx[k].a*thetaK + m_dx[k].b)*cos2k + \
                                    2.0f*(m_dx[k].a*thetaK1 + m_dx[k].b)*cos2k1) / (8.0f*m_normalization);
    I3 += m_pi * m_dx0 * (4.0f * (m_dy[k].a*angle + m_dy[k].b) * cos2o + \
                                    m_dy[k].a*(2.0f*sin2o - sin2k - sin2k1) + \
                                    2.0f*(m_dy[k].a*thetaK + m_dy[k].b)*cos2k + \
                                    2.0f*(m_dy[k].a*thetaK1 + m_dy[k].b)*cos2k1) / (8.0f*m_normalization);
    I3 *= fact3;

    scalar lamb = lambda(angle, k+1, thetaK1, theta, sin_theta, cos_theta, cos_2_phi);
    scalar sum = I1+I2+I3+lamb;
    if(sum <= 0.0f) {return(0.0f);}
    return Real::min(Real::max(cos_theta/sum,0.0f),1.0f);
}
        
/**
 * @brief Correlated Smith's shadowing-masking term
 * 
 * @param wi        the incident direction
 * @param wo        the outgoing direction
 * @param wh        the microfacet normal
 * @return scalar    \f$ G(\omega_i, \omega_o, \omega_h) \f$
 */
scalar PiecewiseLinearNDF::GAFcorrelated(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const
{
    scalar g_wo = G1(wo,wh);
    if(g_wo<=0.0f){return(0.f);}
    scalar g_wi = G1(wi,wh);
    if(g_wi<=0.0f){return(0.f);}
    scalar lambda_o = 1.f/g_wo;
    scalar lambda_i = 1.f/g_wi;
    scalar gaf = 1.0f/(lambda_o+lambda_i-1.f);
    return Real::max(0.f, Real::min(1.f, gaf));
}

/**
 * @brief Sample the microfacet normal distribution
 * 
 * @param u         an uniformly distributed 2D sample
 * @return Vec3f    the sampled normal
 */
Vec3f PiecewiseLinearNDF::sample(float u1, float u2) const
{
    scalar phi = samplePhi( ToScalar(u1) );
    scalar theta = sampleTheta( ToScalar(u2) , phi );
    return Conversion::polar_to_cartesian( theta , phi );
}