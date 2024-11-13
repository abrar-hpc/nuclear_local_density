#include "poly.hpp"
#include <armadillo>
class WaveFunction{
    private:
        double m;
        int n;
        int n_z;
        Poly poly;
    public:
        double psi(double r, double theta, double z);
        arma::vec Z(double z, double b_z);
        arma::vec R(double r, double b_perp);
};