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

    Mat bandeauBoxes(Mat im, bool plot)
    {
        Mat img_gray;
        cvtColor(im,img_gray ,COLOR_BGR2GRAY);
        Mat thresh;
        threshold(img_gray, thresh, 150, 255, THRESH_BINARY);
        imshow("Binary image", thresh);

        waitKey(0);

        imwrite("image_thres1.jpg", thresh);

        Mat opened;

        //Ouverture pour virer les chiffres
        //On créé l'élement structurant (ici un carré de 5,5)
        Mat kernel = getStructuringElement(MORPH_RECT,Size(5,5),Point(-1,-1));
        morphologyEx(img_gray,opened,MORPH_OPEN,);
        destroyAllWindows();


        // detect the contours on the binary image using cv2.CHAIN_APPROX_NONE
        vector<vector<Point>> contours;
        vector<Vec4i> hierarchy;


        findContours(thresh, contours, hierarchy, RETR_TREE, CHAIN_APPROX_NONE);
        // draw contours on the original image
        Mat image_copy = im.clone();
        drawContours(image_copy, contours, -1, Scalar(0, 255, 0), 2);
        imshow("None approximation", image_copy);
        waitKey(0);
        imwrite("contours_none_image1.jpg", image_copy);
        destroyAllWindows();
        return image_copy;



    }



}




