// #include <iostream>
#include "poly.hpp"
#include "basis.hpp"
#include "density.hpp"
#include "json.hpp"
#include <iostream>
#include <armadillo>
#include <map>
#include <chrono>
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
    std::cout << "Calculating density (optimal)..." << std::endl;
    auto start1 = std::chrono::high_resolution_clock::now();
    arma::mat result_opt = density.calculate_density_opt(rho, basis, rVals, zVals);
    int temps1 = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start1).count();
    std::cout << "Total (opt): " << temps1 << " ms" << std::endl;
    std::cout << "Calculating density (naive)..." << std::endl;
    auto start2 = std::chrono::high_resolution_clock::now();
    arma::mat result = density.calculate_density_naive(rho, basis, rVals, zVals);
    int temps2 = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start2).count();
    std::cout << "Total (naive): " << temps2 << " ms" << std::endl;
    std::map<std::string, arma::vec> vector_data = {
        {"rVals", rVals},
        {"zVals", zVals}};

    arma::vec xVals = arma::linspace(-10, 10, 32);
    arma::vec yVals = arma::linspace(-10, 10, 32);
    auto start3 = std::chrono::high_resolution_clock::now();
    std::cout << "Calculating 3D density (naive)..." << std::endl;
    arma::cube result3d = density.calculate_density_naive(rho, basis, xVals, yVals, zVals);
    int temps3 = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start3).count();
    std::cout << "Total (naive): " << temps3 << " ms" << std::endl;
    auto start4 = std::chrono::high_resolution_clock::now();
    std::cout << "Calculating 3D density (optimal)..." << std::endl;
    arma::cube result3d_opt = density.calculate_density_opt(rho, basis, xVals, yVals, zVals);
    int temps4 = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start4).count();
    std::cout << "Total (opt): " << temps4 << " ms" << std::endl;

    std::map<std::string, arma::vec> vector_data_3d = {
        {"xVals", xVals},
        {"yVals", yVals},
        {"zVals", zVals}};

    density.save_to_json(vector_data, result, "data/density.json");
    density.save_to_json(vector_data_3d, result3d_opt, "data/density3d.json");

    density.saveToDf3(result3d_opt, "data/example.df3");
    density.saveToDf3(result3d, "data/example_naive.df3");
}