//
// Created by ancel-yannick on 19/01/2026.
//
#include <filesystem>
#include <fstream>
#include "../include/traitement_imagettes.h"
#include <iostream>
#include <map>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
using namespace cv;
using namespace std;
RNG rng(12345);
namespace traitement_imagettes
{

    Vec2i zones = Vec2i(4,4);

    //Les fonctions d'extractions de features doivent prendre en paramètre uniquement l'image et renvoyer un string
    vector<string> feature_names = {
        "@ATTRIBUTE pourcentage_noir_global NUMERIC",
        "@ATTRIBUTE centre_masse_x_global NUMERIC \n@ATTRIBUTE centre_masse_y_global NUMERIC \n@ATTRIBUTE aire_global NUMERIC\n@ATTRIBUTE perimetre_global NUMERIC\n@ATTRIBUTE avg_centroidal_radius_global NUMERIC"
    };
    vector<function<string(Mat&)>> features_functions = {
        pourcentage_noir,
        perimetre_centre_masse_avg_centroid
    };

    vector<string> feature_names_for_zoning = {
        "@ATTRIBUTE pourcentage_noir NUMERIC",
        "@ATTRIBUTE centre_masse_x_global NUMERIC \n@ATTRIBUTE centre_masse_y_global NUMERIC \n@ATTRIBUTE aire_global NUMERIC\n@ATTRIBUTE perimetre_global NUMERIC\n@ATTRIBUTE avg_centroidal_radius NUMERIC"
    };
    vector<function<string(const Mat&)>> features_functions_for_zoning = {
        pourcentage_noir,
        perimetre_centre_masse_avg_centroid
    };



    vector<string> mes_features_for_zoning(const Mat& normalized) {

        vector<string> features;

        for (const auto& fn : features_functions_for_zoning) {
            features.push_back(fn(normalized));
        }

        return features;
    }

    void traitement(const Mat& imagette, const string& sortie, const string& entry){

        vector<string> features;
        //Liste des features, au format string. Un élement du vecteur peut contenir plusieurs features
        // tant qu'elles sont séparées par des virgules, par exemple "7,5,6,2", "8" deux éléments du vecteur

        Mat img_gray;
        cvtColor(imagette,img_gray ,COLOR_BGR2GRAY);
        img_gray= img_gray(Rect(2,2,img_gray.size().width-4,img_gray.size().height-4));

        //GaussianBlur(img_gray,img_gray,Size(5,5),0);

        cv::Mat thresh;
        //Mat thresh2;
        threshold(img_gray, thresh, 220, 255, THRESH_BINARY);//SEUIL A REVOIR
        //imshow("threshotsu", thresh2);
        //adaptiveThreshold(img_gray,thresh,255,ADAPTIVE_THRESH_GAUSSIAN_C,THRESH_BINARY,11,2);

        Mat img_cropped;
        extraire_rect(thresh,img_cropped);


        //Option 1 : Déformer (nul)
        //resize(img_cropped,normalized, Size(), 250.0/(float)img_cropped.size().width, 250.0/(float)img_cropped.size().height, INTER_LINEAR);

        //Option 2 : Etirer selon la plus grande abscisse
        Mat agrandie;
        if (img_cropped.size().width > img_cropped.size().height)
        {
            resize(img_cropped,agrandie, Size(), 250.0/(float)img_cropped.size().width, 250.0/(float)img_cropped.size().width, INTER_LINEAR);
        }
        else
        {
            resize(img_cropped,agrandie, Size(), 250.0/(float)img_cropped.size().height, 250.0/(float)img_cropped.size().height, INTER_LINEAR);
        }



        //Toutes les images sont étirées au format 250,250

        Mat normalized(250, 250, IMREAD_GRAYSCALE, Scalar(255, 255, 255));

        int cw = agrandie.cols;
        int ch = agrandie.rows;
        if (cw< ch)
        {
            for (int ligne = 0;ligne<ch;ligne++)
            {
                for (int col = 0;col<cw;col++)
                {

                    uchar newcolor = agrandie.at<uchar>(Point(col,ligne ));
                    normalized.at<uchar>(Point(col+125-cw/2,ligne )) = newcolor;
                }
            }
        }
        else
        {
            for (int col = 0;col<cw;col++)
            {
                for (int ligne = 0;ligne<ch;ligne++)
                {

                    uchar newcolor = agrandie.at<uchar>(Point(col,ligne ));
                    normalized.at<uchar>(Point(col,125 +ligne - ch/2 )) = newcolor;
                }
            }
        }

        imshow("normalized", normalized);




        /* Pour afficher l'image
        Mat drawing = Mat::zeros( canny_output.size(), CV_8UC3 );

        for( size_t i = 0; i< contours.size(); i++ )
        {
            Scalar color = Scalar( rng.uniform(0, 256), rng.uniform(0,256), rng.uniform(0,256) );
            drawContours( drawing, contours_poly, (int)i, color );
            rectangle( drawing, boundRect[i].tl(), boundRect[i].br(), color, 2 );
            circle( drawing, centers[i], (int)radius[i], color, 2 );
        }

        imshow( "Contours", drawing );*/


        //Appel des fonctions d'extraction de features
        features.push_back(largeurhauteur(agrandie));

        for (const auto& fn : features_functions) {
            features.push_back(fn(normalized));
        }

        auto features_zoned = zoning(normalized,zones,mes_features_for_zoning);

        for (const auto& zone : features_zoned) {
            features.insert(features.end(),zone.begin(),zone.end());

        }


        std::string delimiter = "_";

        std::string label = entry.substr(0, entry.find(delimiter));

        if (label == "R") {
            throw std::invalid_argument("Label non conforme");
        }

        features.push_back(label);

        string ligne = "";
        for (int i = 0; i < features.size()-1; i++)
        {
            ligne += features[i] + ",";
        }
        ligne += features[features.size()-1];
        //cout << ligne << endl;

        ofstream myfile;
        myfile.open(sortie,ios::app);
        myfile << ligne << endl;
        myfile.close();

    }


    void extraire_rect(const Mat& src,Mat& dst)
    {
        Mat inv;
        bitwise_not( src, inv);

        vector<vector<Point> > contours;
        findContours( inv, contours, RETR_TREE, CHAIN_APPROX_SIMPLE );

        if (contours.empty())
        {
            cout << "IMAGE VIDE AUCUN CONTOUR DETECTE CAS NON GERE" << endl;
            throw std::invalid_argument("image vide");
        }
        vector<vector<Point> > contours_poly( contours.size() );
        vector<Rect> boundRect( contours.size() );
        vector<Point2f>centers( contours.size() );
        vector<float>radius( contours.size() );

        int minx1 = src.cols;
        int maxx1 = 0;
        int miny1 = src.rows;
        int maxy1 = 0;
        for( size_t i = 0; i < contours.size(); i++ )
        {
            approxPolyDP( contours[i], contours_poly[i], 3, true );
            boundRect[i] = boundingRect( contours_poly[i] );
            minEnclosingCircle( contours_poly[i], centers[i], radius[i] );
            Rect temp = boundRect[i];
            if (temp.width > 5 && temp.height > 5){
                //rectangle( drawing, boundRect[i].tl(), boundRect[i].br(), color, 2 );
                if (temp.x < minx1) minx1 = temp.x;
                if (temp.y < miny1) miny1 = temp.y;
                if (temp.x+temp.width > maxx1) maxx1 = temp.x+temp.width;
                if (temp.y+temp.height > maxy1) maxy1 = temp.y+temp.height;


            }
        }
        Rect r = Rect(minx1,miny1,maxx1-minx1,maxy1-miny1);


        /*
        int maxaire = boundRect[0].area();
        int maxindice = 0;
        for (size_t i = 0; i < boundRect.size(); i++ )
        {
            int aire = boundRect[i].area();
            if (aire > maxaire)
            {
                maxaire = aire;
                maxindice = i;
            }
        }

        Mat drawing = Mat::zeros( src.size(), CV_8UC3 );
        Scalar color = Scalar( rng.uniform(0, 256), rng.uniform(0,256), rng.uniform(0,256) );
        rectangle( drawing, boundRect[maxindice].tl(), boundRect[maxindice].br(), color, 2 );

        */

        //Approche 2 : Détection des pixels noirs. Beaucoup plus sensible au bruit, on décide de ne pas traiter les 3 pixels les plus
        // proches de l'image pour éviter les traces du cadre parfois encore présentes
        /*
        int minx = src.cols;
        int maxx = 0;
        int miny = src.rows;
        int maxy = 0;
        {
            for (int ligne = 0;ligne<src.rows;ligne++)
            {
                for (int col = 0;col<src.rows;col++)
                {

                    uchar pixel = src.at<uchar>(Point(col,ligne ));
                    if (pixel == 0){
                        if (col>maxx) maxx = col;
                        if (col<minx) minx = col;
                        if (ligne>maxy) maxy = ligne;
                        if (ligne<miny) miny = ligne;
                    }

                }
            }
        }
        //Rect r = Rect(minx,miny,maxx-minx,maxy-miny);
        */

        // La deuxième ligne correspond à l'approche 1
        dst = src(r);



    }

    string pourcentage_noir(const Mat& imagette_cropped) //Pourcentage de pixels noirs dans la Bounding box
    {
        int t = countNonZero(imagette_cropped);
        int s = imagette_cropped.size().area();
        int nbpixelsnoir = s-t;
        float pourcent = (float)nbpixelsnoir/(float)s;

        return std::to_string(pourcent);

    }

    string largeurhauteur(const Mat& agrandie) //Hauteur et largeur de la bounding box càd de l'image
    {
        const double w = agrandie.cols;
        const double h = agrandie.rows;

        return to_string(w/h);
    }

    //feature a vérifier
    string orientation_globale(const Mat& imagette) {

        Mat inv;
        bitwise_not(imagette,inv);

        Moments M = moments(inv);

        double teta = 0.5*(atan(2*M.m11/(M.m20-M.m02)));

        return to_string(teta);
    }


    string perimetre_centre_masse_avg_centroid(const Mat& imagette)
    {
        std::vector<std::vector<cv::Point>> contours;
        std::vector<cv::Vec4i> hierarchy;

        Mat inv;
        bitwise_not(imagette,inv);

        cv::findContours(imagette, contours, hierarchy,
                         cv::RETR_LIST, cv::CHAIN_APPROX_SIMPLE);

        // Premier contour


        Moments M = moments(inv);


        // Affichage des moments
        /*
        std::cout << "m00: " << M.m00 << std::endl;
        std::cout << "m10: " << M.m10 << std::endl;
        std::cout << "m01: " << M.m01 << std::endl;
        std::cout << "mu20: " << M.mu20 << std::endl;
        std::cout << "mu02: " << M.mu02 << std::endl;
        std::cout << "mu11: " << M.mu11 << std::endl;
        */

        double cx = (M.m10/M.m00 );
        double cy = (M.m01/ M.m00);
        if (!(cx>=0 && cx <= imagette.cols && cy>=0 && cy <= imagette.rows)){
            cx = imagette.cols/2.0;
            cy = imagette.rows/2.0;

        }

        Point centroid = Point(cx,cy);

        /* Affichage du centroide
        line(imagette,Point(floor(cx),floor(cy)),Point(floor(cx+10),floor(cy+10)),Scalar(100,0,0),5);

        imshow("ligne", imagette);
        waitKey();
        */
        double area =0;
        double perimeter = 0;
        double avg_centroidal_radius=0;

        float totalDistance = 0.0f;
        int total_points = 0;
        for (vector<Point> cnt :contours)
        {
            area += contourArea(cnt);
            perimeter += arcLength(cnt,true);

            for (const auto& pt : cnt) {
                // cv::norm computes the Euclidean distance
                totalDistance += cv::norm(pt - centroid);
                total_points++;
            }
        }


        avg_centroidal_radius = totalDistance/total_points;
        //std::cout << "Area: " << area << std::endl;
        //std::cout << "Perimeter: " << perimeter << std::endl;
        //std::cout<<"perimeter: "<<perimeter<<std::endl;

        return to_string(cx) + "," + to_string(cy) + "," + to_string(area) + "," + to_string(perimeter) + "," + to_string(avg_centroidal_radius);
    }

    string extraire_hu_moments(const Mat& img){
            double hu[7];
            string res;
            Mat img_gray;
            Mat canny;
            cvtColor( img, img_gray, COLOR_BGR2GRAY );
            blur( img_gray, img_gray, Size(3,3) );
            Canny( img_gray, canny, 100, 100*100, 3 );
            vector<vector<Point> > contours2;
            HuMoments(moments(canny), hu);
            /*
            cout << hu[0] << endl;
            cout << hu[1] << endl;
            cout << hu[2] << endl;
            cout << hu[3] << endl;
            cout << hu[4] << endl;
            cout << hu[5] << endl;
            cout << hu[6] << endl;
            */
            for (int i = 0; i < 7; i++) {
                res += hu[i];
                if (i != 6) {
                    res += ",";
                }
            }
            return res;
        }

    }



