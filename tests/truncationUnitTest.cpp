#include <gtest/gtest.h>
#include <armadillo>
#include "basis.hpp"

class BasisTest : public ::testing::Test {
protected:
    Basis basis{1.935801664793151, 2.829683956491218, 14, 1.3}; // Paramètres du test
};

// Test pour mMax
TEST_F(BasisTest, TestMMax) {
    EXPECT_EQ(basis.mMax, 14);
}

// Test pour nMax
TEST_F(BasisTest, TestNMax) {
    arma::ivec expected_nMax = {7, 7, 6, 6, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1};
    EXPECT_TRUE((basis.nMax - expected_nMax).is_zero());
}

// Test pour n_zMax
TEST_F(BasisTest, TestNZMax) {
    arma::imat expected_n_zMax = {
        {18, 15, 13, 10, 7, 5, 2}, 
        {16, 14, 11,  9, 6, 3, 1}, 
        {15, 13, 10,  7, 5, 2, 0}, 
        {14, 11,  9,  6, 3, 1, 0}, 
        {13, 10,  7,  5, 2, 0, 0}, 
        {11,  9,  6,  3, 1, 0, 0}, 
        {10,  7,  5,  2, 0, 0, 0}, 
        { 9,  6,  3,  1, 0, 0, 0}, 
        { 7,  5,  2,  0, 0, 0, 0}, 
        { 6,  3,  1,  0, 0, 0, 0}, 
        { 5,  2,  0,  0, 0, 0, 0}, 
        { 3,  1,  0,  0, 0, 0, 0}, 
        { 2,  0,  0,  0, 0, 0, 0}, 
        { 1,  0,  0,  0, 0, 0, 0}
    };
    EXPECT_TRUE((basis.n_zMax - expected_n_zMax).is_zero());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
