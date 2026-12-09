#pragma once 

#include <iostream>
#include <fstream>
#include <cmath>

#define BOLD "\033[1m"
#define RESET "\033[0m"
#define GREEN "\033[32m"

class train
{
	private:
		std::ifstream &_data;
		int _iterations = 0;
		double _learningRate = 0;

		unsigned int _m = 0;//total des données prix/kilometrage
		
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
};