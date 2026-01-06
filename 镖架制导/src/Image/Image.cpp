//
// Created by S1gMa on 25-2-14.
//

#include "Image.h"



Image::Image(PictureSource pictureSource, TF Image_isSave){
    this->pictureSource = pictureSource;

    //mode
    YAML::Node config = YAML::LoadFile(YAML_CONFIC_PATH);
    {//pictureSource path
        if(this->pictureSource == single_picture){
            image_path = config["single_picture"]["source_path"].as<std::string>();
        }
        else if(this->pictureSource == picture_dir){
            image_dir =  config["picture_dir"]["source_path"].as<std::string>();
            start_picture = config["picture_dir"]["picture_dir_start"].as<int>();
        }
        else if(this->pictureSource == video){
            video_path =  config["video"]["source_path"].as<std::string>();
        }
        else if(this->pictureSource == camera_){
            Cam_isOpen = true;
            this->Camerahk_prt = std::shared_ptr<HikCamera>(new HikCamera());
            this->Camerahk_prt->open();
            float exposure_time = config["camera"]["exposure_time"].as<float>();
            float gain = config["camera"]["gain"].as<float>();
            float fps  = config["camera"]["fps"].as<float>();
            this->Camerahk_prt->setExposureTime(exposure_time);
            this->Camerahk_prt->setGain(gain);
            this->Camerahk_prt->setFps(fps);

        }
    }
    {//save image or not and save image_path
        if(Image_isSave == TF::true_){
            Image_issave = true;
        }
        else if(Image_isSave == TF::false_){
            Image_issave = false;
        }
    }
    Cam_winname = config["camera"]["winname"].as<std::string>();
    input_w = config["picture_size"]["input_w"].as<int>();
    input_h = config["picture_size"]["input_h"].as<int>();
}


void Image::Init(){
    //视频的初始化ing
    if(pictureSource==video){
        cap = cv::VideoCapture(video_path);
    }
        //相机的初始化ing
    else if(pictureSource==camera_){
        this->Camerahk_prt->startGrabImage();
//        Camerahk_prt->CamMainSet();
        std::cout << "go on";
    }

    //窗口配置
//    cv::namedWindow(this->Cam_winname,0);
//    cv::resizeWindow(this->Cam_winname,cv::Size(input_w,input_h));
}

void Image::GetGammaCorrection(cv::Mat &src, cv::Mat &dst, const float fGamma) {
    unsigned char bin[256];
    for (int i = 0; i < 256; ++i) {
        bin[i] = saturate_cast<uchar>(pow((float) (i / 255.0), fGamma) * 255.0f);
    }
    dst = src.clone();
    const int channels = dst.channels();
    switch (channels) {
        case 1: {
            MatIterator_<uchar> it, end;
            for (it = dst.begin<uchar>(), end = dst.end<uchar>(); it != end; it++)
                *it = bin[(*it)];
            break;
        }
        case 3: {
            MatIterator_<Vec3b> it, end;
            for (it = dst.begin<Vec3b>(), end = dst.end<Vec3b>(); it != end; it++) {
                (*it)[0] = bin[((*it)[0])];
                (*it)[1] = bin[((*it)[1])];
                (*it)[2] = bin[((*it)[2])];
            }
            break;
        }
    }
}

cv::Mat Image::Image_Get(int after_picture){
    //get new picture
    if(this->pictureSource==picture_dir)
        dynamic_image_path = this->image_dir + std::to_string(this->start_picture + after_picture) +".jpg";

    // get picture
    switch (this->pictureSource) {
        case video:
            (this->cap).read(this->Cam_img);
            break;
        case camera_:
            this->Cam_img = this->Camerahk_prt->getImage();
            break;
        case single_picture:
            this->Cam_img = cv::imread(this->image_path);
            break;
        case picture_dir:
            this->Cam_img = cv::imread(this->dynamic_image_path);
            break;
        default:
            std::cerr << "no picture" << std::endl;
            break;
    }
    this->Cam_cloneing = this->Cam_img.clone();
    this->Cam_draw     = this->Cam_img.clone();
    if(cv::waitKey(1) == 'x'){
        after_picture++;
    }
    else if(cv::waitKey(1) == 'z'){
        after_picture--;
    }
    return this->Cam_img;
}
