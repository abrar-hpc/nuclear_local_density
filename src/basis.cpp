#include "basis.hpp"
#include "poly.hpp"
#include <cmath>



Basis::Basis(double b_perp, double bz, unsigned int N, double Q, double threshold) : b_perp(b_perp), bz(bz), N(N), Q(Q), threshold(threshold)
{
    if ((N+2)*std::pow(Q, 2.0/3) < threshold - 1/2)
    {
        std::cerr << "Basis truncation parameters are too small." << std::endl;
    }
    calculate_truncation();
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


double Basis::nu(int i){
    return (N + 2) * std::pow(Q, 2.0 / 3) + 0.5 - i * Q;
}

void Basis::calculate_truncation(){

    // Calcul de mMax
    for(mMax = 0; nu(mMax) >= 1; ++mMax);
    --mMax;

    // Calcul de nMax pour chaque m
    nMax = arma::ivec(mMax);  // Vecteur de mMax éléments
    for (int m = 0; m < mMax; ++m) {
        nMax[m] = static_cast<int>(0.5 * (mMax - m - 1) + 1);
    }

    // Calcul de n_zMax pour chaque (m, n)
    n_zMax = arma::imat(mMax, nMax.max());
    for (int m = 0; m < mMax; ++m) {
        for (int n = 0; n < nMax[m]; ++n) {
            n_zMax(m, n) = static_cast<int>(nu(m + 2 * n + 1));
        }
    }

}

arma::mat Basis::basisFunc(int m, int n, int n_z, arma::vec zVals, arma::vec rVals) {
    arma::vec zPartVec = zPart(zVals, n_z);
    arma::vec rPartVec = rPart(rVals, m, n);
    arma::vec kronVec = arma::kron(zPartVec, rPartVec);
    arma::mat result = arma::reshape(kronVec, rPartVec.n_rows, zPartVec.n_rows);
    return result;
}