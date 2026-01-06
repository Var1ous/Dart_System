//
// Created by S1gMa on 25-2-14.
//

#ifndef IMAGETOVEDIO_IMAGE_H
#define IMAGETOVEDIO_IMAGE_H

#include <eigen3/Eigen/Dense>
#include <eigen3/Eigen/Core>
#include <yaml-cpp/yaml.h>
#include <iostream>
#include <string>
#include <memory>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/core/eigen.hpp>

#include "../HikCamera/HikCamera.h"
#include "../General/General.h"

using namespace Camera_hk;

class Image {
private:
//mode
    PictureSource pictureSource;
//COMMON
    std::shared_ptr<HikCamera> Camerahk_prt = nullptr;
    cv::Mat Cam_img;
    cv::Mat Cam_cloneing;
    cv::Mat Cam_draw;
    std::string Cam_winname;
    cv::VideoCapture cap;
    bool Cam_isOpen = false;
    int input_w;
    int input_h;
    bool Image_issave;
    std::string Image_savepath;
    std::string image_dir;
    std::string image_path;
    std::string video_path;
    int start_picture;
//    int serial_number;
    std::string dynamic_image_path;

public:
    Image(PictureSource pictureSource, TF Image_isSave);
    void Init();
    void GetGammaCorrection(cv::Mat &src, cv::Mat &dst, const float fGamma);
    cv::Mat Image_Get(int after_picture = 0);
};


#endif //IMAGETOVEDIO_IMAGE_H
