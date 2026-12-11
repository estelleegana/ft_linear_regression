#pragma once 

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>//setprecision

#define BOLD "\033[1m"
#define RESET "\033[0m"
#define GREEN "\033[32m"

class predict
{
	private:
		double _thetas[2] = {0, 0};
		std::ifstream &_train_results;
		unsigned int _km = 0;
		double _estimatedprice = 0;

	public:
		predict(std::ifstream &train_results, unsigned int km);
		~predict();

		bool parsing();
		void estimated_price();
};

//descente de gradient :
//normer pour que l'ecart type se rapproche de 1
//