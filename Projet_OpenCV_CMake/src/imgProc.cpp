//
// Created by isidore on 10/12/2025.
//

#include "imgProc.h"

#include <opencv2/imgproc.hpp>

namespace imgProc {
    Mat reduction(Mat img,int red) {
        Size tailleReduite(img.cols/red, img.rows/red);
        Mat imreduite = Mat(tailleReduite,CV_8UC3); //cree une image � 3 canaux de profondeur 8 bits chacuns
        resize(img,imreduite,tailleReduite);
        return imreduite;
    }

}


