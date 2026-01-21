//
// Created by ancel-yannick on 19/01/2026.
//

#ifndef PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H
#define PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H
#include <opencv2/core/mat.hpp>

using namespace std;
namespace traitement_imagettes
{
    void traitement(const cv::Mat& imagette, const string& sortie);
    float pourcentage_noir(const cv::Mat& imagette);
    string largeurhauteur(const cv::Mat& imagette);
    void perimetre_centre_masse(const cv::Mat& imagette);
}
#endif //PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H