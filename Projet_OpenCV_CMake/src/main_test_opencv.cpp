#include <iostream>
using namespace std;

#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
using namespace cv;

#include "imgProc.cpp"
using namespace imgProc;
#include "recup_imagettes.cpp"
using namespace recup_imagettes;
#include <iostream>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

int main (void) {


	std::vector<std::string> scan;
	// lire des noms des fichiers
	for (const auto& entry : fs::directory_iterator("../../baseTest")) {
		if (entry.is_regular_file()) {
			scan.push_back(entry.path().filename().string());
		}
	}

	cv::Mat im; //Image actuelle
	vector<Point> position_des_croix; //Position des croix de l'image actuelle


	vector<int> scripteurListe; // Liste de tous les scripteurs

	for (const auto& entry : scan)
	{

		double angleDeg = calculate_image_angle("../../baseTest/"+entry, position_des_croix);
		//l'angle d'une scan non penché c'est 35.2°
		im=rotate_image("../../baseTest/"+entry,angleDeg-35.2);
		//imshow("image",im);
		//waitKey(0);
		cv::imwrite("../../baseTest_rotated/rotated_"+entry, im);



		cv::Mat bandeau = im(cv::Rect(1410, 585, 860, 80));
		int scripteur = scripteurFromBandeau(bandeau);
		scripteurListe.push_back(scripteur);
		cout << "scripteur : " << scripteur << endl;
		cout << position_des_croix << endl;

		vector<Vec4i> imagettes_coords;

		try {

			extraire_imagettes(im,"../src/test",imagettes_coords,position_des_croix);
		}
		catch (const invalid_argument& e) {
			// Code that executes when an exception of type
			// networkIOException is thrown in the try block
			// ...
			// Log error message in the exception object
			cout<<"ça marche pas" << endl;
			//cerr << e.what();
		}

		/*
		//Trouve les picto
		vector<string> picto = recup_labels(im,imagettes_coords,false);
		for (const string& label:picto) {
			cout << label << endl;
		}
		//Trouve les tailles
		vector<string> tailles = recup_labels(im,imagettes_coords,true);
		for (const string& label:tailles) {
			cout << label << endl;
		}*/
	}


	//termine le programme lorsqu'une touche est frappee
	//waitKey(0);
	//system("pause");
	return EXIT_SUCCESS;
}