#include <vector>
#include <iostream> 
#include <random>

#include "dataStruct.h"

void shiftOneUPdate(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int i, std::vector<std::vector<double>>& matrizSigma, bool left = false){

  int D = dataVec.size();

  if(left){
    i = ((i - 1) % D + D) % D;
  }


  int j = (i + 1) % D;
  int dist_j_aux = dataVec[j].delta;


  if(d[s->sequence[i] - 1] >= 2){
    int simbolI = s->sequence[i] - 1;
    int simbolJ = s->sequence[j] - 1;

    if(simbolI == simbolJ) return;

    int simbolI_prev = s->sequence[dataVec[i].gamaL] - 1;
    int simbolJ_prev = s->sequence[dataVec[j].gamaL] - 1;


    // s->cost += sigma(dataVec[i].delta - 1, simbolI, d, t) + sigma(dataVec[dataVec[i].gamaL].delta + 1, simbolI_prev, d, t) - 
    //   sigma(dataVec[i].delta, simbolI, d, t) - sigma(dataVec[dataVec[i].gamaL].delta, simbolI_prev, d, t);

    s->cost += matrizSigma[simbolI][dataVec[i].delta - 1] + matrizSigma[simbolI_prev][dataVec[dataVec[i].gamaL].delta + 1] -
           matrizSigma[simbolI][dataVec[i].delta] - matrizSigma[simbolI_prev][dataVec[dataVec[i].gamaL].delta];

    dataVec[dataVec[i].gamaL].gamaP = j;
    dataVec[dataVec[i].gamaP].gamaL = j;

    dataVec[dataVec[i].gamaL].delta++;
    dataVec[j].delta = dataVec[i].delta - 1;
  }else{
    dataVec[j].delta = D;
    dataVec[i].gamaP = j;
    dataVec[i].gamaL = j;
  }

  if(d[s->sequence[j] - 1] >= 2){
    int simbolI = s->sequence[i] - 1;
    int simbolJ = s->sequence[j] - 1;

    int simbolI_prev = s->sequence[dataVec[i].gamaL] - 1;
    int simbolJ_prev = s->sequence[dataVec[j].gamaL] - 1;


    // s->cost += sigma(dist_j_aux + 1, simbolJ, d, t) + sigma(dataVec[dataVec[j].gamaL].delta - 1, simbolJ_prev, d, t) -
    //   sigma(dist_j_aux, simbolJ, d, t) - sigma(dataVec[dataVec[j].gamaL].delta, simbolJ_prev, d, t);
    
    s->cost += matrizSigma[simbolJ][dist_j_aux + 1] + matrizSigma[simbolJ_prev][dataVec[dataVec[j].gamaL].delta - 1] -
           matrizSigma[simbolJ][dist_j_aux] - matrizSigma[simbolJ_prev][dataVec[dataVec[j].gamaL].delta];

    dataVec[dataVec[j].gamaL].gamaP = i;
    dataVec[dataVec[j].gamaP].gamaL = i;

    dataVec[dataVec[j].gamaL].delta--;
    dataVec[i].delta = dist_j_aux + 1;
  }else{
    dataVec[i].delta = D;
    dataVec[j].gamaP = i;
    dataVec[j].gamaL = i;
  }
  std::swap(s->sequence[i], s->sequence[j]);
  std::swap(dataVec[i].gamaP, dataVec[j].gamaP);
  std::swap(dataVec[i].gamaL, dataVec[j].gamaL);
}

double deltaShitftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int h, std::vector<std::vector<double>>& matrizSigma, bool left = false){
  
  int D = dataVec.size();

  if(left){
    h = ((h - 1) % D + D) % D;
  }

  shiftOneUPdate(s, dataVec, d, t, h, matrizSigma);

  double newCost = s->cost;

  shiftOneUPdate(s, dataVec, d, t, h, matrizSigma);

  return newCost - s->cost;

  DataSt el_i = dataVec[h];
  int simbolI = s->sequence[h] - 1;

  DataSt el_j = dataVec[(h + 1) % D];
  int simbolJ = s->sequence[(h + 1) % D] - 1;

  if(simbolI == simbolJ) return 0;

  DataSt i_prev = dataVec[el_i.gamaL];
  int simbolI_prev = s->sequence[el_i.gamaL] - 1;

  DataSt j_prev = dataVec[el_j.gamaL];
  int simbolJ_prev = s->sequence[el_j.gamaL] - 1;

  // double delta =
  //   - sigma(el_i.delta, simbolI, d, t) - sigma(el_j.delta, simbolJ, d, t) - sigma(i_prev.delta, simbolI_prev, d, t) - sigma(j_prev.delta, simbolJ_prev, d, t) +
  //   sigma(el_i.delta - 1, simbolI, d, t) + sigma(el_j.delta + 1, simbolJ, d, t) + sigma(i_prev.delta + 1, simbolI_prev, d, t) + sigma(j_prev.delta - 1, simbolJ_prev, d, t);

  double delta =
    - matrizSigma[simbolI][el_i.delta] - matrizSigma[simbolJ][el_j.delta] - matrizSigma[simbolI_prev][i_prev.delta] - matrizSigma[simbolJ_prev][j_prev.delta] +
    matrizSigma[simbolI][el_i.delta - 1] + matrizSigma[simbolJ][el_j.delta + 1] + matrizSigma[simbolI_prev][i_prev.delta + 1] + matrizSigma[simbolJ_prev][j_prev.delta - 1];

  return delta;
}

bool firstImprovementShiftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  int D = dataVec.size();

  std::uniform_int_distribution<int> distrib(0, D - 1);

  int deslocamento = distrib(gen);

  for(int i = 0; i < D; i++){
    int h = (i + deslocamento) % D;

    double delta = deltaShitftOne(s, dataVec, d, t, h, matrizSigma);

    if(delta < -1e-9){
      shiftOneUPdate(s, dataVec, d, t, h, matrizSigma);
      return true;
    }
  }
  return false;
}

bool firstImprovementShiftPairLeft(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  int D = dataVec.size();

  std::uniform_int_distribution<int> distrib(0, D - 1);

  int deslocamento = distrib(gen);

  for(int i = 0; i < D; i++){
    int h = (i + deslocamento) % D;

    int gamaP = dataVec[h].gamaP;

    double custo_antigo = s->cost;

    shiftOneUPdate(s, dataVec, d, t, h, matrizSigma, true);
    shiftOneUPdate(s, dataVec, d, t, gamaP, matrizSigma, true);

    // double delta_i = deltaShitftOne(s, dataVec, d, t, h, matrizSigma, true);
    // double delta_iP = deltaShitftOne(s, dataVec, d, t, gamaP, matrizSigma, true);

    // double delta = delta_i + delta_iP;

    if(s->cost < custo_antigo - 1e-9){
      return true;
    }
    shiftOneUPdate(s, dataVec, d, t, gamaP, matrizSigma, true);
    shiftOneUPdate(s, dataVec, d, t, h, matrizSigma, true);
  }
  return false;
}


bool firstImprovementShiftPairRight(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  int D = dataVec.size();

  std::uniform_int_distribution<int> distrib(0, D - 1);

  int deslocamento = distrib(gen);

  for(int i = 0; i < D; i++){
    int h = (i + deslocamento) % D;

    int gamaP = dataVec[h].gamaP;

    double custo_antigo = s->cost;

    shiftOneUPdate(s, dataVec, d, t, h, matrizSigma);
    shiftOneUPdate(s, dataVec, d, t, gamaP, matrizSigma);

    // double delta_i = deltaShitftOne(s, dataVec, d, t, h, matrizSigma);
    // double delta_iP = deltaShitftOne(s, dataVec, d, t, gamaP, matrizSigma);

    // double delta = delta_i + delta_iP;

    if(s->cost < custo_antigo - 1e-9){
      return true;
    }
    shiftOneUPdate(s, dataVec, d, t, gamaP, matrizSigma);
    shiftOneUPdate(s, dataVec, d, t, h, matrizSigma);   
  }
  return false;
}

void vnd(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, std::mt19937& gen, std::vector<std::vector<double>>& matrizSigma){
  int k = 1;
  while(k < 4){
    bool improved;
    switch (k) {
      case 1:
        improved = firstImprovementShiftOne(s, dataVec, d, t, gen, matrizSigma);
        break;
      case 2:
        improved = firstImprovementShiftPairLeft(s, dataVec, d, t, gen, matrizSigma);
        break;
      case 3:
        improved = firstImprovementShiftPairRight(s, dataVec, d, t, gen, matrizSigma);
        break;
    }
   if(improved){
     k = 1;
   }else{
     k++;
   }
  }
}
