#include "density.hpp"
#include <chrono>
#include "basis.hpp"
#include <armadillo>

arma::mat calculate_density_naive(arma::mat rho, Basis basis, arma::vec rVals, arma::vec zVals)
{
    uint i = 0;
    arma::mat result = arma::zeros(rVals.n_rows, zVals.n_rows); // number of points on r- and z- axes
    auto start = std::chrono::high_resolution_clock::now();
    for (int m = 0; m < basis.mMax; m++)
    {
        for (int n = 0; n < basis.nMax(m); n++)
        {
            for (int n_z = 0; n_z < basis.n_zMax(m, n); n_z++)
            {
                uint j = 0;
                arma::mat funcA = basis.basisFunc(m, n, n_z, zVals, rVals);

                for (int mp = 0; mp < basis.mMax; mp++)
                {
                    for (int np = 0; np < basis.nMax(mp); np++)
                    {
                        for (int n_zp = 0; n_zp < basis.n_zMax(mp, np); n_zp++)
                        {
                            arma::mat funcB = basis.basisFunc(mp, np, n_zp, zVals, rVals);
                            result += funcA % funcB * rho(i, j);
                            j++; // mat += mat % mat * double
                        }
                    }
                }
                i++;
            }
        }
    }

    int temps = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start).count();
    std::cout << temps << " ms" << std::endl;
    return result;
}