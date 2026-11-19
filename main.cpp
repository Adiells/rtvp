#include <iostream>
#include <cmath>

#include "Data.h"
#include "construcao.h"
#include "dataStruct.h"
#include "perturbacao.h"
#include "localSearch.h"

void vns(Solution* s, int maxIterVns, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int n, int D){
  Solution* best = s;
  int iterVns = 1;
  while(iterVns <= maxIterVns){
    Solution* current = best;
    int k = 1;
    while(k <= 1){
      vnd(s, dataVec, d, t);
      k++;
    }
    iterVns++;
  }
}

Solution* msVns(int maxIter, int maxIterVns, int time_limit, std::vector<int>& d, std::vector<double>& t, int n, int D){
  Solution* bestS = new Solution();
  bestS->cost = INFINITY;

  int iter = 1;
  while(iter < maxIter){
    Solution* bestOfIter = lotteryScheduling(D, d);
    
    std::vector<DataSt> dataVec(D);
    iniciarDados(bestOfIter, dataVec, d, t, n);

    initialCost(bestOfIter, dataVec, t, d, n);
    vns(bestOfIter, maxIterVns, dataVec, d, t, n, D);
    if(bestOfIter->cost < bestS->cost){
      bestS = bestOfIter;
    }
    iter++;
  }
  return bestS;
}


int main(int argc, char* argv[]){
  std::string filepath;
  if(argc < 2) return 0;
  else{
    filepath = argv[argc - 1];
  }
  Data data(filepath);

  int D = data.getD();
  int n = data.getSize();
  
  std::vector<int> d = data.getDi();
  std::vector<double> t = data.getTi();

  std::cout << "d[0] = " << d[0] << std::endl;

  Solution* s = msVns(2, 2, 0, d, t, n, D);

  std::cout << "Custo: " << s->cost << std::endl;

  return 0;
}
