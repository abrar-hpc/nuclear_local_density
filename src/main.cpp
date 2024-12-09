// #include <iostream>
#include "poly.hpp"
#include "basis.hpp"
#include "density.hpp"
#include "json.hpp"
#include <iostream>
#include <armadillo>
using json = nlohmann::json;
// #include "1d_oscillator.hpp"
// #include <iomanip>
int main()
{
    arma::mat rho;
    rho.load("data/rho.arma", arma::arma_ascii);
    arma::vec rVals = arma::linspace(-10,10,32);
    arma::vec zVals = arma::linspace(-10,10,32);
    Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);
    Density density;
    arma::mat result = density.calculate_density_naive(rho, basis, rVals, zVals);

    density.save_density(result, rVals, zVals, "data/density.json");
}