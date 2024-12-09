#pragma once

#include <armadillo>
#include "basis.hpp"

/**
 * @brief Class for calculating and manipulating nuclear density
 */
class Density {
public:
    /**
     * @brief Calculate density using a naive approach (2D)
     * @param rho Density matrix
     * @param basis Basis object
     * @param rVals Vector of r values
     * @param zVals Vector of z values
     * @return arma::mat Calculated density
     */
    arma::mat calculate_density_naive(const arma::mat& rho, const Basis& basis, const arma::vec& rVals, const arma::vec& zVals);

    /**
     * @brief Calculate density using an optimized approach (2D)
     * @param rho Density matrix
     * @param basis Basis object
     * @param rVals Vector of r values
     * @param zVals Vector of z values
     * @return arma::mat Calculated density
     */
    arma::mat calculate_density_opt(const arma::mat& rho, const Basis& basis, const arma::vec& rVals, const arma::vec& zVals);

    /**
     * @brief Calculate density using a naive approach (3D)
     * @param rho Density matrix
     * @param basis Basis object
     * @param xVals Vector of x values
     * @param yVals Vector of y values
     * @param zVals Vector of z values
     * @return arma::cube Calculated density
     */
    arma::cube calculate_density_naive(const arma::mat& rho, const Basis& basis, const arma::vec& xVals, const arma::vec& yVals, const arma::vec& zVals);

    /**
     * @brief Save calculated density to a file
     * @param result Calculated density matrix
     * @param rVals Vector of r values
     * @param zVals Vector of z values
     * @param filename Name of the file to save the density
     */
    void save_density(const arma::mat& result, const arma::vec& rVals, const arma::vec& zVals, const std::string& filename);

    /**
     * @brief Convert a 3D cube to DF3 format
     * @param m Input 3D cube
     * @return std::string DF3 formatted string
     */
    std::string cubeToDf3(const arma::cube& m);
};