#include "train.hpp"
// <<<<<<< HEAD
// ========================= CONSTRUCTEURS DESTRUCTEURS =========================
train::train(std::ifstream &data, int iterations, double learningRate) : _data_file(data), _iterations(iterations), _learningRate(learningRate) {}
train::~train() {}


// ========================= PARSING =========================
int train::parse()
{
	// std::cout << BOLD << "================ training parsing ================" << RESET << std::endl;
	// parser le fichier
	std::string line;
	getline(_data_file, line);
	while (getline(_data_file, line))
	{
		std::stringstream ss(line);
		std::string kilometrage, prix;

		if (getline(ss, kilometrage, ',') && getline(ss, prix))
			_kilometrageprix.push_back({std::stoi(kilometrage), std::stoi(prix)});
	}

	//calculer les utils des kms
	_m = _kilometrageprix.size();
	for (std::pair<int, int> &paire : _kilometrageprix)
		_km_moyenne += paire.first;
	_km_moyenne = _km_moyenne /_m;
	
	for (std::pair<int, int> &paire : _kilometrageprix)
		_km_ecarttype += std::pow((paire.first -_km_moyenne), 2);
	_km_ecarttype = _km_ecarttype / _m;
	_km_ecarttype = std::pow(_km_ecarttype, 0.5);

	//calculer les utils des prix
	for (std::pair<int, int> &paire : _kilometrageprix)
		_prix_moyenne += paire.second;
	_prix_moyenne = _prix_moyenne /_m;
	
	for (std::pair<int, int> &paire : _kilometrageprix)
	_prix_ecarttype += std::pow((paire.second -_prix_moyenne), 2);
	_prix_ecarttype = _prix_ecarttype / _m;
	_prix_ecarttype = std::pow(_prix_ecarttype, 0.5);

	// std::cout << "km : m, et = " << _km_moyenne << " et " << _km_ecarttype << std::endl;
	// std::cout << "prix : m, et = " << _prix_moyenne << " et " << _prix_ecarttype << std::endl;
	return 1;
}

// ========================= EXEC =========================
double train::norme_km(int km)
{
	double kmN;
	kmN = (km - _km_moyenne) / _km_ecarttype;
	return kmN;
}

double train::norme_prix(int prix)
{
	double prixN;
	prixN = (prix - _prix_moyenne) / _prix_ecarttype;
	return prixN;
}


void train::training()
{
	// std::cout << BOLD << "================ training exec ================" << RESET << std::endl;

	double tmpt1 = 0;
	double tmpt0 = 0;
	double grad_t1 = 0;
	double grad_t0 = 0;
	double delta = 0;
	double estimatedprice = 0;
	// double totaldelta = 0;

	for (int i = 0; i < _iterations; i++)
	{
		grad_t1 = 0;
		grad_t0 = 0;
		for (std::pair<int, int> &paire : _kilometrageprix)
		{
			//prediction
			estimatedprice = tmpt1 * norme_km(paire.first) + tmpt0;
			//erreur
			delta = estimatedprice - norme_prix(paire.second);
			// totaldelta = totaldelta + delta;
			// std::cout << "prix estimé : " << estimatedprice << ", erreur : " << delta << std::endl;
			//contribution aux gradients
			//calcul des gradients (position par rapport au reel, b indique si la courbe est trop basse ou pas, a la pente)
			grad_t1 += (delta * norme_km(paire.first)) / _m;
			grad_t0 += delta / _m;
			
		}
		//actualisation (theta_new = theta_ancien - lR * grad)
		tmpt0 -= _learningRate * grad_t0;
		tmpt1 -= _learningRate * grad_t1;
	}

	//denormalisation
	_theta1 = tmpt1 * _prix_ecarttype / _km_ecarttype;
	_theta0 = _prix_moyenne + (_prix_ecarttype * tmpt0) - (_theta1 * _km_moyenne);

	std::ofstream thetas("thetas.csv");
	if (!thetas.is_open())
		std::cerr << "Error: can't create output file\n";
	thetas << "theta1,theta0\n";
	thetas << std::fixed << std::setprecision(2) << _theta1 << "," << _theta0;
}

int main(int argc, char **argv)
{
	if (argc != 4)
		return (std::cout << "Usage: ./train <donnees.csv> <nombre d'iterations> <learning rate>" << std::endl, 1);
	
	try
	{
		std::ifstream data(argv[1]);
		if (!data.is_open())
			throw std::invalid_argument("");
		int it = std::stoi(argv[2]);
		double lR = std::stod(argv[3]);
		train T(data, it, lR);
		if (T.parse())
			T.training();
	}
	catch (const std::out_of_range &e)
	{
		std::cerr << "arg hors limites" << e.what() << std::endl;
	}
	catch (const std::invalid_argument &e)
	{
		std::cerr << "invalid arg" << e.what() << std::endl;
	}
}