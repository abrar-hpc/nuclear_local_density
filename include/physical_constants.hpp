#pragma once
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/**
 * @namespace Constants
 * @brief Contains fundamental physical constants.
 *
 * This namespace includes several important physical constants used in various calculations.
 *
 * @var Constants::h
 * Planck's constant [J.s].
 *
 * @var Constants::c
 * Speed of light in vacuum [m.s⁻¹].
 *
 * @var Constants::e
 * Elementary charge [C]. (Currently unused)
 *
 * @var Constants::m_e
 * Mass of an electron [kg].
 *
 * @var Constants::h_barre
 * Reduced Planck's constant \f[\frac{h}{2\pi}\f] [J.s].
 * 
 * @var Constants::lambda_uv
 * Wavelength for ultraviolet light [m].
 * 
 * @var Constants::omega_uv
 * Angular frequency for ultraviolet light [rad.s⁻¹].
 * 
 * @var Constants::lambda_ir
 * Wavelength for infrared light [m].
 * 
 * @var Constants::omega_ir
 * Angular frequency for infrared light [rad.s⁻¹].
 * 
 * @var Constants::lambda_radio
 * Wavelength for radio light [m].
 * 
 * @var Constants::omega_radio
 * Angular frequency for radio light [rad.s⁻¹].
 */
namespace Constants
{
    const double h = 6.62607015e-34;   ///< Constante de Planck [J.s]
    const double c = 2.99792458e+08;   ///< Célérité de la lumière [m.s-¹]
    const double e = 1.602176634e-19;  ///< Charge élémentaire [C] (inutile pour le moment)
    const double m_e = 9.10938356e-31; ///< Masse d'un électron [kg]

    const double h_barre = h / (2.0 * M_PI); ///< Constante de Planck réduite [J.s]

    const double lambda_uv = 1.0e-7; ///< Longueur d'onde pour les UV [m]
    const double omega_uv = 2.0 * M_PI * c / lambda_uv; ///< Fréquence angulaire pour les UV [rad.s-¹]

    const double lambda_ir = 1.0e-6; ///< Longueur d'onde pour l'infrarouge [m]
    const double omega_ir = 2.0 * M_PI * c / lambda_ir; ///< Fréquence angulaire pour l'infrarouge [rad.s-¹]

    const double lambda_radio = 1.0; ///< Longueur d'onde pour les ondes radio [m]
    const double omega_radio = 2.0 * M_PI * c / lambda_radio; ///< Fréquence angulaire pour les ondes radio [rad.s-¹]
}
