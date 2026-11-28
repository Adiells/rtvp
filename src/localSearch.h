#pragma once

#include <random>

void shiftOneUPdate(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int i, std::vector<std::vector<double>>& matrizSigma, bool left = false);

double deltaShitftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int h, std::vector<std::vector<double>>& matrizSigma, bool left = false);

double deltaShiftPair(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int h, std::vector<std::vector<double>>& matrizSigma, bool left = false);

bool firstImprovementShiftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma);

bool firstImprovementShiftPairLeft(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma);

bool firstImprovementShiftPairRight(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma);

void vnd(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma);
