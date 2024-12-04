#include "density.hpp"
#include <chrono>
#include "basis.hpp"
#include <armadillo>
#include "json.hpp"
using json = nlohmann::json;

arma::mat calculate_density_naive(arma::mat rho, Basis basis, arma::vec rVals, arma::vec zVals)
{
    uint i = 0;
    arma::mat result = arma::zeros(rVals.n_rows, zVals.n_rows); // number of points on r- and z- axes
    auto start = std::chrono::high_resolution_clock::now();
    for (int m = 0; m < basis.mMax; m++)
    {
        for (int n = 0; n < basis.nMax(m); n++)
        {
            for (int n_z = 0; n_z < basis.n_zMax(m, n); n_z++)
            {
                uint j = 0;
                arma::mat funcA = basis.basisFunc(m, n, n_z, zVals, rVals);

                for (int mp = 0; mp < basis.mMax; mp++)
                {
                    for (int np = 0; np < basis.nMax(mp); np++)
                    {
                        for (int n_zp = 0; n_zp < basis.n_zMax(mp, np); n_zp++)
                        {
                            arma::mat funcB = basis.basisFunc(mp, np, n_zp, zVals, rVals);
                            result += funcA % funcB * rho(i, j);
                            j++; // mat += mat % mat * double
                        }
                    }
                }
                i++;
            }
        }
    }

    int temps = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start).count();
    std::cout << temps << " ms" << std::endl;
    return result;
}

void save_density(arma::mat result, arma::vec rVals, arma::vec zVals, std::string filename)
{
    json data;
    std::vector<std::vector<double>> resultVec;
    resultVec.reserve(result.n_rows);
    for (uint i = 0; i < result.n_rows; i++)
    {
        resultVec.push_back(arma::conv_to<std::vector<double>>::from(result.row(i)));
    }
    std::vector<double> rValsVec = arma::conv_to<std::vector<double>>::from(rVals);
    std::vector<double> zValsVec = arma::conv_to<std::vector<double>>::from(zVals);
    data["rVals"] = rValsVec;
    data["zVals"] = zValsVec;
    data["density"] = resultVec;

    std::ofstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file " + filename + " for writing.");
    }
    file << data.dump(4);
    file.close();
}

arma::cube calculate_density_naive(arma::mat rho, Basis basis, arma::vec xVals, arma::vec yVals, arma::vec zVals){
    arma::cube result = arma::zeros(xVals.n_rows, yVals.n_rows, zVals.n_rows);
    return result;

}
std::string cubeToDf3(const arma::cube &m) {
    std::stringstream ss(std::stringstream::out | std::stringstream::binary);
    int nx = m.n_rows;
    int ny = m.n_cols;
    int nz = m.n_slices;
    ss.put(nx >> 8);
    ss.put(nx & 0xff);
    ss.put(ny >> 8);
    ss.put(ny & 0xff);
    ss.put(nz >> 8);
    ss.put(nz & 0xff);
    double theMin = 0.0;
    double theMax = m.max();
    for (uint k = 0; k < m.n_slices; k++)
    {
        for (uint j = 0; j < m.n_cols; j++)
        {
            for (uint i = 0; i < m.n_rows; i++)
            {
                uint v = 255 * (fabs(m(i, j, k)) - theMin) / (theMax - theMin);
                ss.put(v);
            }
        }
    }
    return ss.str();
}
