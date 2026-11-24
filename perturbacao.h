#pragma once

void shift(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t);

void opt(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t);

void randomShiftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t);

void perturbacao(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int k, int n);
