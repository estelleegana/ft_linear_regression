#include "predict.hpp"

predict::predict(std::ifstream &train_results, unsigned int km) : _train_results(train_results), _km(km) {}

predict::~predict() {}

bool predict::parsing()
{
	if (_train_results.is_open()) {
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
	}
	return true;
}

void predict::estimated_price()
{
	_estimatedprice = _thetas[0] + (_thetas[1] * _km);
	if (_estimatedprice <= 0)
	{
		std::cout << "votre voiture ne vaut potentiellement quasiment plus rien" << std::endl;
		exit(1);
	}
	std::cout << "prix estimé: " << std::fixed << std::setprecision(2) << _estimatedprice << std::endl;
}


int main(int argc, char **argv)
{
	if (argc != 2)
		return (std::cout << "Usage: ./predict <fichier_valeurs_theta0_theta1.txt>" << std::endl, 1);
	try
	{
		std::ifstream train_results(argv[1]);
		if (!train_results.is_open())
			std::cout << "Impossible d'ouvrir le fichier, les theta seront mis a 0\n";
		std::cout << "Pour quel kilometrage souhaitez-vous estimer le prix de votre voiture? : ";
		std::string km_demande;
		std::getline(std::cin, km_demande);
		predict P(train_results, std::stoi(km_demande.c_str()));
		if (P.parsing())
			P.estimated_price();
	}
	catch (const std::invalid_argument &e)
	{
		std::string status = e.what();
		if (status == "stoi")
			status = "Mauvais kilometrage demande";
		std::cerr << "Invalid argument: " << status << std::endl;
	}
}