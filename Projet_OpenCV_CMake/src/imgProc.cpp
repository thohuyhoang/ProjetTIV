//
// Created by isidore on 10/12/2025.
//

#include "../include/imgProc.h"

#include <map>
#include <opencv2/imgproc.hpp>
#include <algorithm>
#include <sys/stat.h>

#include "../include/recup_imagettes.h"
using namespace recup_imagettes;

#define Y_REF 3508 ;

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

    //Recupère les imagettes
    //En entrée : l'image, le path ou écrir les imagettes rognés, une adress pour y stocker les coordonnées des imagettes (pour la fonction extraire labels)
    //et un vecteur avec les positions des croix (qui viennent de rotate image)
    //En sortie : écrit les imagettes rognés avec le numéro de leur position. De 1 à 35, de haut en bas et de gauche a droite.
    void extraire_imagettes(const Mat& img,const string& path,vector<Vec4i>& imagettes_coords, const vector<cv::Point>& position_des_croix, vector<Mat>& images) {


        //Extrait les imagettes en différentes images
        vector<CropImg> cropped;
        crop(img,cropped,position_des_croix,true);

        //Efface tous les cadres
        for_each(cropped.begin(),cropped.end(),
            [&img](CropImg& crop_img) {
                effacer_cadre_rognage(crop_img.img,img.rows);
            });

        //Tri les imagettes pour avoir leur position dans l'image (de haut en bas et de gauche à droite)
        trier_imagettes(cropped);


        //Sauvegarde les imagette dans un dossier
        for (int i=0;i<cropped.size();i++) {

            imagettes_coords.push_back(cropped[i].coord);
            images.push_back(cropped[i].img);
            /*
            string new_path = path + "/imagette_" + to_string(i) + ".png";
            bool success = imwrite(new_path, cropped[i].img);
            if (!success) {
                std::cerr << "Erreur : Impossible d'écrire dans " << new_path << std::endl;
            }
            */
        }

    }

    int scripteurFromBandeau(Mat bandeau)
    {
        //Je convertis l'image en noir et blanc puis applique un seuil pour une analyse plus simple

        Mat img_gray;
        cvtColor(bandeau,img_gray ,COLOR_BGR2GRAY);

        Mat thresh;
        threshold(img_gray, thresh, 165, 255, THRESH_BINARY);
        imshow("bandeau", thresh);
        int KERNEL_SIZE = 5;
        int KERNEL_NETTOYAGE_SIZE = 2;

        Mat element = getStructuringElement(
            MORPH_RECT,
            Size(KERNEL_SIZE,
                 KERNEL_SIZE),
            Point(-1,
                  -1));

        //Ouverture pour des carrés noirs trop blancs
        morphologyEx(thresh, thresh,
                     MORPH_OPEN, element,
                     Point(-1, -1), 1);
        //Fermeture pour faire au plus disparaitre les croix
        morphologyEx(thresh, thresh,
                     MORPH_CLOSE, element,
                     Point(-1, -1), 1);

        imshow("bandeau", thresh);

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

double calculate_image_angle(const string& lien_d_image, std::vector<cv::Point>& position_des_croix) {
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

    //recupère les picto et les tailles
    //En entrée l'image, les coordonnées des imagettes (renvoyés par recup_imagettes)
    //et un booleen a true si on veut les tailles et false si on veut les picto
    //Donne en sortie un vecteur de tailles 7 avec le label trouvé pour chaque lignes
    vector<string> recup_labels(Mat img,vector<Vec4i> imagettes_coords,bool recup_tailles = false) {
        int y_image = img.rows;
        //int y_ref = Y_REF;
        double THRESHOLD_DETECTION = 0.6; //Seuil de detection pour le matchTemplate
        //int SEUIL_MEME_LIGNE = (100/y_ref)*y_image;
        int SEUIL_MEME_LIGNE = 100;
        int OFFSET_DETCTION_LIGNE = 0;

        static vector<string> template_to_open = {
            "attention",
            "bombe",
            "bonhomme",
            "bonhomme_couche",
            "cascade",
            "croix",
            "eclair",
            "F",
            "feu",
            "interdit",
            "mort",
            "P",
            "vague",
            "voiture",
            "large",
            "medium",
            "small"
        };

        //Vecteur avec les template en Mat
        static std::map<string,Mat> templateImgs = []() {
            std::map<string,Mat> v;

            for (const string& name:template_to_open) {
                // Tout votre bloc de code "statique" va ici
                Mat img = imread("../Pattern/" + name + ".png", cv::IMREAD_GRAYSCALE);
                if (!img.empty()) {
                    v[name] = img;
                } else {
                    std::cerr << "Erreur chargement template" << std::endl;
                }
            }
            return v;
        }();



        vector<string> templateNames;

        if (recup_tailles) {
            //OFFSET_DETCTION_LIGNE = (40/y_ref)*y_image;
            OFFSET_DETCTION_LIGNE = 40;

            templateNames = {
                "large",
                "medium",
                "small"
            };
        }
        else {
            templateNames = {
                "attention",
                "bombe",
                "bonhomme",
                "bonhomme_couche",
                "cascade",
                "croix",
                "eclair",
                "F",
                "feu",
                "interdit",
                "mort",
                "P",
                "vague",
                "voiture"
            };
        }

        cvtColor(img, img, cv::COLOR_BGR2GRAY);

        //The result of the search. For every line there is a vector that said how many template have been found
        vector<vector<int>> labels_found(7,vector<int>(templateNames.size()));

        int numTemplate = 0;
        for(const string& name:templateNames) {

            const Mat& templateImg = templateImgs[name];

            int w = templateImg.cols;
            int h = templateImg.rows;

            // Matrice résultat pour le matchTemplate
            Mat result;
            matchTemplate(img, templateImg, result, cv::TM_CCOEFF_NORMED);

            //Trouve tous les templates
            vector<int> y_found;
            // Trouver toutes les positions dépassant le seuil
            for (int y = 0; y < result.rows; y++) {
                for (int x = 0; x < result.cols; x++) {
                    if (result.at<float>(y, x) >= THRESHOLD_DETECTION) {
                        y_found.push_back(y);
                    }
                }
            }

            //Pour chaque lignes
            for (int i=0; i < 7; i++) {
                for (int y:y_found) {
                    Vec4i coord_ligne = imagettes_coords[i*5];
                    // if (templateNames[numTemplate] == "voiture.png") {
                    //     cv::circle(img,Point(50,y+w/2),10,2,10);
                    //     cv::circle(img,Point(250,(coord_ligne[1]+ (coord_ligne[3] - coord_ligne[1])/2 )),10,2,10);
                    // }
                    if (abs(y+h/2-(coord_ligne[1]+ (coord_ligne[3] - coord_ligne[1])/2 + OFFSET_DETCTION_LIGNE) ) <= SEUIL_MEME_LIGNE) {
                        labels_found[i][numTemplate]++;
                    }
                }
            }


            numTemplate++;
        }

        //On regarde pour chaque ligne quel template a été le plus trouvé
        vector<string> labels(7);
        for (int i=0; i < 7; i++) {
            const auto max = std::max_element(labels_found[i].begin(), labels_found[i].end());
            const int indice = static_cast<int>(std::distance(labels_found[i].begin(), max));
            if (labels_found[i][indice] == 0) {
                labels[i] = "R";
            }else {
                labels[i] = templateNames[indice];

            }
        }

        return labels;

    }
    vector<Point> trouver_positions_croix (const string& lien_d_image) {
    // Charger l'image couleur
    cv::Mat img_rgb = cv::imread(lien_d_image);
    if (img_rgb.empty()) {
        std::cerr << "Erreur : impossible de lire l'image" << std::endl;
        return vector<Point>();
    }

    // Convertir en niveau de gris
    cv::Mat img_gray;
    cv::cvtColor(img_rgb, img_gray, cv::COLOR_BGR2GRAY);

    // Charger le template
    cv::Mat templateImg = cv::imread("../croix.png", cv::IMREAD_GRAYSCALE);
    if (templateImg.empty()) {
        std::cerr << "Erreur : impossible de lire le template" << std::endl;
        return vector<Point>();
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
    return position_des_croix;
}

    vector<int> check_resolution(Mat img) {

        string refPath = "../../baseTest/00002.png";

		//chargement img 00002
   		Mat refImg = imread(refPath);
    	if (refImg.empty()){
        	throw runtime_error("Impossible de charger l'image de référence");
    	}

    	Size refSize = refImg.size();
    	Size imgSize = img.size();

    	//cas 1 : les 2 img font la même taille yahoo
    	if (refSize == imgSize){
        	return {imgSize.width, imgSize.height};
    	}

		//cas 2 : les 2 img ne font pas la même taille (chiant)
		double ratioX = static_cast<double>(imgSize.width) / refSize.width;
    	double ratioY = static_cast<double>(imgSize.height) / refSize.height;

    	//vérification que le ratio est uniforme
    	if (abs(ratioX - ratioY) > 1e-6){
        	throw runtime_error("Les ratios X et Y sont différents (redimensionnement non uniforme)");
    	}

		vector<string> patternPaths = {
        	"attention.png",
            "bombe.png",
            "bonhomme.png",
            "bonhomme_couche.png",
            "cascade.png",
            "croix.png",
            "eclair.png",
            "F.png",
            "feu.png",
            "interdit.png",
            "mort.png",
            "P.png",
            "vague.png",
            "voiture.png",
			"large.png",
            "medium.png",
            "small.png"
    	};

		double ratio = ratioX;
		string outputDir = "../Pattern_" + to_string(ratio);

		//création du dossier Pattern_ratio
        mkdir(outputDir.c_str(), 0777);

    	//redimensionnement de toutes les images de la liste
    	for (const auto& path : patternPaths){
        	Mat pattern = imread("../Pattern/" + path);
        	if (pattern.empty()){
            	cerr << "Impossible de charger : " << path << endl;
            	continue;
        	}

        	Mat resized;
        	resize(pattern, resized, Size(), ratio, ratio, INTER_LINEAR);

        	string newPath = outputDir + "/" + path;

        	bool success = imwrite(newPath, resized);
    	    if (!success) {
    	        std::cerr << "Erreur : Impossible d'écrire dans " << newPath << std::endl;
    	    }
    	}

    	return {imgSize.width, imgSize.height};

    }


}
