#include <vector>

#include "dataStruct.h"

void shiftOneUPdate(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int i, bool left = false){

  int D = dataVec.size();

  if(left){
    i = ((i - 1) % D + D) % D;
  }


  int j = (i + 1) % D;
  int dist_j_aux = dataVec[j].delta;

  if(d[s->sequence[i] - 1] >= 2){
    int simbolI = s->sequence[i];
    int simbolJ = s->sequence[j];

    int simbolI_prev = s->sequence[dataVec[i].gamaL];
    int simbolJ_prev = s->sequence[dataVec[j].gamaL];


    s->cost += sigma(dataVec[i].delta - 1, simbolI, d, t) + sigma(dataVec[dataVec[i].gamaL].delta + 1, simbolI_prev, d, t) - 
      sigma(dataVec[i].delta, simbolI, d, t) - sigma(dataVec[dataVec[i].gamaL].delta, simbolI_prev, d, t);

    dataVec[dataVec[i].gamaL].gamaP = j;
    dataVec[dataVec[i].gamaP].gamaL = j;

    dataVec[dataVec[i].gamaL].delta++;
    dataVec[j].delta--;
  }else{
    dataVec[j].delta = D;
  }

  if(d[s->sequence[j] - 1] >= 2){
    int simbolI = s->sequence[i];
    int simbolJ = s->sequence[j];

    int simbolI_prev = s->sequence[dataVec[i].gamaL];
    int simbolJ_prev = s->sequence[dataVec[j].gamaL];


    s->cost += sigma(dataVec[j].delta - 1, simbolJ, d, t) + sigma(dataVec[dataVec[j].gamaL].delta + 1, simbolJ_prev, d, t) - 
      sigma(dataVec[j].delta, simbolJ, d, t) - sigma(dataVec[dataVec[j].gamaL].delta, simbolJ_prev, d, t);

    dataVec[dataVec[j].gamaL].gamaP = i;
    dataVec[dataVec[j].gamaP].gamaL = i;

    dataVec[dataVec[j].gamaL].delta--;
    dataVec[i].delta = dist_j_aux + 1;
  }else{
    dataVec[i].delta = D;
  }
  std::swap(s->sequence[i], s->sequence[j]);
  std::swap(dataVec[i].gamaP, dataVec[j].gamaP);
  std::swap(dataVec[i].gamaL, dataVec[j].gamaL);
}

double deltaShitftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t, int h, bool left=false){
  
  int D = dataVec.size();

  if(left){
    h = ((h - 1) % D + D) % D;
  }

  DataSt el_i = dataVec[h];
  int simbolI = s->sequence[h];

  DataSt el_j = dataVec[(h + 1) % D];
  int simbolJ = s->sequence[(h + 1) % D];

  DataSt i_prev = dataVec[el_i.gamaL];
  int simbolI_prev = s->sequence[el_i.gamaL];

  DataSt j_prev = dataVec[el_j.gamaL];
  int simbolJ_prev = s->sequence[el_j.gamaL];

  double delta =
    - sigma(el_i.delta, simbolI, d, t) - sigma(el_j.delta, simbolJ, d, t) - sigma(i_prev.delta, simbolI_prev, d, t) - sigma(j_prev.delta, simbolJ_prev, d, t) +
    sigma(el_i.delta - 1, simbolI, d, t) + sigma(el_j.delta + 1, simbolJ, d, t) + sigma(i_prev.delta + 1, simbolI_prev, d, t) + sigma(j_prev.delta - 1, simbolJ_prev, d, t);

  return delta;
}

bool firstImprovementShiftOne(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t){
  int D = dataVec.size();
  for(int h = 0; h < D; h++){

    double delta = deltaShitftOne(s, dataVec, d, t, h);

    if(delta < 0){
      shiftOneUPdate(s, dataVec, d, t, h);
      s->cost += delta; 
      return true;
    }
  }
  return false;
}

bool firstImprovementShiftPairLeft(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t){
  int D = dataVec.size();
  for(int h = 0; h < D; h++){
    double delta_i = deltaShitftOne(s, dataVec, d, t, h, true);
    double delta_iP = deltaShitftOne(s, dataVec, d, t, dataVec[h].gamaP, true);

    double delta = delta_i + delta_iP;

    if(delta < 0){
      shiftOneUPdate(s, dataVec, d, t, h);
      shiftOneUPdate(s, dataVec, d, t, dataVec[h].gamaP);
      s->cost += delta;
      return true;
    }
  }
  return false;
}


bool firstImprovementShiftPairRight(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t){
  int D = dataVec.size();
  for(int h = 0; h < D; h++){
    double delta_i = deltaShitftOne(s, dataVec, d, t, h);
    double delta_iP = deltaShitftOne(s, dataVec, d, t, dataVec[h].gamaP);

    double delta = delta_i + delta_iP;

    if(delta < 0){
      shiftOneUPdate(s, dataVec, d, t, h, true);
      shiftOneUPdate(s, dataVec, d, t, dataVec[h].gamaP, true);
      s->cost += delta;
      return true;
    }
  }
  return false;
}

void vnd(Solution* s, std::vector<DataSt>& dataVec, std::vector<int>& d, std::vector<double>& t){
  int k = 1;
  while(k < 4){
    bool improved;
    switch (k) {
      case 1:
        improved = firstImprovementShiftOne(s, dataVec, d, t);
        break;
      case 2:
        improved = firstImprovementShiftPairLeft(s, dataVec, d, t);
        break;
      case 3:
        improved = firstImprovementShiftPairRight(s, dataVec, d, t);
    }
   if(improved){
     k = 1;
   }else{
     k++;
   }
  }
}
