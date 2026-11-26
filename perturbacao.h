#pragma once

#include <random>

void shift(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen);

void opt(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen);

void randomShiftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen);

void perturbacao(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int k, int n, std::mt19937& gen);
