#include <opencv2/imgproc.hpp>
#include <algorithm>
#include <sys/stat.h>
#include "../include/traitement_imagettes.h"
namespace traitement_imagettes
{
    cv::Mat traitement(cv::Mat& imagette)
    {
        Mat img_gray;
        cvtColor(imagette,img_gray ,COLOR_BGR2GRAY);

        Mat thresh;
        threshold(img_gray, thresh, 165, 255, THRESH_BINARY);
    }
}