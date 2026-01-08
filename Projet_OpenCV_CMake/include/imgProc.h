#ifndef PROJET_OPENCV_CMAKE_UTILS_H
#define PROJET_OPENCV_CMAKE_UTILS_H
#include <iostream>
using namespace std;

#include "opencv2/highgui.hpp"
using namespace cv;
namespace imgProc {
    Mat reduction(Mat img,int red);
    vector<Vec4i> lineDetectionHoughPLissed(Mat img,bool plot);
    int scripteurFromBandeau(Mat bandeau);
    cv::Mat rotate_image(const string& lien_d_image,double angle_d_image);
    double distance2points(int x1, int y1, int x2, int y2);
    double calculate_image_angle(const string& lien_d_image);
    void extraire_imagettes(const Mat& img,const string& path,vector<Vec4i>& coords, const vector<cv::Point>& position_des_croix);
    vector<Point> trouver_positions_croix (const string& lien_d_image);
    double check_resolution(Mat img);
    void nettoyer(Mat& img);
}




#endif //PROJET_OPENCV_CMAKE_UTILS_H