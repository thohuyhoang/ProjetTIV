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


        cout << "taille = " << floor(taille_case) << endl;
        cout << "largeur = " << largeur << endl;
        //Scalar intensity = im.at<uchar>(Point(0, 0));
        imshow("Opened", thresh);

        waitKey(0);
        destroyAllWindows();

        int numscripteur =0;

        for (int i = 0; i < 15; i++)
        {

            bool test = false;
            cout << "i =" << i <<endl;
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
        return numscripteur;


    }



}




