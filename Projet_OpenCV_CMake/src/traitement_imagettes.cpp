//
// Created by ancel-yannick on 19/01/2026.
//

#include "../include/traitement_imagettes.h"
#include <iostream>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace cv;
using namespace std;
namespace traitement_imagettes
{
    void traitement(const Mat& imagette){
        Mat img_gray;
        cvtColor(imagette,img_gray ,COLOR_BGR2GRAY);
        imshow("gray",img_gray);

        cv::Mat thresh;
        Mat thresh2;
        threshold(img_gray, thresh2, 0, 255, THRESH_BINARY+THRESH_OTSU);//SEUIL A REVOIR
        imshow("threshotsu", thresh2);
        adaptiveThreshold(img_gray,thresh,255,ADAPTIVE_THRESH_GAUSSIAN_C,THRESH_BINARY,11,2);
        imshow("thresh", thresh);

        pourcentage_noir(thresh);
        waitKey();
    }

    float pourcentage_noir(const Mat& imagette)
    {
        int t = countNonZero(imagette);
        int s = imagette.size().area();
        int nbpixelsnoir = s-t;
        float pourcent = (float)nbpixelsnoir/(float)s;
        cout <<  pourcent << endl;
        return pourcent;

    }
}
