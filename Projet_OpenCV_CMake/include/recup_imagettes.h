//
// Created by isidore on 11/12/2025.
//

#ifndef PROJET_OPENCV_CMAKE_RECUP_IMAGETTES_H
#define PROJET_OPENCV_CMAKE_RECUP_IMAGETTES_H


namespace recup_imagettes {

    struct CropImg {
        Mat img;
        Vec4i coord;

        CropImg() = default;
        CropImg(Mat img, Vec4i coord) : img(img), coord(coord) {}
        ~CropImg() = default;

    };

    void crop(Mat im, vector<CropImg>& cropImgs,const std::vector<cv::Point>& position_des_croix,double ratio,bool test);
    void effacer_cadre_rognage(Mat& crop,double ratio);
    void trier_imagettes(vector<CropImg>& crop_img_vector,double ratio);
    void effacer_cadre_morphpo(Mat& crop);


};


#endif //PROJET_OPENCV_CMAKE_RECUP_IMAGETTES_H