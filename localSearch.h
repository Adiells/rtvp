#pragma once

#include <random>

void shiftOneUPdate(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int i, bool left = false);

double deltaShitftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int h, bool left=false);

bool firstImprovementShiftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen);

bool firstImprovementShiftPairLeft(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen);

bool firstImprovementShiftPairRight(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen);

void vnd(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen);
