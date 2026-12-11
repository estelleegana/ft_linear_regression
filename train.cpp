#include "train.hpp"

// ========================= CONSTRUCTEURS DESTRUCTEURS =========================
train::train(std::ifstream &data, int iterations, double learningRate) : _data_file(data), _iterations(iterations), _learningRate(learningRate) {}
train::~train() {}


// ========================= PARSING =========================
int train::parse()
{
	// parser le fichier
	std::string line;
	getline(_data_file, line);
	if (line.empty())
		return (std::cout << "Header csv manquant, entrainement impossible" << std::endl, 0);
		
	while (getline(_data_file, line))
	{
		std::stringstream ss(line);
		std::string kilometrage, prix;

		if (getline(ss, kilometrage, ',') && getline(ss, prix))
			_kilometrageprix.push_back({std::stoi(kilometrage), std::stoi(prix)});
	}

	//calculer les utils des kms
	_m = _kilometrageprix.size();
	if (_m <= 0)
		return (std::cout << "Entrainement impossible: Echantillon vide" << std::endl, 0);
	for (std::pair<double, double> &paire : _kilometrageprix)
		_km_moyenne += paire.first;
	_km_moyenne = _km_moyenne /_m;
	
	for (std::pair<double, double> &paire : _kilometrageprix)
		_km_ecarttype += std::pow((paire.first -_km_moyenne), 2);
	_km_ecarttype = _km_ecarttype / _m;
	_km_ecarttype = std::pow(_km_ecarttype, 0.5);
	if (_km_ecarttype <= 0)
		return (std::cout << "Entrainement impossible: km tous identiques" << std::endl, 0);

	//calculer les utils des prix
	for (std::pair<double, double> &paire : _kilometrageprix)
		_prix_moyenne += paire.second;
	_prix_moyenne = _prix_moyenne /_m;
	
	for (std::pair<double, double> &paire : _kilometrageprix)
	_prix_ecarttype += std::pow((paire.second -_prix_moyenne), 2);
	_prix_ecarttype = _prix_ecarttype / _m;
	_prix_ecarttype = std::pow(_prix_ecarttype, 0.5);
	if (_prix_ecarttype <= 0)
		return (std::cout << "Entrainement impossible: prix tous identiques" << std::endl, 0);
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
	double tmpt1 = 0.0;
	double tmpt0 = 0.0;
	double grad_t1 = 0.0;
	double grad_t0 = 0.0;
	double delta = 0.0;
	double mse = 0.0;
	double mse_prev = std::numeric_limits<double>::infinity();
	double estimatedprice = 0.0;
	double seuil = 1e-12;

	for (int i = 0; i < _iterations; i++)
	{
		grad_t1 = 0;
		grad_t0 = 0;
		mse = 0.0;
		for (std::pair<double, double> &paire : _kilometrageprix)
		{
			//prediction
			estimatedprice = tmpt1 * norme_km(paire.first) + tmpt0;
			//erreur
			delta = estimatedprice - norme_prix(paire.second);
			mse += delta * delta;
			//calcul des gradients (position par rapport au reel, b indique si la courbe est trop basse ou pas, a la pente)
			grad_t1 += (delta * norme_km(paire.first)) / _m;
			grad_t0 += delta / _m;
		}
		//erreur quadratique moyenne (convergence)
		mse /= _m;
		if (std::abs(mse - mse_prev) < seuil)
			break;
		//protection taux d'apprentissage
		if (mse_prev < mse)
		{
			std::cerr << "Divergence: learning rate trop eleve" << std::endl;
			exit(1);
		}
		//actualisation (theta_new = theta_ancien - lR * grad)
		tmpt0 -= _learningRate * grad_t0;
		tmpt1 -= _learningRate * grad_t1;
		mse_prev = mse;
	}
	//denormalisation
	_theta1 = tmpt1 * _prix_ecarttype / _km_ecarttype;
	_theta0 = _prix_moyenne + (_prix_ecarttype * tmpt0) - (_theta1 * _km_moyenne);

	std::ofstream thetas("thetas.csv");
	if (!thetas.is_open())
		std::cerr << "Error: can't create output file\n";
	thetas << "theta1,theta0\n";
	thetas << std::fixed << std::setprecision(18) << _theta1 << "," << _theta0;
}

int main(int argc, char **argv)
{
	if (argc != 4)
		return (std::cout << "Usage: ./train <donnees.csv> <nombre d'iterations> <learning rate>" << std::endl, 1);
	
	try
	{
		std::ifstream data(argv[1]);
		if (!data.is_open())
			throw std::invalid_argument("Impossible d'ouvrir le fichier");
		int it = std::stoi(argv[2]);
		if (it <= 0)
			throw std::invalid_argument("Le nombre d'iterations doit etre positif.");
		
		double lR = std::stod(argv[3]);
		if (!std::isfinite(lR) || lR <= 0.0)//eviter <0 et inf
			throw std::invalid_argument("learning rate doit etre positif");

		train T(data, it, lR);
		if (T.parse())
			T.training();
	}
	catch (const std::out_of_range &e)
	{
		std::cerr << "Argument hors limites" << std::endl;
	}
	catch (const std::invalid_argument &e)
	{
		std::string status = e.what();
		if (status == "stoi")
			status = "Mauvaise demande du nombre d'iterations";
		else if (status == "stod")
			status = "Mauvais demande du taux d'apprentissage";
			
		std::cerr << "Invalid argument: " << status << std::endl;
	}
}