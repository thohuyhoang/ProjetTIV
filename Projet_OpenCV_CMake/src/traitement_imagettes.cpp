//
// Created by ancel-yannick on 19/01/2026.
//
#include <filesystem>
#include <fstream>
#include "../include/traitement_imagettes.h"
#include <iostream>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace cv;
using namespace std;
namespace traitement_imagettes
{
    void traitement(const Mat& imagette, const string& sortie){
        vector<string> features;
        Mat img_gray;
        cvtColor(imagette,img_gray ,COLOR_BGR2GRAY);
        //imshow("gray",img_gray);

        cv::Mat thresh;
        //Mat thresh2;
        //threshold(img_gray, thresh2, 0, 255, THRESH_BINARY+THRESH_OTSU);//SEUIL A REVOIR
        //imshow("threshotsu", thresh2);
        adaptiveThreshold(img_gray,thresh,255,ADAPTIVE_THRESH_GAUSSIAN_C,THRESH_BINARY,11,2);
        imshow("thresh", thresh);


        // --- AJOUTEZ LAPPEL DE VOS FEATURES ICI --- //

        features.push_back(std::to_string(pourcentage_noir(thresh)));

        features.push_back(largeurhauteur(thresh));
        features.push_back(perimetre_centre_masse(thresh));


        // --- AJOUTEZ LAPPEL DE VOS FEATURES ICI --- //

        string ligne = "";
        for (int i = 0; i < features.size()-1; i++)
        {
            ligne += features[i] + ",";
        }
        ligne += features[features.size()-1];

        ofstream myfile;
        myfile.open(sortie,ios::app);
        myfile << ligne << endl;
        myfile.close();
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

    string largeurhauteur(const Mat& imagette)
    {
        int minl = imagette.size().width;
        int maxl = 0;

        int minh = imagette.size().height;
        int maxh = 0;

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

        return std::to_string((maxl-minl)) + ',' + std::to_string(maxh-minh);

    }

    string perimetre_centre_masse(const Mat& imagette)
    {
        std::vector<std::vector<cv::Point>> contours;
        std::vector<cv::Vec4i> hierarchy;
        Mat inv;
        bitwise_not(imagette, inv);
        imshow("inv",inv);
        waitKey();
        cv::findContours(inv, contours, hierarchy,
                         cv::RETR_LIST, cv::CHAIN_APPROX_SIMPLE);

        // Premier contour
        std::vector<cv::Point> cnt = contours[0];

        // Moments
        cv::Moments M = cv::moments(cnt);

        // Affichage des moments
        std::cout << "m00: " << M.m00 << std::endl;
        std::cout << "m10: " << M.m10 << std::endl;
        std::cout << "m01: " << M.m01 << std::endl;
        std::cout << "mu20: " << M.mu20 << std::endl;
        std::cout << "mu02: " << M.mu02 << std::endl;
        std::cout << "mu11: " << M.mu11 << std::endl;
        double cx = (M.m10/M.m00 );
        double cy = (M.m01/ M.m00);
        double area = contourArea(cnt);
        std::cout<<"cx: "<<cx<<" cy:  "<<cy<<std::endl;
        std::cout<<"area: "<<area<<std::endl;
        double perimeter = arcLength(cnt,true);
        std::cout<<"perimeter: "<<perimeter<<std::endl;
        return to_string(cx) + "," + to_string(cy) + "," + to_string(area) + "," + to_string(perimeter);



    }
}
