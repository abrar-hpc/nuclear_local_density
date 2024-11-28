#include "basis.hpp"
#include "poly.hpp"
#include <cmath>



Basis::Basis(double b_perp, double bz, unsigned int N, double Q, double threshold) : b_perp(b_perp), bz(bz), N(N), Q(Q), threshold(threshold)
{
    if ((N+2)*std::pow(Q, 2.0/3) < threshold - 1/2)
    {
        std::cerr << "Basis truncation parameters are too small." << std::endl;
    }
}


arma::vec Basis::zPart(arma::vec z, int nz) {
    arma::vec z2 = z / bz;
    double normFactor = 1.0 / (std::sqrt(bz * std::pow(2, nz) * std::sqrt(M_PI) * std::tgamma(nz + 1)));
    arma::vec expPart = arma::exp(-arma::square(z2) / (2.0));
    poly.calcHermite(nz, z2);  
    arma::vec hermitePart = poly.hermite(nz);

    return normFactor * expPart % hermitePart;
}



arma::vec Basis::rPart(arma::vec r, int m, int n) {
    arma::vec r2 = r / b_perp;
    double normFactor = 1.0 / (b_perp * std::sqrt(M_PI)) * std::sqrt(std::tgamma(n+1) / std::tgamma(n+m+1)); 
    arma::vec expPart = arma::exp(-arma::square(r2) / (2.0));
    poly.calcLaguerre(m, n, arma::square(r2)); 
    arma::vec radialPart = arma::pow(r2, m) % poly.laguerre(m, n);
    return normFactor * expPart % radialPart;
}


double Basis::v(int i){
    return (N + 2) * std::pow(Q, 2.0 / 3) + 0.5 - i * Q;
}

void Basis::calculate_maxquantumnumbers(){
}

