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

    cv::Mat rotate_image(const string& lien_d_image,double angle_d_image) {

	// Load the image
	cv::Mat image = cv::imread(lien_d_image);
	if (image.empty()) {
		std::cout << "Could not load the image!" << std::endl;
		//return -1;
	}

	// Get image dimensions
	int height = image.rows;
	int width = image.cols;

	// Define the rotation center (usually the center of the image)
	cv::Point2f center(width / 2.0f, height / 2.0f);

	// Define the angle of rotation (in degrees)
	double angle = angle_d_image;

	// Define the scale factor (1.0 = no scaling)
	double scale = 1.0;

	// Get the 2x3 rotation matrix
	cv::Mat rotation_matrix = cv::getRotationMatrix2D(center, angle, scale);

	// Apply the affine transformation (rotate the image)
	cv::Mat rotated_image;
	cv::warpAffine(image, rotated_image, rotation_matrix, cv::Size(width, height));

	// Display the result

	return rotated_image;
	// cv::waitKey(0);
	// cv::destroyAllWindows();
	//return 0;
}
double distance2points(int x1, int y1, int x2, int y2) {
    double dx = x2-x1;
    double dy = y2-y1;
    return std::sqrt(dx*dx + dy*dy);
}

double calculate_image_angle(const string& lien_d_image) {
    // Charger l'image couleur
    cv::Mat img_rgb = cv::imread(lien_d_image);
    if (img_rgb.empty()) {
        std::cerr << "Erreur : impossible de lire l'image" << std::endl;
        return -1;
    }

    // Convertir en niveau de gris
    cv::Mat img_gray;
    cv::cvtColor(img_rgb, img_gray, cv::COLOR_BGR2GRAY);

    // Charger le template
    cv::Mat templateImg = cv::imread("../croix.png", cv::IMREAD_GRAYSCALE);
    if (templateImg.empty()) {
        std::cerr << "Erreur : impossible de lire le template" << std::endl;
        return -1;
    }

    // Dimensions du template
    int w = templateImg.cols;
    int h = templateImg.rows;

    // Matrice résultat pour le matchTemplate
    cv::Mat result;
    cv::matchTemplate(img_gray, templateImg, result, cv::TM_CCOEFF_NORMED);

    // Seuil de détection
    double threshold = 0.65;
    std::vector<cv::Point> detectedPoints;
    int x_avant, y_avant = -1;
    // Trouver toutes les positions dépassant le seuil
    for (int y = 0; y < result.rows; y++) {
        for (int x = 0; x < result.cols; x++) {
            if ((x_avant<0&&x_avant<0)||distance2points(x,y,x_avant,y_avant)>100) {
                if (result.at<float>(y, x) >= threshold) {
                    // Dessiner le rectangle sur l'image couleur
                    x_avant=x;
                    y_avant=y;
                    cv::Point pt(x, y);
                    detectedPoints.push_back(pt);

                    cv::rectangle(
                        img_rgb,
                        cv::Point(x, y),
                        cv::Point(x + w, y + h),
                        cv::Scalar(0, 0, 255),
                        2
                    );

            }


            }
        }
    }
    std::vector<cv::Point> position_des_croix;

    if (detectedPoints.size()>=2) {

        double distance_plus_grand = 0;
        for (int i = 0; i < detectedPoints.size(); i++) {
            for (int j = 0; j < detectedPoints.size(); j++) {
                double nouvelle_distance=distance2points(detectedPoints[i].x,detectedPoints[i].y,detectedPoints[j].x,detectedPoints[j].y);
                if (nouvelle_distance>distance_plus_grand) {
                    distance_plus_grand=nouvelle_distance;
                    cv::Point pt1(detectedPoints[i].x, detectedPoints[i].y);
                    cv::Point pt2(detectedPoints[j].x, detectedPoints[j].y);
                    position_des_croix.clear();
                    position_des_croix.push_back(pt1);
                    position_des_croix.push_back(pt2);
                };
            }
        }

    }else {
        position_des_croix = detectedPoints;
    }

    if (position_des_croix.size() == 2) {
        cv::Point p1 = position_des_croix[0];
        cv::Point p2 = position_des_croix[1];

        // ---- 1. Draw line between the two templates ----
        cv::line(img_rgb, p1, p2, cv::Scalar(0, 255, 0), 2);

        // ---- 2. Draw vertical line at the midpoint ----
        int midX = (p1.x + p2.x) / 2;
        int midY = (p1.y + p2.y) / 2;

        // vertical line goes from top to bottom
        cv::line(img_rgb,
                 cv::Point(midX, 0),
                 cv::Point(midX, img_rgb.rows),
                 cv::Scalar(255, 0, 0),
                 2);

        // ---- 3. Compute angle between the two lines ----

        // vector between the templates
        double vx = p2.x - p1.x;
        double vy = p2.y - p1.y;

        // vertical vector
        double ux = 0.0;
        double uy = 1.0;

        // dot product
        double dot = vx * ux + vy * uy;

        // magnitudes
        double magV = std::sqrt(vx * vx + vy * vy);
        double magU = std::sqrt(ux * ux + uy * uy);

        // cos(theta)
        double cosTheta = dot / (magV * magU);

        // clamp numerical errors
        cosTheta = std::max(-1.0, std::min(1.0, cosTheta));

        // convert to degrees
        double angleDeg = std::acos(cosTheta) * 180.0 / CV_PI;
        std::cout << "Nombre de croix = " << position_des_croix.size() << std::endl;

        std::cout << "Angle between lines = " << angleDeg << " degrees" << std::endl;
    	// // Sauvegarder le résultat
    	//cv::imwrite("../res8.png", img_rgb);

    	return angleDeg;
    }
    std::cout << "Cannot find the angle of the image "<< lien_d_image<<std::endl;


    return 0;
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
