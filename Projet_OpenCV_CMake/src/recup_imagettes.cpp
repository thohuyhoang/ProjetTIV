//
// Created by isidore on 11/12/2025.
//

#include "../include/recup_imagettes.h"

#include <iostream>
#include <numeric>
#include <vector>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/core/mat.hpp>

#include "../include/imgProc.h"

using namespace cv;
using namespace std;
using namespace imgProc;

#define Y_REF 3508 ;

namespace recup_imagettes {

    void crop(Mat im, vector<CropImg>& cropImgs,const std::vector<cv::Point>& position_des_croix,bool test=false) {
        double THRESHOLD_DETECTION = 0.6; //Seuil de detection pour le matchTemplate

        int y_ref = Y_REF;
        int y_image = im.rows;
        //int EPS_NETTOYAGE = (100/y_ref)*y_image; //Seuil a partir duquel on enleve les rectangles (detections des cases) en doubles
        int EPS_NETTOYAGE = 100;

        // Convertir en niveau de gris
        Mat img_gray;
        cvtColor(im, img_gray, cv::COLOR_BGR2GRAY);

        // Charger le template
        Mat templateImg = imread("../template_box3.png", cv::IMREAD_GRAYSCALE);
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

        int y_min = min(position_des_croix[0].y,position_des_croix[1].y);
        int y_max = max(position_des_croix[0].y,position_des_croix[1].y);

        // Trouver toutes les positions dépassant le seuil
        for (int y = y_min; y < y_max; y++) {
            for (int x = 0; x < result.cols; x++) {
                if (result.at<float>(y, x) >= THRESHOLD_DETECTION) {
                    squares.push_back(Vec4i(x, y, x+w, y+h));
                    if (test){cv::rectangle(im,Point(x,y),Point(x+w,y+h),(255,0,0),5);}
                }
            }
        }

        if (test) {
            imshow("Crop Image",reduction(im,4));
            waitKey(0);
        }

        vector<vector<Vec4i>> squaresTemp;
        squaresTemp.resize(35);
        vector<Vec4i> squaresNettoye;

        //Classe les carrés trouvés par similitudes (haut gauche du carré à peu pres au même endroit)
        int current_label = 0;
        for (Vec4i sq : squares) {
            int add = 0;
            bool trouve = false;

            for (int i=0;i<squaresTemp.size();i++) {
                if (!trouve) {
                    for (Vec4i sq2 : squaresTemp[i]) {
                        if (sqrt(pow(sq[0] - sq2[0],2) + pow(sq[1] - sq2[1],2)) <= EPS_NETTOYAGE) {
                            add = i;
                            trouve = true;
                            break;
                        }
                    }
                }
            }
            if (!trouve) {
                add = current_label++;
            }

            //Tester qu'une classe en trop n'ait pas été détectée
            if (add > 34){throw invalid_argument("Trop d'imagettes detectées");}

            squaresTemp[add].push_back(sq);
        }

        for (int i=0;i<squaresTemp.size();i++) {
            if (squaresTemp[i].size() == 0) {
                throw invalid_argument("Pas assez d'imagettes detectées (" + to_string(i) + ")" );
            }
        }

        //Prend le carré médian pour essayer de ne pas prendre un carré mal pris
        for (vector<Vec4i> labels : squaresTemp) {
            std::sort(labels.begin(), labels.end(),
                [](Vec4i sq1, Vec4i sq2) {
                    return (pow(sq1[0],2) + pow(sq1[1],2)) < (pow(sq2[0],2) + pow(sq2[1],2));
                });

            squaresNettoye.push_back(labels[labels.size()/2]);
        }

        //Crop les images suivant les rectangles detectes
        for (Vec4i sq : squaresNettoye) {
            Rect roi(sq[0], sq[1], abs(sq[2]-sq[0]),abs(sq[3]-sq[1]) );
            Mat imCropped = im(roi);

            cropImgs.push_back(CropImg{im(roi),sq});
        }

        //std::cout << squares.size()<< " detectés, " << squaresNettoye.size() << " après nettoyage" << std::endl;
    }

    void effacer_cadre_rognage(Mat& crop,int y_image) {
        int y_ref = Y_REF;

        //int largeur_cadre = (5/y_ref)*y_image;
        int largeur_cadre = 5;
        Rect roi(largeur_cadre, largeur_cadre, crop.cols - largeur_cadre*2,crop.rows - largeur_cadre*2);
        crop = crop(roi);
    }

    void trier_imagettes(vector<CropImg>& crop_img_vector){
        int gamma = 20;

        std::sort(crop_img_vector.begin(), crop_img_vector.end(),
        [gamma](const CropImg& a,const CropImg& b) {
            int diffY = a.coord[1] - b.coord[1];
            if (std::abs(diffY) > gamma) {
                return a.coord[1] < b.coord[1];
            }
            return a.coord[0] < b.coord[0];
    });

    }

    void effacer_cadre_morphpo(Mat& crop) {
        int KERNEL_SIZE = 200;
        int KERNEL_NETTOYAGE_SIZE = 2;


        cvtColor(crop,crop,cv::COLOR_BGR2GRAY);

        threshold(crop, crop, 200,255,THRESH_BINARY);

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
