#pragma once
#include <iostream>
#include <armadillo>


class Poly {
private:
    arma::mat hermitePolys;  
    arma::cube laguerrePolys;

public:
    void calcHermite(int maxOrder, arma::vec zVals);
    arma::vec hermite(int n);

    void calcLaguerre(int maxM, int maxOrder, arma::vec zVals);
    arma::vec laguerre(int m, int n);
};