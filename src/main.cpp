// #include <iostream>
#include "poly.hpp"
#include "basis.hpp"
#include "density.hpp"
#include "json.hpp"
#include <iostream>
#include <armadillo>
#include <map>
using json = nlohmann::json;
// #include "1d_oscillator.hpp"
// #include <iomanip>
int main()
{
    arma::mat rho;
    rho.load("data/rho.arma", arma::arma_ascii);
    arma::vec rVals = arma::linspace(-10, 10, 32);
    arma::vec zVals = arma::linspace(-20, 20, 64);
    Basis basis(1.935801664793151, 2.829683956491218, 14, 1.3);
    Density density;
    arma::mat result = density.calculate_density_naive(rho, basis, rVals, zVals);

    std::map<std::string, arma::vec> vector_data = {
        {"rVals", rVals},
        {"zVals", zVals}};

    density.save_density(result, rVals, zVals, "data/density.json");
    arma::vec xVals = arma::linspace(-10, 10, 32);
    arma::vec yVals = arma::linspace(-10, 10, 32);
    arma::cube result3d = density.calculate_density_naive(rho, basis, xVals, yVals, zVals);

    std::map<std::string, arma::vec> vector_data_3d = {
        {"xVals", xVals},
        {"yVals", yVals},
        {"zVals", zVals}};
    density.save_to_json(vector_data, result, "data/density.json");
    density.save_to_json(vector_data_3d, result3d, "data/density3d.json");

    density.saveToDf3(result3d, "data/example.df3");
}