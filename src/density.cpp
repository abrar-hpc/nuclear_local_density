#include "density.hpp"
#include <chrono>
#include "basis.hpp"
#include <armadillo>
#include "json.hpp"
using json = nlohmann::json;

void Density::save_density(arma::mat result, arma::vec rVals, arma::vec zVals, std::string filename)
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

std::vector<std::vector<double>> Density::mat_to_nested_vector(const arma::mat &mat) const
{
    std::vector<std::vector<double>> result;
    result.reserve(mat.n_rows);

    for (size_t i = 0; i < mat.n_rows; ++i)
    {
        std::vector<double> row;
        row.reserve(mat.n_cols);
        for (size_t j = 0; j < mat.n_cols; ++j)
        {
            row.push_back(mat(i, j)); // Push each element
        }
        result.push_back(std::move(row)); // Move row to avoid copying
    }

    return result;
}

std::vector<std::vector<std::vector<double>>> Density::cube_to_nested_vector(const arma::cube &cube) const
{
    std::vector<std::vector<std::vector<double>>> result;
    result.reserve(cube.n_slices);

    for (size_t k = 0; k < cube.n_slices; ++k)
    {
        std::vector<std::vector<double>> slice;
        slice.reserve(cube.n_rows);

        for (size_t i = 0; i < cube.n_rows; ++i)
        {
            std::vector<double> row;
            row.reserve(cube.n_cols);
            for (size_t j = 0; j < cube.n_cols; ++j)
            {
                row.push_back(cube(i, j, k)); // Push each element
            }
            slice.push_back(std::move(row)); // Move row to avoid copying
        }
        result.push_back(std::move(slice)); // Move slice to avoid copying
    }

    return result;
}

void Density::save_to_json(const std::map<std::string, arma::vec> &vector_data,
                           const arma::cube &density,
                           const std::string &filename) const
{
    json j;

    for (const auto &pair : vector_data)
    {
        const std::string &name = pair.first;
        const arma::vec &vec = pair.second;

        j[name] = arma::conv_to<std::vector<double>>::from(vec);
    }
    j["density"] = cube_to_nested_vector(density);

    std::ofstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file for writing: " + filename);
    }
    file << j.dump(4);
    file.close();
}

void Density::save_to_json(const std::map<std::string, arma::vec> &vector_data,
                           const arma::mat &density,
                           const std::string &filename) const
{
    json j;

    for (const auto &pair : vector_data)
    {
        const std::string &name = pair.first;
        const arma::vec &vec = pair.second;

        j[name] = arma::conv_to<std::vector<double>>::from(vec);
    }

    j["density"] = mat_to_nested_vector(density);

    std::ofstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file for writing: " + filename);
    }
    file << j.dump(4);
    file.close();
}

arma::mat Density::calculate_density_naive(arma::mat rho, Basis basis, arma::vec rVals, arma::vec zVals)
{
    auto start = std::chrono::high_resolution_clock::now();
    uint i = 0;
    arma::mat result = arma::zeros(rVals.n_rows, zVals.n_rows); // number of points on r- and z- axes
    for (int m = 0; m < basis.mMax; m++)
    {
        for (int n = 0; n < basis.nMax(m); n++)
        {
            for (int n_z = 0; n_z < basis.n_zMax(m, n); n_z++)
            {
                uint j = 0;

                for (int mp = 0; mp < basis.mMax; mp++)
                {
                    for (int np = 0; np < basis.nMax(mp); np++)
                    {
                        for (int n_zp = 0; n_zp < basis.n_zMax(mp, np); n_zp++)
                        {
                            arma::mat funcA = basis.basisFunc(m, n, n_z, zVals, rVals);
                            arma::mat funcB = basis.basisFunc(mp, np, n_zp, zVals, rVals);

                            result += (funcA % funcB).t() * rho(i, j);
                            j++;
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

arma::mat Density::calculate_density_opt(arma::mat rho, Basis basis, arma::vec rVals, arma::vec zVals)
{
    auto start = std::chrono::high_resolution_clock::now();

    // First, count total states
    int totalStates = 0;
    for (int m = 0; m < basis.mMax; m++)
    {
        for (int n = 0; n < basis.nMax(m); n++)
        {
            for (int nz = 0; nz < basis.n_zMax(m, n); nz++)
            {
                totalStates++;
            }
        }
    }

    // Create a matrix to store all states (m, n, n_z)
    // Dimension: totalStates x 3
    arma::imat states_list(totalStates, 3, arma::fill::zeros);
    {
        int idx = 0;
        for (int m = 0; m < basis.mMax; m++)
        {
            for (int n = 0; n < basis.nMax(m); n++)
            {
                for (int nz = 0; nz < basis.n_zMax(m, n); nz++)
                {
                    states_list(idx, 0) = m;
                    states_list(idx, 1) = n;
                    states_list(idx, 2) = nz;
                    idx++;
                }
            }
        }
    }

    // Precompute all basis functions in a cube
    // funcs: (zVals.n_rows, rVals.n_rows, totalStates)
    arma::cube funcs(zVals.n_rows, rVals.n_rows, (arma::uword)totalStates, arma::fill::zeros);

    for (int i = 0; i < totalStates; i++)
    {
        int mm = states_list(i, 0);
        int nn = states_list(i, 1);
        int nzz = states_list(i, 2);
        funcs.slice((arma::uword)i) = basis.basisFunc(mm, nn, nzz, zVals, rVals);
    }

    // result = sum_{i,j} rho(i,j) * (func_i % func_j).t()
    arma::mat result = arma::zeros(rVals.n_rows, zVals.n_rows);

    // partialSumForI = sum_j [rho(i,j)*func_j]
    // Then result += (func_i % partialSumForI).t()
    for (int i = 0; i < totalStates; i++)
    {
        arma::mat partialSumForI = arma::zeros(zVals.n_rows, rVals.n_rows);
        for (int j = 0; j < totalStates; j++)
        {
            partialSumForI += rho(i, j) * funcs.slice((arma::uword)j);
        }
        result += (funcs.slice((arma::uword)i) % partialSumForI).t();
    }

    int temps = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::high_resolution_clock::now() - start)
                    .count();
    std::cout << temps << " ms" << std::endl;

    return result;
}

arma::cube Density::calculate_density_naive(arma::mat rho, Basis basis, arma::vec xVals, arma::vec yVals, arma::vec zVals)
{
    arma::cube result = arma::zeros(xVals.n_rows, yVals.n_rows, zVals.n_rows);
    arma::mat xSquared = arma::square(xVals) * arma::ones<arma::rowvec>(yVals.n_rows);
    arma::mat ySquared = arma::ones<arma::colvec>(xVals.n_rows) * arma::square(yVals).t();
    arma::mat rGrid = arma::sqrt(xSquared + ySquared);
    for (uint k = 0; k < rGrid.n_rows; k++)
    {
        arma::vec rVals = rGrid.row(k).t();
        arma::mat density = calculate_density_naive(rho, basis, rVals, zVals);
        result.row(k) = density;
    }
    return result;
}

arma::cube Density::calculate_density_opt(arma::mat rho, Basis basis, arma::vec xVals, arma::vec yVals, arma::vec zVals)
{
    arma::cube result = arma::zeros(xVals.n_rows, yVals.n_rows, zVals.n_rows);
    arma::mat xSquared = arma::square(xVals) * arma::ones<arma::rowvec>(yVals.n_rows);
    arma::mat ySquared = arma::ones<arma::colvec>(xVals.n_rows) * arma::square(yVals).t();
    arma::mat rGrid = arma::sqrt(xSquared + ySquared);
    for (uint k = 0; k < rGrid.n_rows; k++)
    {
        arma::vec rVals = rGrid.row(k).t();
        arma::mat density = calculate_density_opt(rho, basis, rVals, zVals);
        result.row(k) = density;
    }

    return result;
}
std::string Density::cubeToDf3(const arma::cube &m)
{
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

void Density::saveToDf3(const arma::cube &m, const std::string &filename)
{
    std::ofstream ofs(filename, std::ios::binary);
    if (!ofs)
    {
        throw std::runtime_error("Failed to open file for writing: " + filename);
    }
    std::string df3Data = Density::cubeToDf3(m);
    ofs.write(df3Data.c_str(), df3Data.size());
    ofs.close();
}