#include <iostream>
#include <cmath>
#include <chrono>

#include "Data.h"
#include "construcao.h"
#include "dataStruct.h"
#include "perturbacao.h"
#include "localSearch.h"

void vns(Solution* s, int maxIterVns, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int n, int D, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  Solution best = *s;
  std::vector<DataSt> bestDv = dataVec;

  int iterVns = 1;

  while(iterVns <= maxIterVns){

    int k = 1;
    Solution current = best;
    dataVec = bestDv;

    while(k <= 3){

      perturbacao(&current, dataVec, d, t, k, n, gen, matrizSigma);
      vnd(&current, dataVec, d, t, gen, matrizSigma);
      if(current.cost < best.cost - 1e-9){
        best = current;
        bestDv = dataVec;
        k = 1;
        iterVns = 1;
      }else{
        k++;
      }
    }
    iterVns++;
  }
  *s = best;
}

Solution* msVns(int maxIter, int maxIterVns, int time_limit, std::vector<int>& d, std::vector<double>& t, int n, int D, std::mt19937& gen){
  Solution* bestS = new Solution();
  bestS->cost = INFINITY;

  std::chrono::steady_clock::time_point tempo_limite_fim = std::chrono::steady_clock::now() + std::chrono::seconds(time_limit);
  std::vector<std::vector<double>> matrizSigma = iniciarMatrizSigma(d, t, n, D);


  int iter = 1;
  while(iter < maxIter && std::chrono::steady_clock::now() < tempo_limite_fim){
    Solution* bestOfIter = lotteryScheduling(D, d, gen);
    
    std::vector<DataSt> dataVec(D);
    iniciarDados(bestOfIter, dataVec, d, t, n);

    initialCost(bestOfIter, dataVec, t, d, n, matrizSigma);
    vns(bestOfIter, maxIterVns, dataVec, d, t, n, D, gen, matrizSigma);
    if(bestOfIter->cost < bestS->cost){
      delete bestS;
      bestS = bestOfIter;
    }else{
      delete bestOfIter;
    }
    iter++;
  }
  return bestS;
}

// 113.98, valor a bater em cat4/dat-0616.txt

int main(int argc, char* argv[]){
  
  std::random_device rd;
  std::mt19937 gen(rd());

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
 
  // int maxIterVns = 2;
  // int maxIter = 2;
  int maxIterVns = 3 * D;
  int maxIter = 50 * n;
  int tempo = 10;
  

  Solution* s = msVns(maxIter, maxIterVns, tempo, d, t, n, D, gen);

  std::cout << "Custo: " << s->cost << std::endl;
  delete s;

  return 0;
}
