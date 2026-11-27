#include <vector>
#include <random>
#include <algorithm>
#include <iostream>

#include "dataStruct.h"
#include "construcao.h"

void initialCost(Solution* s, std::vector<DataSt>& dataVec, std::vector<double>& t, std::vector<int>& d, int n, std::vector<std::vector<double>>& matrizSigma){
  for(int i = 0; i < dataVec.size(); i++){
    // s->cost += sigma(dataVec[i].delta, s->sequence[i], d, t);
    s->cost += matrizSigma[s->sequence[i] - 1][dataVec[i].delta];
  }
}

Solution* lotteryScheduling(int D, std::vector<int> d, std::mt19937& gen){
  Solution* s = new Solution();
  std::vector<double> p(d.size());

  for(int h = 1; h <= D; h++){
    for(int i = 1; i <= d.size(); i++){
      p[i - 1] = (double)d[i - 1]/(double)(D - h + 1);
    }
    std::discrete_distribution<int> dist(p.begin(), p.end());
    int chosen = dist(gen);
    s->sequence.push_back(chosen + 1);
    d[chosen] = d[chosen] - 1;
  }
  return s;
}


