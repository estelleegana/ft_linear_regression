#pragma once 

#include <iostream>
<<<<<<< HEAD
#include <cstring>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
=======
#include <fstream>
>>>>>>> descente-gradient
#include <cmath>

#define BOLD "\033[1m"
#define RESET "\033[0m"
#define GREEN "\033[32m"

class train
{
<<<<<<< HEAD
	private:
		std::ifstream &_data_file;
		int _iterations = 0;
		double _learningrate = 0;

		std::vector<std::pair<int,int>> _kilometrageprix;
		unsigned int _m = 0;
		double _moyenne_km = 0;
		double _ecarttype_km = 0;
		
		double thetas[2];
    
    public:
        train(std::ifstream &data_file, int iterations, double coeff);
        ~train();

        int parse();
        void training();
        int kmnorme(int km);
        double estimatedprice(unsigned int km);
=======
		int _ecarttypekm;
		double _km_moyenne = 0.0;
		unsigned int _totalkm = 0;

		std::vector<std::pair<int,int>> _kilometrageprix;//stockage des donnees
		double _theta0 = 0;
		double _theta1 = 0;

	public:
		train(std::ifstream &data, int iterations, double learningRate);
		~train();

	bool parse();//

	double norme_km(int km);
	double norme_prix(int prix);
	void training();
>>>>>>> descente-gradient
};