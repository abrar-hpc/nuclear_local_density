#include "poly.hpp"
#include <armadillo>

Poly::Poly()
{

}

arma::vec Poly::hermite(int n)
{
    return hermiteVals.row(n).t();
}

double Poly::evaluateHermite(int n, double z) 
{

    if (n == 0) return 1.0;
    if (n == 1) return 2.0 * z;

    double h_n_minus_2 = 1.0;
    double h_n_minus_1 = 2.0 * z;
    double h_n = 0.0;

    for (int i = 2; i <= n; ++i) {
        h_n = 2.0 * z * h_n_minus_1 - 2.0 * (i - 1) * h_n_minus_2;
        h_n_minus_2 = h_n_minus_1;
        h_n_minus_1 = h_n;
    }

    return h_n;
}


void Poly::calcHermite(int n, arma::vec zVals)
{
    hermiteVals.resize(n, zVals.n_elem);
    for(int i = 0; i < n; i++)
    {
        for(size_t j = 0; j < zVals.n_elem; j++)
        {
            hermiteVals(i, j) = evaluateHermite(i, zVals[j]);
        } 
    }
}

arma::vec Poly::laguerre(int m, int n)
{
    return laguerreVals.tube(m, n);
}

double Poly::evaluateLaguerre(int m, int n, double z) 
{

    if (n == 0) return 1.0;
    if (n == 1) return 1.0 + m - z;

    double l_n_minus_2 = 1.0;
    double l_n_minus_1 = 1.0 + m - z;
    double l_n = 0.0;

    for (int i = 2; i <= n; ++i) {
        l_n = ((2 * i - 1 + m - z) * l_n_minus_1 - (i - 1 + m) * l_n_minus_2) / i;
        l_n_minus_2 = l_n_minus_1;
        l_n_minus_1 = l_n;
    }

    return l_n;
}

void Poly::calcLaguerre(int m, int n, arma::vec zVals)
{
    laguerreVals.resize(m, n, zVals.n_elem);
    for(int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++){
            for(size_t k = 0; k < zVals.n_elem; k++)
            {
                laguerreVals(i, j, k) = evaluateLaguerre(i, j, zVals[k]);
            } 
        }
    }
}