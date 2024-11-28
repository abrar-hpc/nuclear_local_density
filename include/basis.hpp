#pragma once
#include <armadillo>
#include "poly.hpp"
#include <iostream>

class Basis {
private:
    double b_perp;  
    double bz;
    int n_max;
    double m_max;   
    Poly poly;   

    unsigned int N;
    float Q;   

    double threshold;     

public:
    int mMax;
    arma::ivec nMax;
    arma::imat n_zMax;  

    Basis(double b_perp, double bz, unsigned int N, double Q, double threshold = 1);

    arma::vec zPart(arma::vec z, int nz);
    arma::vec rPart(arma::vec r, int m, int n);

    void calculate_maxquantumnumbers();

    double v(int i);

    arma::mat basisFunc(int m, int n, int n_z, arma::vec z, arma::vec r);


};