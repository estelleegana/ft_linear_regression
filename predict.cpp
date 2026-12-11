#include "predict.hpp"

predict::predict(std::ifstream &train_results, int km) : _train_results(train_results), _km(km) {}

predict::~predict() {}

bool predict::parsing()
{
	// std::cout << BOLD << "================ predict parsing ================" << RESET << std::endl;
	if (!_train_results.is_open())
		return false;
	std::string line;
	std::getline(_train_results, line);
	while (std::getline(_train_results, line))
	{
		std::stringstream ss(line);
		std::string theta1, theta0;
		if (std::getline(ss, theta1, ',') && std::getline(ss, theta0))
		{
			_thetas[0] = std::stod(theta0);
			_thetas[1] = std::stod(theta1);
		}
	}
	// std::cout << "thetas extraits: " << _thetas[0] << "," << _thetas[1] << std::endl;
	return true;
}

void predict::estimated_price(unsigned int kilometrage)
{
	// std::cout << BOLD << "================ predict exec ================" << RESET << std::endl;
	_km = kilometrage;
	_estimatedprice = _thetas[0] + (_thetas[1] * _km);
	std::cout << "prix estimé: " << std::fixed << std::setprecision(2) << _estimatedprice << std::endl;
}


int main(int argc, char **argv)
{
	if (argc != 3)
		return (std::cout << "Usage: ./predict <fichier_valeurs_theta0_theta1.txt> <kilometrage>" << std::endl, 1);
	std::ifstream train_results(argv[1]);
	predict P(train_results, std::stoi(argv[2]));
	if (P.parsing())
		P.estimated_price(std::stoi(argv[2]));
}