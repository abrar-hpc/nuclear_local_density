#pragma once
#include <armadillo>
#include <iostream>

class Basis
{
private:
    double b_perp;
    double b_z;

    unsigned int N;
    float Q;   

    double threshold;


    


    int mMax;
    arma::ivec nMax;
    arma::imat n_zMax;

    
    void calculate_maxquantumnumbers();

    arma::vec rPart(arma::vec r, int m, int n);
    arma::vec zPart(arma::vec z, int nz);

    double v(int i);

    arma::mat basisFunc(int m, int n, int n_z, arma::vec z, arma::vec r);

public:
    Basis(double b_perp, double b_z, unsigned int N, double Q, double threshold = 1);
};