#include <iostream>
using namespace std;

#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
using namespace cv;

#include "imgProc.cpp"
using namespace imgProc;
#include "recup_imagettes.cpp"
using namespace recup_imagettes;


int main (void) {

	//charge et affiche l'image (� MODIFIER) :
	string imName = "../../baseTest/00903.png";


	std::vector<cv::Point> position_des_croix;
	//calculer l'angle du scan
	double angleDeg = calculate_image_angle(imName,position_des_croix);
	//l'angle d'une scan non penché c'est 35.2°
	cv::Mat im=rotate_image(imName,angleDeg-35.2);

	// Mat im = imread(imName);
	// if(im.data == nullptr){
	// 	cerr << "Image not found: "<< imName << endl;
	// 	waitKey(0);
	// 	//system("pause");
	// 	exit(EXIT_FAILURE);
	// }

	// string bandeauName = "../bordure3.png";
	// Mat bandeau = imread(bandeauName);
	// cout << "Numéro du bandeau fourni : " << scripteurFromBandeau(bandeau) << endl;

	vector<Vec4i> imagettes_coords;
	extraire_imagettes(im,"../src/test",imagettes_coords,position_des_croix);

	//Trouve les picto
	vector<string> picto = recup_labels(im,imagettes_coords,false);
	for (const string& label:picto) {
		cout << label << endl;
	}
	//Trouve les tailles
	vector<string> tailles = recup_labels(im,imagettes_coords,true);
	for (const string& label:tailles) {
		cout << label << endl;
	}

	double angleDeg1 = calculate_image_angle("/home/huyhoang/Documents/INSA/4A/S7/Traitement_image_video/projettiv/baseTest/00002.png");
	//l'angle d'une scan non penché c'est 35.2°
	cv::Mat rotatedImage=rotate_image("/home/huyhoang/Documents/INSA/4A/S7/Traitement_image_video/projettiv/baseTest/00002.png",angleDeg1-35.2);
	cv::imwrite("../test.png", rotatedImage);
	vector<Point> res = trouver_positions_croix("../test.png");

	for (const Point& p : res) {
	    std::cout << p << std::endl;
	}


	//termine le programme lorsqu'une touche est frappee
	//waitKey(0);
	//system("pause");
	return EXIT_SUCCESS;
}