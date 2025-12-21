//
// Created by isidore on 10/12/2025.
//

#include "../include/imgProc.h"

#include <map>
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

}
