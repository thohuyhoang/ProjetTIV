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
	string imName = "../../baseTest/00002.png";
	Mat im = imread(imName);
	if(im.data == nullptr){
		cerr << "Image not found: "<< imName << endl;
		waitKey(0);
		//system("pause");
		exit(EXIT_FAILURE);
	}

	//recup_labels(im);

	// string bandeauName = "../bordure3.png";
	// Mat bandeau = imread(bandeauName);
	// cout << "Numéro du bandeau fourni : " << scripteurFromBandeau(bandeau) << endl;




	//calculer l'angle du scan
	double angleDeg = calculate_image_angle(imName);
	//l'angle d'une scan non penché c'est 35.2°
	cv::Mat rotatedImage=rotate_image(imName,angleDeg-35.2);


	extraire_imagettes(rotatedImage,"../src/test");


	//termine le programme lorsqu'une touche est frappee
	waitKey(0);
	//system("pause");
	return EXIT_SUCCESS;
}