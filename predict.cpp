#include "predict.hpp"

predict::predict(std::ifstream &train_results) : _train_results(train_results) {}

predict::~predict() {}

bool predict::parsing()
{
	if (!_train_results.is_open())
		return true;
	// std::getline(_train_results)
	return true;
}

unsigned int predict::estimated_price(unsigned int kilometrage)
{
	std::cout << "prix estimé: " << kilometrage << std::endl;
	return kilometrage;
}

int main(int argc, char **argv)
{
	if (argc != 2)
		return (std::cout << "Usage: ./predict <fichier_valeurs_theta0_theta1.txt>" << std::endl, 1);
	std::ifstream train_results(argv[1]);
	predict P(train_results);
	// if (parsing(train_results))
	// 	estimated_price(100);
}