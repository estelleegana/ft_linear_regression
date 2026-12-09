#pragma once 

#include <iostream>
#include <cstring>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <cmath>

#define BOLD "\033[1m"
#define RESET "\033[0m"
#define GREEN "\033[32m"

class train
{
    std::ifstream &_data_file;
    std::vector<std::pair<int,int>> _kilometrageprix;
    unsigned int _m = 0;
    double _moyenne_km = 0;
    double _ecarttype_km = 0;
    int _iterations;
    double _learningrate;
    double thetas[2];
    
    public:
        train(std::ifstream &data_file, int iterations, double coeff);
        ~train();

        int parse();
        void training();
        int kmnorme(int km);
        double estimatedprice(unsigned int km);
};