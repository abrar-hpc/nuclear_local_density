#pragma once
#include <iostream>
#include <armadillo>


/**
 * @class Poly
 * @brief Represents Hermite and generalized Laguerre polynomials up to a specified degree.
 *
 * @details ...
 */
class Poly
{
public:
    
    Poly();

    arma::vec hermite(int n);

    double evaluateHermite(int n, double z);

    arma::mat calcHermite(int n, arma::vec zVals);

    arma::vec laguerre(int m, int n);

    double evaluateLaguerre(int m, int n, double z);

    arma::cube calcLaguerre(int m, int n, arma::vec zVals);

private:
    int nh;
    int ml, nl;
    arma::mat hermiteVals;
    arma::cube laguerreVals;
};