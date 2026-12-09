#include "train.hpp"
<<<<<<< HEAD
// ========================= constr =========================
train::train(std::ifstream &data, int iterations, double learningRate) : _data(data), _iterations(iterations), _learningRate(learningRate) {}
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
	_m = _kilometrageprix.size();
	for (std::pair<int, int> &paire : _kilometrageprix)
		_moyenne_km += paire.first;
	_moyenne_km = _moyenne_km /_m;
	
	for (std::pair<int, int> &paire : _kilometrageprix)
		_ecarttype_km += std::pow((paire.first -_moyenne_km), 2);
	_ecarttype_km = _ecarttype_km / _m;
	_ecarttype_km = std::pow(_ecarttype_km, 0.5);

	return 1;
}

// ========================= exec =========================
// int train::kmnorme([[maybe_unused]] int km)
// {
// 	int kmnormed;
// 	kmnormed =(km - _moyenne_km) / _ecarttype_km;
// 	std::cout << "km norme " << kmnormed <<std::endl;
// 	return kmnormed;
// }


// bool train::parse()
// {
// 	std::cout << BOLD << "================ training parsing ================" << RESET << std::endl;
// 	//gerer _data en exploitant data.csv
// 	(void)_data;
// 	_kilometrageprix = {
// 		{240000,3650},
// 		{139800,3800},
// 		{150500,4400},
// 		{185530,4450},
// 		{176000,5250},
// 		{114800,5350},
// 		{166800,5800},
// 		{89000,5990},
// 		{144500,5999},
// 		{84000,6200},
// 		{82029,6390},
// 		{63060,6390},
// 		{74000,6600},
// 		{97500,6800},
// 		{67000,6800},
// 		{76025,6900},
// 		{48235,6900},
// 		{93000,6990},
// 		{60949,7490},
// 		{65674,7555},
// 		{54000,7990},
// 		{68500,7990},
// 		{22899,7990},
// 		{61789,8290},
// 	};

// 	//on normalise pour réduire les écarts de km
// 	//km normalisés centrée réduite = (km - moyenne(km)) / ecarttypekm

// 	//nombre d'échantillons
// 	_m = _kilometrageprix.size();
// 	std::cout << "_m = " << _m <<std::endl;

// 	//totaux
// 	for (const std::pair<int,int> &paire : _kilometrageprix)
// 		_totalkm = _totalkm + paire.first;
// 	std::cout << "total km : " << _totalkm << std::endl;

// 	//moyenne km
// 	_km_moyenne = _totalkm / _m;
// 	std::cout << "moyenne km : " << _km_moyenne / _m << std::endl;
	
// 	//ecart type
// 	double sum = 0.0;
// 	for (const std::pair<int, int> &paire: _kilometrageprix)
// 		sum += std::pow((paire.first - _km_moyenne),2);
// 	_ecarttypekm = std::pow((sum/_m), 0.5);
// 	std::cout << "ecart type : " << _ecarttypekm << std::endl;
// 	return true;
// }

double train::norme_km(int km)
{
	double kmN;
	kmN = (km - _km_moyenne) / _ecarttypekm;
	return kmN;
>>>>>>> descente-gradient
}

void train::training()
{
// <<<<<<< HEAD
	// //depart de l'enonce
	// double a = 0;
	// double b = 0;

	// int i = 0;
	// while (i <= _iterations)
	// {
	// 	for (std::pair<int, int> &paire:_kilometrageprix)

	// 	i++;
	// }
// =======
	std::cout << BOLD << "================ training exec ================" << RESET << std::endl;

	double tmpt1 = 0;
	double tmpt0 = 0;
	double grad_t1 = 0;
	double grad_t0 = 0;
	// double con_t1 = 0;
	// double con_t0 = 0;
	double delta = 0;
	double estimatedprice = 0;
	double totaldelta = 0;

	for (int i = 0; i < _iterations; i++)
	{
		for (std::pair<int, int> &paire : _kilometrageprix)
		{
			//prediction
			estimatedprice = tmpt1 * norme_km(paire.first) + tmpt0;
			//erreur
			delta = estimatedprice - paire.second;
			totaldelta = totaldelta + delta;
			std::cout << "prix estimé : " << estimatedprice << ", delta ac prix réel : " << delta << std::endl;
			//contribution aux gradients
			//calcul des gradients
			grad_t1 = grad_t1 + ((delta * paire.first) / _m);
			grad_t0 = grad_t0 + (delta / _m);
		}
		//actualisation
		tmpt0 = tmpt0 - _learningRate * grad_t0;
		tmpt1 = tmpt1 - _learningRate * grad_t1;
		std::cout << "t1, t0 : " << tmpt1 << ", " << tmpt0 << std::endl;
	}
	(void)_learningRate;
	_theta0 = tmpt0;
	_theta1 = tmpt1;
	std::ofstream thetas("thetas.csv");
	if (!thetas.is_open())
		std::cerr << "Error: can't create output file\n";
	thetas << "theta1,theta0\n";
	thetas << _theta1 << "," << _theta0;
// >>>>>>> descente-gradient
}

int main(int argc, char **argv)
{
	if (argc != 4)
		return (std::cout << "Usage: ./train <donnees.csv> <nombre d'iterations> <learning rate>" << std::endl, 1);
	std::ifstream data(argv[1]);
	train T(data, std::stoi(argv[2]), std::stod(argv[3]));
	if (T.parse())
		T.training();
}