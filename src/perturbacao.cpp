#include <vector>
#include <random>
#include <iostream>

#include "dataStruct.h"
#include "perturbacao.h"
#include "localSearch.h"

void shift(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  
  std::uniform_int_distribution<int> distrib(1, s->sequence.size());

  int i = distrib(gen);
  int j = distrib(gen);

  int restricao = 0;

  if(j > i) restricao = j - i;
  else restricao = i - j;


  for(int h = 0; h < restricao; h++){
    if(j > 0){
      shiftOneUPdate(s, dataVec, d, t, (i + h) % s->sequence.size(), matrizSigma);
    }else{
      shiftOneUPdate(s, dataVec, d, t, ((i - h) % s->sequence.size() + s->sequence.size()) % s->sequence.size(), matrizSigma, true);
    }
  }
}

void opt(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  if(s->sequence.size() < 5) return; 

  int tamanhoMax = 15;
  if(s->sequence.size() < 15) tamanhoMax = s->sequence.size();

  std::uniform_int_distribution<int> distrib(5, tamanhoMax);

  int a = distrib(gen);

  std::uniform_int_distribution<int> distribb(0, (int)s->sequence.size());

  int k = distribb(gen);

  for(int i = 0; i < a; i++){
    for(int j = 0; j < a - i; j++){
      int indice_p = (j + k) % s->sequence.size();
      shiftOneUPdate(s, dataVec, d, t, indice_p, matrizSigma);
    }
  }

}

void randomShiftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  if(s->sequence.size() < 11) return;

  int tamanhoMax = 25;
  if(s->sequence.size() < 25) tamanhoMax = s->sequence.size();

  std::uniform_int_distribution<int> distrib(11, tamanhoMax);

  int a = distrib(gen);

  std::uniform_int_distribution<int> distribb(0, (int)s->sequence.size());

  int k = distrib(gen);

  std::uniform_int_distribution<int> distribInterval(k, k + a - 1);


  for(int i = 0; i < a; i++){
    int j = distribInterval(gen) % s->sequence.size();
    shiftOneUPdate(s, dataVec, d, t, j, matrizSigma);
  }
}


void perturbacao(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int k, int n, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  switch (k) {
    case 1:
      shift(s, dataVec, d, t, gen, matrizSigma);
      break;
    case 2:
      opt(s, dataVec, d, t, gen, matrizSigma);
      break;
    case 3:
      randomShiftOne(s, dataVec, d, t, gen, matrizSigma);
      break;
  }
  return;
}
