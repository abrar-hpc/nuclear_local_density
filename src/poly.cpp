#include "poly.hpp"
#include <armadillo>

Poly::Poly()
{

}

arma::vec Poly::hermite(int n)
{
    return hermiteVals.row(n);
}

double Poly::evaluateHermite(int n, double z) 
{

    arma::vec resultVec = arma::zeros(n+1);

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
            hermiteVals.row(i)[j] = evaluateHermite(i, zVals[j]);
        } 
    }
           
    return hermiteVals;

}

arma::vec Poly::laguerre(int m, int n)
{
    return laguerreVals.tube(m, n);
}

double Poly::evaluateLaguerre(int m, int n, double z) 
{

    arma::mat resultMat = arma::zeros(m+1,n+1);


    resultMat.row(m)[0] = 1;
    resultMat.row(m)[1] = 1 - m - z;

    for (int i = 0; i < m + 1; i++)
    {    for(int j = 2; j < n + 1; j++)
        {
            resultMat.row(i)[j] = (2 + (m - 1 - z) / n) * resultMat.row(i)[j-1] - (1 + (m-1)/n) * resultMat.row(i)[j-2];
        }
    }

    return resultMat.row(m)[n];
}

arma::cube Poly::calcLaguerre(int m, int n, arma::vec zVals)
{
    laguerreVals.resize(m, n, zVals.n_elem);
    for(int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++){
            for(size_t k = 0; k < zVals.n_elem; k++)
            {
                laguerreVals.tube(i,j)[k] = evaluateLaguerre(i, j, zVals[k]);
            } 
        }
    }
           
    return laguerreVals;

}