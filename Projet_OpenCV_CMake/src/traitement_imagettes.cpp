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
        //imshow("gray",img_gray);

        cv::Mat thresh;
        //Mat thresh2;
        //threshold(img_gray, thresh2, 0, 255, THRESH_BINARY+THRESH_OTSU);//SEUIL A REVOIR
        //imshow("threshotsu", thresh2);
        adaptiveThreshold(img_gray,thresh,255,ADAPTIVE_THRESH_GAUSSIAN_C,THRESH_BINARY,11,2);
        imshow("thresh", thresh);

        pourcentage_noir(thresh);
        largeurhauteur(thresh);
        waitKey();
    }

    float pourcentage_noir(const Mat& imagette)
    {
        int t = countNonZero(imagette);
        int s = imagette.size().area();
        int nbpixelsnoir = s-t;
        float pourcent = (float)nbpixelsnoir/(float)s;

        return pourcent;

    }

    vector<int> largeurhauteur(const Mat& imagette)
    {
        int minl = imagette.size().width;
        int maxl = 0;

        int minh = imagette.size().height;
        int maxh = 0;
        cout << "hauteur largeur : " << minh << " "<< minl << endl;
        for (int y = 5; y < imagette.size().height-5; y++) //Crop nul à retirer (remettre les dix pixels)
        {


            for (int x = 5; x < imagette.size().width-5; x++) //Crop nul à retirer (remettre les dix pixels)

            {

                Scalar intensity = imagette.at<uchar>(Point(x, y));
                if (intensity[0]==0)
                {
                    if (x <minl) {minl=x;}
                    if (x >maxl) {maxl=x;}
                    if (y <minh) {minh=y;}
                    if (y >maxh) {maxh=y;}
                }

            }

        }

        vector<int> res;

        res.push_back(maxl-minl);
        res.push_back(maxh-minh);

        return res;

    }
}
