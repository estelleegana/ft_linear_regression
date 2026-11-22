#pragma once 

#include <iostream>
#include <fstream>

#define BOLD "\033[1m"
#define RESET "\033[0m"
#define GREEN "\033[32m"

class predict
{
	private:
		unsigned int _thetas[2] = {0, 0};
		std::ifstream &_train_results;

	public:
		predict(std::ifstream &train_results);
		~predict();

		bool parsing();
		unsigned int estimated_price(unsigned int);
};