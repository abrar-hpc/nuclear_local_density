#include "poly.hpp"
#include <armadillo>


void Poly::calcHermite(int maxOrder, arma::vec zVals) {
    int size = zVals.n_elem;
    hermitePolys = arma::mat(size, maxOrder + 1, arma::fill::zeros);

    hermitePolys.col(0).ones();             // H_0(z) = 1
    if (maxOrder > 0) {
        hermitePolys.col(1) = 2 * zVals;   // H_1(z) = 2z
    }

    for (int n = 2; n <= maxOrder; ++n) {
        hermitePolys.col(n) = 2 * zVals % hermitePolys.col(n - 1) - 2 * (n - 1) * hermitePolys.col(n - 2);
    }
}

arma::vec Poly::hermite(int n) {
    return hermitePolys.col(n);
}

void Poly::calcLaguerre(int maxM, int maxOrder, arma::vec zVals) {
    int size = zVals.n_elem;
    laguerrePolys = arma::cube(size, maxOrder + 1, maxM + 1, arma::fill::zeros);

    for (int m = 0; m <= maxM; ++m) {
        laguerrePolys.slice(m).col(0).ones();  // L_0^m(z) = 1
        if (maxOrder > 0) {
            laguerrePolys.slice(m).col(1) = 1 + m - zVals;  // L_1^m(z) = m + 1 - z
        }

        // Récurrence pour n >= 2
        for (int n = 2; n <= maxOrder; ++n) {
            laguerrePolys.slice(m).col(n) = ((2 * n + m - 1 - zVals) % laguerrePolys.slice(m).col(n - 1) 
                                            - (n + m - 1) * laguerrePolys.slice(m).col(n - 2)) / n;

        }
    }
}

arma::vec Poly::laguerre(int m, int n) {
    return laguerrePolys.slice(m).col(n);
}

