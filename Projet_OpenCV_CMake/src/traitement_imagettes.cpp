//
// Created by ancel-yannick on 19/01/2026.
//

#include "../include/traitement_imagettes.h"

namespace traitement_imagettes
{
    void traitement(const Mat& imagette){
        Mat img_gray;
        cvtColor(imagette,img_gray ,COLOR_BGR2GRAY);

        Mat thresh;
        threshold(img_gray, thresh, 165, 255, THRESH_BINARY);

        imshow("thresh", thresh);
    }
}
