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
}




#endif //PROJET_OPENCV_CMAKE_UTILS_H