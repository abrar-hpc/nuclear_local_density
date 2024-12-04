#include <armadillo>
#include "basis.hpp"
arma::mat calculate_density_naive(arma::mat rho, Basis basis, arma::vec rVals, arma::vec zVals);
arma::cube calculate_density_naive(arma::mat rho, Basis basis, arma::vec xVals, arma::vec yVals, arma::vec zVals);
void save_density(arma::mat result, arma::vec rVals, arma::vec zVals, std::string filename);
std::string cubeToDf3(const arma::cube &m);