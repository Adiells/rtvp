#pragma once

#include <random>

void shift(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma);

void opt(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma);

void randomShiftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma);

void perturbacao(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int k, int n, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma);
