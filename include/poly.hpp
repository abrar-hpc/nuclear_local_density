#pragma once
#include <iostream>
#include <armadillo>


class Poly {
public:
    Poly();

    arma::mat hermiteVals;  
    arma::cube laguerreVals; 

    arma::vec hermite(int n);  
    double evaluateHermite(int n, double z);  

    void calcHermite(int n, arma::vec zVals); 

    arma::vec laguerre(int m, int n); 
    double evaluateLaguerre(int m, int n, double z);

    void calcLaguerre(int m, int n, arma::vec zVals); 
};