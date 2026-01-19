//
// Created by isidore on 11/12/2025.
//

#ifndef PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H
#define PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H

using namespace cv;
namespace recup_imagettes {

    void traitement(Mat& img);
    void effacer_cadre_rognage(Mat& crop,double ratio);
    void trier_imagettes(vector<CropImg>& crop_img_vector,double ratio);

};


#endif //PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H