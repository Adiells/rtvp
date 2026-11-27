#pragma once

struct DataSt {
  int h;
  int gamaP;
  int gamaL;
  int delta;
};

struct Solution{
  std::vector<int> sequence;
  double cost;
};

double sigma(int delta, int simbol, std::vector<int>& d, std::vector<double>& t);

std::vector<std::vector<double>> iniciarMatrizSigma(std::vector<int>& d, std::vector<double>& t, int n, int D);

void iniciarDados(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int n);

void removerElemento(std::vector<DataSt>& dataVec, std::vector<double>& t, Solution* s, int n, int k);
