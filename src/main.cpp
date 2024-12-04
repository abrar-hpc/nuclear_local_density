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
    arma::vec rVals = {3.1, 2.3, 1.0, 0.0, 0.1, 4.3, 9.2, 13.7};
    arma::vec zVals = {-10.1, -8.4, -1.0, 0.0, 0.1, 4.3, 9.2, 13.7};
    Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);
    arma::mat result = calculate_density_naive(rho, basis, rVals, zVals);
    nlohmann::json jsonResult;
    jsonResult["result"] = arma::conv_to<std::vector<std::vector<double>>>::from(result);
    std::ofstream outFile("data/results.json");
    outFile << jsonResult.dump(4);
    outFile.close();
    return 0;
}