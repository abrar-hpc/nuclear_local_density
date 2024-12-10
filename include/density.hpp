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
     * @brief Calculates the optimized local density.
     *
     * This function computes the local density using the provided density matrix, basis set,
     * and grid values for the x, y, and z coordinates.
     *
     * @param rho The density matrix (arma::mat).
     * @param basis The basis set used for the calculation (Basis).
     * @param xVals The grid values for the x coordinates (arma::vec).
     * @param yVals The grid values for the y coordinates (arma::vec).
     * @param zVals The grid values for the z coordinates (arma::vec).
     * @return arma::cube The calculated local density as a 3D cube.
     */
    arma::cube calculate_density_opt(arma::mat rho, Basis basis, arma::vec xVals, arma::vec yVals, arma::vec zVals);
    /**
     * @brief Saves the density data to a file.
     *
     * This function takes the computed density matrix and the corresponding
     * radial and axial values, and saves them to a specified file.
     *
     * @param result The matrix containing the density data.
     * @param rVals The vector containing the radial values.
     * @param zVals The vector containing the axial values.
     * @param filename The name of the file to save the data to.
     */
    void save_density(arma::mat result, arma::vec rVals, arma::vec zVals, std::string filename);

    /**
     * @brief Converts an Armadillo matrix to a nested std::vector.
     *
     * This function takes an Armadillo matrix as input and converts it into a
     * nested std::vector of doubles. Each row of the matrix is converted into
     * a std::vector, and these row vectors are stored in an outer std::vector.
     *
     * @param mat The Armadillo matrix to be converted.
     * @return A nested std::vector where each inner vector represents a row of the input matrix.
     */
    std::vector<std::vector<double>> mat_to_nested_vector(const arma::mat &mat) const;
    /**
     * @brief Converts an Armadillo cube to a nested std::vector.
     *
     * This function takes a 3D Armadillo cube and converts it into a
     * 3D nested std::vector of doubles.
     *
     * @param cube The Armadillo cube to be converted.
     * @return A 3D nested std::vector containing the same elements as the input cube.
     */
    std::vector<std::vector<std::vector<double>>> cube_to_nested_vector(const arma::cube &cube) const;

    /**
     * @brief Saves the given vector data and density cube to a JSON file.
     *
     * @param vector_data A map containing string keys and Armadillo vectors as values.
     * @param density An Armadillo cube representing the density data.
     * @param filename The name of the file to save the JSON data to.
     */
    void save_to_json(const std::map<std::string, arma::vec> &vector_data, const arma::cube &density, const std::string &filename) const;
    /**
     * @brief Saves the given vector data and density matrix to a JSON file.
     *
     * @param vector_data A map containing string keys and Armadillo vectors as values.
     * @param density An Armadillo matrix representing the density data.
     * @param filename The name of the file to save the JSON data to.
     */
    void save_to_json(const std::map<std::string, arma::vec> &vector_data, const arma::mat &density, const std::string &filename) const;
    /**
     * @brief Convert a 3D cube to DF3 format
     * @param m Input 3D cube
     * @return std::string DF3 formatted string
     */
    std::string cubeToDf3(const arma::cube &m);

    /**
     * @brief Saves a 3D Armadillo cube to a DF3 file.
     *
     * This function takes a 3D Armadillo cube and saves its contents to a file
     * in the DF3 format, which is commonly used for volumetric data.
     *
     * @param m The 3D Armadillo cube to be saved.
     * @param filename The name of the file where the cube will be saved.
     */
    void saveToDf3(const arma::cube &m, const std::string &filename);
};