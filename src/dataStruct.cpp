#include <vector>
#include <iostream>
#include <cmath>

#include "dataStruct.h"

double sigma(int delta, int simbol, std::vector<int>& d, std::vector<double>& t){
  if(d[simbol - 1] < 2){
    return 0;
  }

  double diff = delta - t[simbol - 1];
  return diff * diff;
}

std::vector<std::vector<double>> iniciarMatrizSigma(std::vector<int>& d, std::vector<double>& t, int n, int D){
  std::vector<std::vector<double>> matrizSigma(n, std::vector<double>(D+1, 0.0));

  for(int i = 0; i < n; i++){
    for(int j = 0; j <= D; j++){
      if(d[i] >= 2){
        double diff = j - t[i];
        matrizSigma[i][j] = diff*diff;
      }
    }
  }

  return matrizSigma;
}

void iniciarDados(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int n){
  int D = s->sequence.size();
  for(int h = 0; h < D; h++){
    int simbolo = s->sequence[h];
    int pEncotrado = 0;
    int lEncontrado = 0;
    for(int j = 1; j <= D; j++){
      int simboloP = s->sequence[(h + j) % D];
      int simboloL = s->sequence[((h - j) % D + D) % D];

      if(simboloP == simbolo && !pEncotrado){
        dataVec[h].gamaP = (h + j) % D;
        pEncotrado++;
      }
      if(simboloL == simbolo && !lEncontrado){
        dataVec[h].gamaL = ((h - j) % D + D) % D;
        lEncontrado++;
      }

      if(pEncotrado && lEncontrado) break;
    }
    if(dataVec[h].gamaP >= h){
      dataVec[h].delta = dataVec[h].gamaP - h;
    }else{
      dataVec[h].delta = dataVec[h].gamaP - h + D;
    }
  }
}


