#pragma once

#include <armadillo>
#include <map>
#include "basis.hpp"

/**
 * @brief Class for calculating and manipulating nuclear density
 */
class Density
{
public:
    /**
     * @brief Calculate density using a naive approach (2D)
     * @param rho Density matrix
     * @param basis Basis object
     * @param rVals Vector of r values
     * @param zVals Vector of z values
     * @return arma::mat Calculated density
     */
    arma::mat calculate_density_naive(arma::mat rho, Basis basis, arma::vec rVals, arma::vec zVals);

    /**
     * @brief Calculate density using an optimized approach (2D)
     * @param rho Density matrix
     * @param basis Basis object
     * @param rVals Vector of r values
     * @param zVals Vector of z values
     * @return arma::mat Calculated density
     */
    arma::mat calculate_density_opt(arma::mat rho, Basis basis, arma::vec rVals, arma::vec zVals);

    /**
     * @brief Calculate density using a naive approach (3D)
     * @param rho Density matrix
     * @param basis Basis object
     * @param xVals Vector of x values
     * @param yVals Vector of y values
     * @param zVals Vector of z values
     * @return arma::cube Calculated density
     */
    arma::cube calculate_density_naive(arma::mat rho, Basis basis, arma::vec xVals, arma::vec yVals, arma::vec zVals);

    /**
     * @brief Save calculated density to a file
     * @param result Calculated density matrix
     * @param rVals Vector of r values
     * @param zVals Vector of z values
     * @param filename Name of the file to save the density
     */
    void save_density(arma::mat result, arma::vec rVals, arma::vec zVals, std::string filename);

    std::vector<std::vector<double>> mat_to_nested_vector(const arma::mat &mat) const;
    std::vector<std::vector<std::vector<double>>> cube_to_nested_vector(const arma::cube &cube) const;

    void save_to_json(const std::map<std::string, arma::vec> &vector_data, const arma::cube &density, const std::string &filename) const;
    void save_to_json(const std::map<std::string, arma::vec> &vector_data, const arma::mat &density, const std::string &filename) const;
    /**
     * @brief Convert a 3D cube to DF3 format
     * @param m Input 3D cube
     * @return std::string DF3 formatted string
     */
    std::string cubeToDf3(const arma::cube &m);

    void saveToDf3(const arma::cube &m, const std::string &filename);
};