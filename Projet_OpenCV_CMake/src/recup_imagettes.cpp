//
// Created by isidore on 11/12/2025.
//

#include "recup_imagettes.h"

#include <iostream>
#include <map>
#include <vector>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/core/mat.hpp>

#include "imgProc.h"

using namespace cv;
using namespace std;
using namespace imgProc;

namespace recup_imagettes {

    void crop(Mat im, vector<Mat>& img_cropped,vector<Vec4i> coords) {
        double THRESHOLD_DETECTION = 0.6; //Seuil de detection pour le matchTemplate
        int EPS_NETTOYAGE = 50; //Seuil a partir duquel on enleve les rectangles (detections des cases) en doubles

        // Convertir en niveau de gris
        Mat img_gray;
        cvtColor(im, img_gray, cv::COLOR_BGR2GRAY);

        //TODO: verifier que le template est bien droit

        // Charger le template
        Mat templateImg = imread("../template_box.png", cv::IMREAD_GRAYSCALE);
        if (templateImg.empty()) {
            std::cerr << "Erreur : impossible de lire le template" << std::endl;
            exit(-1);
        }

        // Dimensions du template
        int w = templateImg.cols;
        int h = templateImg.rows;

        // Matrice résultat pour le matchTemplate
        Mat result;
        matchTemplate(img_gray, templateImg, result, cv::TM_CCOEFF_NORMED);

        vector<Vec4i> squares;

        // Trouver toutes les positions dépassant le seuil
        for (int y = 0; y < result.rows; y++) {
            for (int x = 0; x < result.cols; x++) {
                if (result.at<float>(y, x) >= THRESHOLD_DETECTION) {
                    squares.push_back(Vec4i(x, y, x+w, y+h));
                }
            }
        }

        vector<Vec4i> squaresNettoye;

        //Nettoyer TODO: prendre la moyenne (ou médiane) de ceux qui se ressemblent plutot que le premier
        for (Vec4i sq : squares) {
            bool add = true;
            for (Vec4i sq2 : squaresNettoye) {
                if ( sqrt(pow(sq[0] - sq2[0],2) + pow(sq[1] - sq2[1],2)) <= EPS_NETTOYAGE) {
                    add = false;
                    break;
                }
            }
            if (add) {
                squaresNettoye.push_back(sq);
            }
        }

        //Crop les images suivant les rectangles detectes
        for (Vec4i sq : squaresNettoye) {
            Rect roi(sq[0], sq[1], abs(sq[2]-sq[0]),abs(sq[3]-sq[1]) );
            Mat imCropped = im(roi);

            img_cropped.push_back(im(roi));
            coords.push_back(sq);
        }

        std::cout << squares.size()<< " detectés, " << squaresNettoye.size() << " après nettoyage" << std::endl;
    }

    void effacer_cadre_morphpo(Mat& crop) {
        int KERNEL_SIZE = 200;
        int KERNEL_NETTOYAGE_SIZE = 2;


        cvtColor(crop,crop,cv::COLOR_BGR2GRAY);

        cv::threshold(crop, crop, 200,255,THRESH_BINARY);

        Mat elementGarderVertical = getStructuringElement(
            MORPH_RECT,
            Size(1,
                 KERNEL_SIZE),
            Point(-1,
                  -1));

        Mat elementGarderHorizontal = getStructuringElement(
        MORPH_RECT,
        Size(KERNEL_SIZE,
             1),
        Point(-1,
              -1));

        Mat lignesVerticales;
        morphologyEx(crop, lignesVerticales,
                     MORPH_CLOSE, elementGarderVertical,
                     Point(-1, -1), 1);

        Mat lignesHorizontales;
        morphologyEx(crop, lignesHorizontales,
                     MORPH_CLOSE, elementGarderHorizontal,
                     Point(-1, -1), 1);

        //Enlever le cadre
        //TODO: voir si il n'y a pas plus efficasse, sans inverser a chaque fois
        crop =(lignesHorizontales-crop);
        cv::threshold(crop, crop, 150,255,THRESH_BINARY_INV);
        crop =(lignesVerticales-crop);
        cv::threshold(crop, crop, 150,255,THRESH_BINARY_INV);


        //Ouverture et fermeture pour avoir une image plus propre
        Mat elementNettoyage = getStructuringElement(
        MORPH_CROSS,
        Size(KERNEL_NETTOYAGE_SIZE,
             KERNEL_NETTOYAGE_SIZE),
        Point(-1,
              -1));

        morphologyEx(crop, crop,
                     MORPH_CLOSE, elementNettoyage,
                     Point(-1, -1), 1);

        morphologyEx(crop, crop,
                 MORPH_OPEN, elementNettoyage,
                 Point(-1, -1), 1);

    }



}
