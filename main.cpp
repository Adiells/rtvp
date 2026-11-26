#include <iostream>
#include <cmath>
#include <chrono>

#include "Data.h"
#include "construcao.h"
#include "dataStruct.h"
#include "perturbacao.h"
#include "localSearch.h"

void vns(Solution* s, int maxIterVns, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int n, int D, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  Solution* best = s;
  int iterVns = 1;
  while(iterVns <= maxIterVns){
    Solution* current = best;
    int k = 1;
    while(k <= 3){
      perturbacao(s, dataVec, d, t, k, n, gen, matrizSigma);
      vnd(s, dataVec, d, t, gen, matrizSigma);
      if(current->cost < best->cost){
        best = current;
        k = 1;
        iterVns = 1;
      }else{
        k++;
      }
    }
    iterVns++;
  }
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
      bestS = bestOfIter;
    }
    iter++;
  }
  return bestS;
}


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
 
  int maxIterVns = 3 * D;
  int maxIter = 50 * n;
  int tempo = 500;
  

  Solution* s = msVns(maxIter, maxIterVns, tempo, d, t, n, D, gen);

  std::cout << "Custo: " << s->cost << std::endl;

  return 0;
}
