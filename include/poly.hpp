#pragma once
#include <iostream>
#include <armadillo>

/**
 * @brief Class for calculating and storing Hermite and Laguerre polynomials
 */
class Poly {
private:
    arma::mat hermitePolys;   ///< Matrix to store pre-calculated Hermite polynomials
    arma::cube laguerrePolys; ///< 3D array to store pre-calculated Laguerre polynomials

public:
    /**
     * @brief Calculate Hermite polynomials up to a maximum order
     * @param maxOrder The maximum order of Hermite polynomials to calculate
     * @param zVals Vector of z values for which to calculate the polynomials
     */
    void calcHermite(int maxOrder, arma::vec zVals);

    /**
     * @brief Retrieve a specific Hermite polynomial
     * @param n The order of the Hermite polynomial to retrieve
     * @return arma::vec The requested Hermite polynomial
     */
    arma::vec hermite(int n);

    /**
     * @brief Calculate Laguerre polynomials up to maximum m and order
     * @param maxM The maximum m value for Laguerre polynomials
     * @param maxOrder The maximum order of Laguerre polynomials to calculate
     * @param zVals Vector of z values for which to calculate the polynomials
     */
    void calcLaguerre(int maxM, int maxOrder, arma::vec zVals);

    /**
     * @brief Retrieve a specific Laguerre polynomial
     * @param m The m value of the Laguerre polynomial
     * @param n The order of the Laguerre polynomial
     * @return arma::vec The requested Laguerre polynomial
     */
    arma::vec laguerre(int m, int n);
};
