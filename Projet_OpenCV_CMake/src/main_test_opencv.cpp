//////////////////////////////////////////////////////////////////////////
// Option Images
// Projet, s�ance 1
// th�me : premier pas en OpenCV
// contenu : charge, affiche, r�duction, calcul et affichage d'histogramme
// version : 17.1128
//////////////////////////////////////////////////////////////////////////


#include <iostream>
using namespace std;

#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
using namespace cv;

#include "histogram.hpp"
#include "imgProc.cpp"
using namespace imgProc;


int main (void) {

	Mat dst, cdst, cdstP;

	//charge et affiche l'image (� MODIFIER) :
	string imName = "../00001.png";
	Mat im = imread(imName);
	if(im.data == nullptr){
		cerr << "Image not found: "<< imName << endl;
		waitKey(0);
		//system("pause");
		exit(EXIT_FAILURE);
	}


	// Edge detection
	Canny(im, dst, 50, 150, 3);

	//Pour lisser car edge detection est un peu rude
	GaussianBlur(dst, dst, cv::Size(5, 5), 0);

	vector<Vec4i> linesP; // will hold the results of the detection
	HoughLinesP(dst, linesP, 1, CV_PI/180, 50, 50, 10 ); // runs the actual detection

	dst.copyTo(cdst);
	cvtColor(cdst, cdst, COLOR_GRAY2BGR);

	// Draw the lines
	for( size_t i = 0; i < linesP.size(); i++ )
	{
		Vec4i l = linesP[i];
		line( cdst, Point(l[0], l[1]), Point(l[2], l[3]), Scalar(0,0,255), 3, LINE_AA);
	}

	//imshow("image reduite", im );

	//imshow("Source", imgProc::reduction(dst,5));

	cdst = reduction(cdst,5);

	imshow("Detected Lines (in red) - Standard Hough Line Transform", cdst);

	//termine le programme lorsqu'une touche est frappee
	waitKey(0);
	//system("pause");
	return EXIT_SUCCESS;
}
