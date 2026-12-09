#include "train.hpp"
// ========================= constr =========================
train::train(std::ifstream &data_file, int iterations, double coeff) : _data_file(data_file), _iterations(iterations), _learningrate(coeff) {}
train::~train() {}
// ========================= parsing =========================

int train::parse()
{
	if (!_data_file.is_open())
	{
		std::cerr << "impossible d'ouvrir le fichier" << std::endl;
		return 0;
	}
	std::string line;
	getline(_data_file, line);
	while (getline(_data_file, line))
	{
		// std::cout << line << std::endl;
		std::stringstream ss(line);
		std::string kilometrage, prix;

		if (getline(ss, kilometrage, ',') && getline(ss, prix))
			_kilometrageprix.push_back({std::stoi(kilometrage), std::stoi(prix)});
	}
	return 1;
}

// ========================= exec =========================
int train::kmnorme([[maybe_unused]] int km)
{
	int kmnormed;
	_m = _kilometrageprix.size();
	for (std::pair<int, int> &paire : _kilometrageprix)
		_moyenne_km += paire.first;
	_moyenne_km = _moyenne_km /_m;
	
	for (std::pair<int, int> &paire : _kilometrageprix)
		_ecarttype_km += std::pow((paire.first -_moyenne_km), 2);
	_ecarttype_km = _ecarttype_km / _m;
	_ecarttype_km = std::pow(_ecarttype_km, 0.5);

	kmnormed =(km - _moyenne_km) / _ecarttype_km;

	std::cout << "km norme " << kmnormed <<std::endl;
	return kmnormed;
}

double estimatedprice(unsigned int km)
{
	return (thetas[0] + thetas[1] * km);
}

void train::training()
{
	//depart de l'enonce
	double a = 0;
	double b = 0;

	int i = 0;
	while (i <= _iterations)
	{
		for (std::pair<int, int> &paire:_kilometrageprix)

		i++;
	}
}

int main(int argc, char **argv)
{
	if (argc < 4)
		std::cout << "Usage: ./train <data_file.csv> <iterations> <coeff>" << std::endl;
	std::ifstream data_file(argv[1]);

	train t(data_file, std::stoi(argv[2]), std::stod(argv[3]));
	if (t.parse())
		t.training();
}