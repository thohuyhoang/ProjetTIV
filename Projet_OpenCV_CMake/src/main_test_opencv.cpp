#include <iostream>
#include <regex>

#include "traitement_imagettes.h"


using namespace std;
using std::regex;

#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
using namespace cv;

#include "imgProc.cpp"
using namespace imgProc;
#include "recup_imagettes.cpp"
using namespace recup_imagettes;

#include <filesystem>
#include <fstream>

#include "traitement_imagettes.h"
using namespace traitement_imagettes;
namespace fs = std::filesystem;

int extraction(const string& dossierentree, const string& dossier_sortie){
	std::vector<std::string> scan;
		for (const auto& entry : fs::directory_iterator(dossierentree)) {
		if (entry.is_regular_file()) {
			scan.push_back(entry.path().filename().string());
		}
	}

	cv::Mat im; //Image actuelle
	vector<Point> position_des_croix; //Position des croix de l'image actuelle


	vector<int> scripteurListe; // Liste de tous les scripteurs

	double ancien_ratio = 0;
	int i=0;

	for (const auto& entry : scan)
	{

		cout << i << " / " << scan.size() << "( " << entry << " )" << endl;
		i++;
		// Charger l'image couleur
		cv::Mat img_rgb = cv::imread(dossierentree + "/" + entry);
		if (img_rgb.empty()) {
			std::cerr << "Erreur : impossible de lire l'image" << std::endl;
			return -1;
		}

		double ratio = check_resolution(img_rgb,ancien_ratio);
		ancien_ratio = ratio;


		// cout << entry << endl;
		double angleDeg = calculate_image_angle(img_rgb, position_des_croix);
		//l'angle d'une scan non penché c'est 35.2°
		im=rotate_image(dossierentree + "/" + entry,angleDeg-35.2);
		//imshow("image",im);
		//cv::imwrite("../../baseTest_rotated/rotated_"+entry, im);

		//cout << ratio << endl;

		vector<Vec4i> imagettes_coords;
		vector<Mat> imagettes;
		try {

			cv::Mat bandeau = im(cv::Rect((position_des_croix[0].x-700*ratio), (position_des_croix[0].y+160*ratio), 820*ratio, 80*ratio));

			int scripteur = scripteurFromBandeau(bandeau,ratio);
			scripteurListe.push_back(scripteur);

			extraire_imagettes(im,dossier_sortie + "/"  + entry,imagettes_coords,position_des_croix,imagettes,ratio);


			//Trouve les picto
			vector<string> picto = recup_labels(im,imagettes_coords,ratio,false);

			//Trouve les tailles
			vector<string> tailles = recup_labels(im,imagettes_coords,ratio,true);

			for (int i = 0; i < 35; i++)
			{
				int ligne = i/5;
				int colonne = i%5;
				string new_path = dossier_sortie  + "/" + picto[ligne] + "_" + to_string(scripteur/100) + "_" +
					to_string(scripteur%100) + "_" + to_string(ligne) + "_" + to_string(colonne);
				ofstream myfile;
				myfile.open(new_path + ".txt");
				myfile << "Projet TIV, Yannick Ancel, Arthur Coquet, Isidore Gomendy, Tho Huy Hoang, Marie Revol" << endl;
				myfile << "label " << picto[ligne] << endl;
				myfile << "form " << scripteur << endl;
				myfile << "scripter " << scripteur/100 << endl;
				myfile << "page " << scripteur%100 << endl;
				myfile << "row " << ligne << endl;
				myfile << "column  " << colonne << endl;
				if (tailles[ligne] !="R")
				{
					// cout << "size " << tailles[ligne] << endl;
					myfile << "size " << tailles[ligne]<< endl;
				}
				myfile.close();
				bool success = imwrite(new_path + ".png", imagettes[i]);
				if (!success) {
					std::cerr << "Erreur : Impossible d'écrire dans " << new_path << std::endl;
				}

			}
		}
		catch (const invalid_argument& e) {
			// Code that executes when an exception of type
			// networkIOException is thrown in the try block
			// ...
			// Log error message in the exception object
			cv::Mat img_rgb = cv::imread(dossierentree + "/" + entry);
			if (img_rgb.empty()) {
				std::cerr << "Erreur : impossible de lire l'image" << std::endl;
			}

			imwrite("../src/imagesrates/" + entry, img_rgb);
			cout<<"Erreur de traitement sur l'image" << e.what() << endl;
			//cerr << e.what();
		}
	}
	return EXIT_SUCCESS;
}

void creationfichierfeatures(const string& chemin)
{
	ofstream myfile;
	myfile.open(chemin);

	// --- AJOUTEZ VOS FEATURES ICI --- //
	myfile << "@RELATION FEATURES" << endl;

	myfile << "@ATTRIBUTE largeurhauteur NUMERIC" << endl;

	//Noms des attributs qui sont pas dans le zonning
	for (const string& name : feature_names) {
		myfile << name << endl;
	}

	//Noms des attributs qui font du zoning
	std::regex pattern("@ATTRIBUTE ");
	for (int i=0;i<zones[0]*zones[1];i++) {
		for (const string& name : feature_names_for_zoning) {
			string new_name = std::regex_replace(name,pattern,"@ATTRIBUTE " + to_string(i));
			myfile << new_name << endl;
		}
	}

	myfile << "@ATTRIBUTE class {attention,bombe,bonhomme,bonhomme-couche,cascade,eclair,F,feu,interdit,mort,P,vague,voiture,croix-picto}" << endl;

	myfile << endl;
	myfile << "@DATA" << endl;
	myfile.close();
}
void normalisationfeatures(const string& entree,const string& sortie) {
	ifstream myfile;
	myfile.open(entree);

	ofstream norm;
	norm.open(sortie,ios::app);



	string line;
	bool donnees = false;
	bool firsttime = true;
	vector<double> mins;
	vector<double> maxs;
	vector<vector<double>> features;
	vector<string> labels;
	while (getline (myfile, line)) {
		// Output the text from the file

		//donnees devient vrai dès qu'on a passé la ligne @DATA
		if (donnees == true)
		{


			stringstream ss(line);
			string feat;
			char del = ',';

			//Initialisation des mins et maxs
			if (firsttime){
				vector<double> data;
				while (getline(ss, feat, del))
				{
					try
					{
						double val = stod(feat);

						mins.push_back(val);

						maxs.push_back(val);
						data.push_back(val);
					}
					catch (const std::invalid_argument&)
					{
						labels.push_back(feat);
						//cout << "Argument is invalid\n";
					}


				}
				features.push_back(data);
				firsttime=false;
			}
			else
			{
				int compteur =0;
				vector<double> data;
				while (getline(ss, feat, del))
				{
					try {
					double val = stod(feat);
					if (val < mins[compteur])
					{
						mins[compteur] = val;
					}
					else if (val > maxs[compteur])
					{
						maxs[compteur] = val;
					}
					data.push_back(val);

					compteur++;
					}
					catch (const std::invalid_argument&)
					{
						labels.push_back(feat);
					}
				}
				features.push_back(data);

			}


		}
		if (line == "@DATA")
		{
			donnees = true;
		}

	}
	std::regex pattern2("-?nan");
	for (int i =0; i<features.size();i++)
	{
		vector<double> feature = features[i];
		string ligne;
		for (int i = 0; i < feature.size(); i++)
		{
			if (isnan(feature[i])) {
				ligne += "?,";
			}

			else {
				ligne += to_string((feature[i]-mins[i])/(maxs[i]-mins[i])) + "," ;
			}
		}
		ligne += labels[i];

		string new_ligne = std::regex_replace(ligne,pattern2,"?");

		norm << new_ligne << endl;

	}

	myfile.close();
	norm.close();
}
	int main (int argc, char* argv[]) {



		// lire des noms des fichiers
		// if (argc < 2) {
		// 	throw std::runtime_error("Not enough arguments. First should be the input directory and the second the output one.");
		// }

		// std::string dossierentree = argv[1];
		// std::string dossier_sortie = argv[2];

		// std::string dossierentree = "../../../sub_base/test";
		// std::string dossier_sortie = "../../../sub_base/test_processed";
		//
		// int i=0;
		// for (const auto& entry : fs::directory_iterator(dossierentree)) {
		// 	if (entry.is_directory()) {
		// 		cout << "Scripter " << i << endl;
		// 		i++;
		// 		cout << dossier_sortie + "/" + entry.path().filename().string() << endl;
		// 		extraction(entry.path(),dossier_sortie + "/" + entry.path().filename().string());
		// 	}
		// }



		string fichierfeatures = "../features.arff";
		creationfichierfeatures(fichierfeatures);
		string featuresn = "../featuresnormalized.arff";
		creationfichierfeatures(featuresn);

		//Attention, doit contenir des dossiers correspondants aux scripters
		string dossier_imagettes = "../../../sub_base/data_processed";

		std::vector<std::string> scan;
		for (const auto& entry : fs::directory_iterator(dossier_imagettes)) {
			if (entry.is_directory()) {
				for (const auto& file : fs::directory_iterator(entry)) {
					if (file.is_regular_file()) {
						scan.push_back(entry.path().filename().string() + "/" + file.path().filename().string());
					}
				}
			}
		}

		for (const auto& entry : scan)
		{
			cout << entry << endl;
			// Charger l'image couleur
			cv::Mat imagette = cv::imread(dossier_imagettes + '/' + entry);

			if (imagette.empty()) {
				std::cerr << "Erreur : impossible de lire l'image" << std::endl;
				return -1;
			}

			try {
				traitement(imagette,fichierfeatures,entry.substr(entry.find_last_of("/") + 1));
			}catch(std::invalid_argument e){
				std::cout << "Error: " << e.what()  << std::endl;
			}catch (cv::Exception e) {
				std::cout << "Error: " << e.what() << std::endl;
			}
		}

		normalisationfeatures(fichierfeatures, featuresn);


		/* Pour traiter juste une imagette
		cv::Mat imagette = cv::imread("../src/testfeatures/" + entry);
		traitement(imagette,fichierfeatures);
		*/




		return EXIT_SUCCESS;
	}
