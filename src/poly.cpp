#include "poly.hpp"
#include <armadillo>

Poly::Poly()
{

}

arma::vec Poly::hermite(int n)
{
    return hermiteVals.row(n);
}

double Poly::evaluate(int n, double z) 
{

    arma::vec resultVec = arma::vec(n+1,arma::fill::zeros);

    resultVec[0] = 1;
    resultVec[1] = 2 * z;

    for(int i = 2; i < n + 1; i++)
    {
        resultVec[i] = 2 * z * resultVec[i-1] - 2 * (i-1) * resultVec(i-2);
    }

    return resultVec[n];
}


arma::mat Poly::calcHermite(int n, arma::vec zVals)
{
    hermiteVals.resize(n, zVals.n_elem);
    for(int i = 0; i < n; i++)
    {
        for(size_t j = 0; j < zVals.n_elem; j++)
        {
            hermiteVals[i, j] = evaluate(i, zVals[j]);
        } 
    }
           
    // return hermiteVals;

}

arma::vec Poly::laguerre(int m, int n)
{
    return laguerreVals.tube(m, n);
}