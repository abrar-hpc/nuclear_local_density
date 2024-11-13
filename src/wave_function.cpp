#include "wave_function.hpp"
#include "physical_constants.hpp"
#include <cmath>
arma::vec WaveFunction::Z(double z, double b_z){
    double norm = 1.0 / std::sqrt(b_z*std::pow(2, n_z)*std::sqrt(M_PI)*std::tgamma(n_z+1));
    arma::vec hermiteVec = poly.hermite(n_z); 
    return norm * std::exp(-z*z/(2*b_z*b_z)) * hermiteVec;
}

arma::vec WaveFunction::R(double r, double b_perp){
    double norm = (1/b_perp) * std::sqrt(std::tgamma(n+1)/(std::tgamma(n+std::abs(m)+1)*M_PI));
    arma::vec laguerreVec = poly.laguerre(m,n);
    return norm * std::pow(r/b_perp, std::abs(m)) * std::exp(-r*r/(2*b_perp*b_perp)) * laguerreVec;
}