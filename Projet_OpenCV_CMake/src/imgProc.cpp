//
// Created by isidore on 10/12/2025.
//

#include "../include/imgProc.h"

#include <opencv2/imgproc.hpp>

#include "../include/recup_imagettes.h"
using namespace recup_imagettes;

namespace imgProc {

    Mat reduction(Mat img,int red) {
        Size tailleReduite(img.cols/red, img.rows/red);
        Mat imreduite = Mat(tailleReduite,CV_8UC3); //cree une image � 3 canaux de profondeur 8 bits chacuns
        resize(img,imreduite,tailleReduite);
        return imreduite;
    }


    vector<Vec4i> lineDetectionHoughPLissed(Mat im,bool plot) {
        Mat dst, cdst;

        // Edge detection
        Canny(im, dst, 50, 150, 3);

        //Pour lisser car edge detection est un peu rude
        GaussianBlur(dst, dst, cv::Size(5, 5), 0);

        vector<Vec4i> linesP; // will hold the results of the detection
        HoughLinesP(dst, linesP, 1, CV_PI/180, 50, 50, 10 ); // runs the actual detection

        if (plot) {
            dst.copyTo(cdst);
            cvtColor(cdst, cdst, COLOR_GRAY2BGR);

            // Draw the lines
            for( size_t i = 0; i < linesP.size(); i++ )
            {
                Vec4i l = linesP[i];
                line( cdst, Point(l[0], l[1]), Point(l[2], l[3]), Scalar(0,0,255), 3, LINE_AA);
            }

            cdst = reduction(cdst,5);
            imshow("Detected Lines (in red)", cdst);
        }

        return linesP;
    }

    void extraire_imagettes(const Mat& img,const string& path) {
        //Extrait les imagettes en différentes images
        vector<CropImg> cropped;
        crop(img,cropped);

        //Efface tous les cadres
        for_each(cropped.begin(),cropped.end(),
            [](CropImg& crop_img) {
                effacer_cadre_rognage(crop_img.img);
            });

        //Tri les imagettes pour avoir leur position dans l'image (de haut en bas et de gauche à droite)
        trier_imagettes(cropped);

        //Sauvegarde les imagette dans un dossier
        for (int i=0;i<cropped.size();i++) {
            string new_path = path + "/imagette_" + to_string(i) + ".png";
            bool success = imwrite(new_path, cropped[i].img);
            if (!success) {
                std::cerr << "Erreur : Impossible d'écrire dans " << new_path << std::endl;
            }
        }
    }

    int scripteurFromBandeau(Mat bandeau)
    {
        //Je convertis l'image en noir et blanc puis applique un seuil pour une analyse plus simple
        Mat img_gray;
        cvtColor(bandeau,img_gray ,COLOR_BGR2GRAY);

        Mat thresh;
        threshold(img_gray, thresh, 130, 255, THRESH_BINARY);




        const int longueur = bandeau.size[0];
        const int largeur = bandeau.size[1];


        float taille_case = largeur/15.0;

        int numscripteur =0;

        for (int i = 0; i < 15; i++)
        {

            bool test = false;
            for (int j = -5; j < 6; j++) //Je teste les 10 pixels aux alentours, si l'un est blanc, alors c'est une case
            {
                Scalar intensity = thresh.at<uchar>(Point(floor(taille_case*i+taille_case/2+j), longueur/2));

                if (intensity[0]==255)
                {
                    test = true;
                }
            }
            if (test)
            {
                numscripteur+= pow(2.0,14-i);
            }
        }

        //Au cas où y'a besoin de renvoyer autre chose
        int scripteur = numscripteur%100;
        int numimage = numscripteur-scripteur*100;

        return numscripteur;


    }

    void recup_labels(Mat img) {
        static std::vector<Mat> labels;

        // Charger le template
        Mat templateImg = imread("../Pattern/eclair.png", cv::IMREAD_GRAYSCALE);
        if (templateImg.empty()) {
            std::cerr << "Erreur : impossible de lire le template" << std::endl;
            exit(-1);
        }

        cvtColor(img, img, cv::COLOR_BGR2GRAY);

        // Dimensions du template
        int w = templateImg.cols;
        int h = templateImg.rows;

        // Matrice résultat pour le matchTemplate
        Mat result;
        matchTemplate(img, templateImg, result, cv::TM_CCOEFF_NORMED);

        // Trouver toutes les positions dépassant le seuil
        for (int y = 0; y < result.rows; y++) {
            for (int x = 0; x < result.cols; x++) {
                if (result.at<float>(y, x) >= 0.6) {
                    //squares.push_back(Vec4i(x, y, x+w, y+h));
                    rectangle(
                    img,
                Point(x, y),
                Point(x + w, y + h),
                Scalar(0, 0, 255),
            2);
                }

            }
        }

        //imshow("res", reduction(result,4));
        imshow("test", reduction(img,4));

    }



}
