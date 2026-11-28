#pragma once 
#include <vector>
#include <fstream>
#include <stdexcept>
#include <iostream>

class Data{
  private:
    std::string& filepath;
    int D, n;
    std::vector<int> d;
    std::vector<double> ideal_dist;

  public:
    Data(std::string& f) : filepath(f) {
      std::ifstream file(filepath);
      if(!file.is_open()){
        throw std::runtime_error("Erro ao abrir arquivo de instância: " + filepath);
      } 

      file >> D >> n;

      d.resize(n);
      ideal_dist.resize(n);
      int soma_demandas = 0;

      for(int i = 0; i < n; i++){
        file >> d[i];
        soma_demandas += d[i];
        ideal_dist[i] = (double)D / d[i];
      }

      if(soma_demandas != D){
        std::cerr << "Aviso: Soma das demandas (" << soma_demandas << ") difere de D (" << D << std::endl;
      }
    }

    int getD(){ return D; }
    int getSize(){ return n; }
    std::vector<int> getDi(){ return d; }
    std::vector<double> getTi(){ return ideal_dist; }
};
