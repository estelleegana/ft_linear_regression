#pragma once 

#include <iostream>
#include <cstring>
#include <fstream>
#include <vector>
#include <sstream>
#include <cmath>
#include <iomanip>//setprecision

#define BOLD "\033[1m"
#define RESET "\033[0m"
#define GREEN "\033[32m"

class train
{
	private:
		std::ifstream &_data_file;
		int _iterations = 0;
		double _learningRate = 0;

		std::vector<std::pair<double,double>> _kilometrageprix;
		unsigned int _m = 0;
		double _km_moyenne = 0;
		double _km_ecarttype = 0;
		double _prix_moyenne = 0;
		double _prix_ecarttype = 0;
		
		double _theta1 = 0;
		double _theta0 = 0;
    
    public:
		train(std::ifstream &data, int iterations, double learningRate);
		~train();

        int parse();
        void training();
        double norme_km(int km);
		double norme_prix(int prix);
};