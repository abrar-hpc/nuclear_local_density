#include "basis.hpp"
#include <cmath>
Basis::Basis(double b_perp, double b_z, unsigned int N, double Q, double threshold) : b_perp(b_perp), b_z(b_z), N(N), Q(Q), threshold(threshold)
{
    if ((N+2)*std::pow(Q, 2.0/3) < threshold - 1/2)
    {
        std::cerr << "Basis truncation parameters are too small." << std::endl;
    }
}


double Basis::v(int i){
    return (N + 2) * std::pow(Q, 2.0 / 3) + 0.5 - i * Q;
}

void Basis::calculate_maxquantumnumbers(){
}
