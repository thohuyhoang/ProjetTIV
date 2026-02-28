//
// Created by ancel-yannick on 19/01/2026.
//

#ifndef PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H
#define PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H
#include <opencv2/core/mat.hpp>

using namespace std;
using namespace cv;
namespace traitement_imagettes
{

    extern Vec2i zones;
    extern vector<string> feature_names;
    extern vector<string> feature_names_for_zoning;

    void traitement(const cv::Mat& imagette, const string& sortie,const string& entry);
    string pourcentage_noir(const cv::Mat& imagette);
    string largeurhauteur(const cv::Mat& imagette);
    string perimetre_centre_masse_avg_centroid(const cv::Mat& imagette);
    void traitement(const cv::Mat& imagette);
    string extraire_hu_moments(const Mat& imagette);
    string orientation_globale(const Mat& imagette);

    void extraire_rect(const Mat& src,Mat& dst);

    //Permet d'appliquer f sur des zones
    //Mat img : l'image a traiter
    //Vec2i zones: 2 int qui correspondent a la taille de la grille a faire
    //T& f : la fonction a appliquer
    //Args... args : le reste des arguments à passer à la fonction
    template<typename T,typename... Args>
    auto zoning(const cv::Mat& img, cv::Vec2i zones,T& f,Args...args) {
        int x_len = img.cols;
        int y_len = img.rows;

        using ReturnType = std::invoke_result_t<T, cv::Mat, Args...>;
        std::vector<ReturnType> res;

        int x_zone_len = x_len/zones[0];
        int y_zone_len = y_len/zones[1];

        for (int i=0;i<=x_len-x_zone_len;i+=x_zone_len) {
            for (int j=0;j<=y_len-y_zone_len;j+=y_zone_len) {
                Mat new_img = img(Rect(i,j,x_zone_len,y_zone_len));
                res.push_back(f(new_img,args...));
            }
        }

        return res;
    }
}
#endif //PROJET_OPENCV_CMAKE_TRAITEMENT_IMAGETTES_H