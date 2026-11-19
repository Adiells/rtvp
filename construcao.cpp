#include <vector>
#include <random>
#include <algorithm>
#include <iostream>

#include "dataStruct.h"
#include "construcao.h"

void initialCost(Solution* s, std::vector<DataSt>& dataVec, std::vector<double>& t, std::vector<int>& d, int n){
  for(int i = 0; i < n; i++){
    for(int k = 0; k < d[i]; k++){
      s->cost += (dataVec[i].delta - t[i]) * (dataVec[i].delta - t[i]);
    }
  }
}

Solution* lotteryScheduling(int D, std::vector<int>& d){
  Solution* s = new Solution();
  std::vector<double> p(d.size());
  
  std::random_device rd;
  std::mt19937 gen(rd());

  for(int h = 1; h <= D; h++){
    for(int i = 1; i <= d.size(); i++){
      p[i] = d[i]/(D - h + 1);
    }
    std::discrete_distribution<int> dist(p.begin(), p.end());
    int chosen = dist(gen);
    s->sequence.push_back(chosen);
    d[chosen] = d[chosen] - 1;
  }
  return s;
}


