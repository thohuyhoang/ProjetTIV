//////////////////////////////////////////////////////////////////////////
// Option Images
// Projet, s�ance 1
// th�me : premier pas en OpenCV
// contenu : charge, affiche, r�duction, calcul et affichage d'histogramme
// version : 17.1128
//////////////////////////////////////////////////////////////////////////


#include <iostream>

#include "histogram.hpp"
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
	string imName = "../00001.png";
	Mat im = imread(imName);
	if(im.data == nullptr){
		cerr << "Image not found: "<< imName << endl;
		waitKey(0);
		//system("pause");
		exit(EXIT_FAILURE);
	}

	vector<Mat> cropped;
	vector<Vec4i> coords;
	crop(im,cropped,coords);

	Mat crop = cropped[0];
	imshow("test", reduction(crop, 1));

	effacer_cadre_morphpo(crop);
	imshow("test1", reduction(crop, 1));


	// computeHistogram("eded",img_cropped[0]);

	//termine le programme lorsqu'une touche est frappee
	waitKey(0);
	//system("pause");
	return EXIT_SUCCESS;
}
