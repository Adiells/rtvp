#pragma once

#include <vector>
#include <random>

#include "dataStruct.h"

void initialCost(Solution* s, std::vector<DataSt>& dataVec, std::vector<double>& t, std::vector<int>& d, int n, std::vector<std::vector<double>>& matrizSigma);

Solution* lotteryScheduling(int D, std::vector<int> d, std::mt19937& gen);
