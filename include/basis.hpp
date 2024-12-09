#pragma once
#include <armadillo>
#include "poly.hpp"
#include <iostream>

/**
 * @brief Class representing the basis for nuclear calculations
 */
class Basis {
private:
    double b_perp;     ///< Perpendicular oscillator length
    double bz;         ///< Longitudinal oscillator length
    Poly poly;         ///< Polynomial object for calculations

    unsigned int N;    ///< Total number of oscillator quanta
    float Q;           ///< Deformation parameter

    double threshold;  ///< Threshold for basis truncation

public:
    int mMax;          ///< Maximum magnetic quantum number
    arma::ivec nMax;   ///< Maximum radial quantum number for each m
    arma::imat n_zMax; ///< Maximum longitudinal quantum number for each (m,n) pair

    /**
     * @brief Constructor for Basis class
     * @param b_perp Perpendicular oscillator length
     * @param bz Longitudinal oscillator length
     * @param N Total number of oscillator quanta
     * @param Q Deformation parameter
     * @param threshold Threshold for basis truncation (default: 1)
     */
    Basis(double b_perp, double bz, unsigned int N, double Q, double threshold = 1);

    /**
     * @brief Calculate the z-dependent part of the basis function
     * @param z Vector of z-coordinates
     * @param nz Longitudinal quantum number
     * @return arma::vec Z-dependent part of the basis function
     */
    arma::vec zPart(arma::vec z, int nz);

    /**
     * @brief Calculate the r-dependent part of the basis function
     * @param r Vector of r-coordinates
     * @param m Magnetic quantum number
     * @param n Radial quantum number
     * @return arma::vec R-dependent part of the basis function
     */
    arma::vec rPart(arma::vec r, int m, int n);

    /**
     * @brief Calculate the basis truncation based on the threshold
     */
    void calculate_truncation();

    /**
     * @brief Calculate the oscillator frequency for a given quantum number
     * @param i Quantum number
     * @return double Oscillator frequency
     */
    double nu(int i);

    /**
     * @brief Calculate the full basis function for given quantum numbers and coordinates
     * @param m Magnetic quantum number
     * @param n Radial quantum number
     * @param n_z Longitudinal quantum number
     * @param z Vector of z-coordinates
     * @param r Vector of r-coordinates
     * @return arma::mat Full basis function
     */
    arma::mat basisFunc(int m, int n, int n_z, arma::vec z, arma::vec r);
};