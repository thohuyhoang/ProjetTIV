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

	for (const string& label:recup_labels(im,imagettes_coords)) {
		cout << label << endl;
	}


	//termine le programme lorsqu'une touche est frappee
	//waitKey(0);
	//system("pause");
	return EXIT_SUCCESS;
}