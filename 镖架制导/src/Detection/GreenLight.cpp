//
// Created by S1gMa on 25-2-14.
//

#include "GreenLight.h"

using namespace Camera_hk;

void GreenLight::Init(){
    cv::namedWindow("Trackbars",  cv::WINDOW_NORMAL);
    cv::createTrackbar("Hue Low", "Trackbars", &h_low, 180 );
    cv::createTrackbar("Hue High", "Trackbars", &h_high, 180 );
    cv::createTrackbar("Saturation Low", "Trackbars", &s_low, 255 );
    cv::createTrackbar("Saturation High", "Trackbars", &s_high, 255 );
    cv::createTrackbar("Value Low", "Trackbars", &v_low, 255 );
    cv::createTrackbar("Value High", "Trackbars", &v_high, 255 );

    cv::createTrackbar("G_B Low", "Trackbars", &B_low, 180 );
    cv::createTrackbar("B High", "Trackbars", &B_high, 255 );
    cv::createTrackbar("G Low", "Trackbars", &G_low, 255 );
    cv::createTrackbar("G High", "Trackbars", &G_high, 255 );
    cv::createTrackbar("R Low", "Trackbars", &R_low, 180 );
    cv::createTrackbar("R High", "Trackbars", &R_high, 255 );

//    cv::namedWindow("org", cv::WINDOW_NORMAL);
//    cv::namedWindow("blur", cv::WINDOW_NORMAL);
//    cv::namedWindow("blur + erode + dilate", cv::WINDOW_NORMAL);
    cv::namedWindow("hsv", cv::WINDOW_NORMAL);
    cv::namedWindow("bgr", cv::WINDOW_NORMAL);
    cv::namedWindow("mask", cv::WINDOW_NORMAL);
    cv::namedWindow("img_template", cv::WINDOW_NORMAL);
    cv::namedWindow("ellipse", cv::WINDOW_NORMAL);

    cv::createTrackbar("R_B Low", "Trackbars", &R_B_low, 180 );
    cv::createTrackbar("R_B High", "Trackbars", &R_B_high, 255 );
    cv::createTrackbar("R_G Low", "Trackbars", &R_G_low, 255 );
    cv::createTrackbar("R_G High", "Trackbars", &R_G_high, 255 );
    cv::createTrackbar("R_R Low", "Trackbars", &R_R_low, 180 );
    cv::createTrackbar("R_R High", "Trackbars", &R_R_high, 255 );

//    cv::namedWindow("org", cv::WINDOW_NORMAL);
//    cv::namedWindow("blur", cv::WINDOW_NORMAL);
//    cv::namedWindow("blur + erode + dilate", cv::WINDOW_NORMAL);
 //   cv::namedWindow("hsv", cv::WINDOW_NORMAL);
}

cv::Point GreenLight::findGreenLightCenter(cv::Mat img){

    cv::Point center(-1,-1);
  //  bool flag = false;
    //process image and imshow result
//    cv::imshow("org", img);

    // gauss
    cv::GaussianBlur(img, img, cv::Size(5, 5), 0, 0);
//    cv::imshow("blur", img);

    // 腐蚀膨胀（闭运算？）
    cv::erode(img, img, 5);
    cv::dilate(img, img, 5);
//    cv::imshow("blur + erode + dilate", img);


    cv::Mat draw_img = img.clone();
    cv::Mat hsv, mask_hsv;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, cv::Scalar(h_low, s_low, v_low), cv::Scalar(h_high, s_high, v_high), mask_hsv);
    cv::Mat bgr, mask_bgr;
    bgr = img.clone();
    cv::inRange(bgr, cv::Scalar(B_low, G_low, R_low), cv::Scalar(B_high, G_high, R_high), mask_bgr);
    cv::Mat mask = mask_hsv & mask_bgr;
    cv::imshow("hsv", mask_hsv);
    cv::imshow("bgr", mask_bgr);
    cv::imshow("mask", mask);

    std::vector<std::vector<cv::Point>> contours_template;
    std::vector<cv::Vec4i> hierarchy;
    //寻找边界
    findContours(mask, contours_template, hierarchy,cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE, cv::Point());

    // 找到最大的轮廓
    double maxArea = 1000;      //750-1300 base
    double minArea = 1;      //750-1300 base

    //outpose  2000-2500  // 2150-2600
//    int i = -1;


    for (int i = 0; i < contours_template.size(); i++)
    {

        double area = contourArea(contours_template[i]);
        if(area>0){
            std::cout << "area: " << area << std::endl;
        }

        if (area < maxArea && area > minArea)
        {
//                maxArea = area;
            std::vector<std::vector<cv::Point>> contours_template_;
            std::vector<cv::Vec4i> hierarchy_;
            contours_template_.emplace_back(contours_template[i]);
            hierarchy_.emplace_back(hierarchy[i]);

            //绘制边界,查看是否是我们的目标轮廓
            drawContours(draw_img, contours_template_, 0, cv::Scalar(0, 255, 255), 1, 8, hierarchy_);
            cv::RotatedRect ellipse = fitEllipse(contours_template[i]);
            cv::ellipse(draw_img, ellipse, cv::Scalar(255, 0, 255), 2);
            float ab = float (ellipse.boundingRect() .width)/ float (ellipse.boundingRect().height);
            std::cout << "a/b: " << ab << std::endl;
            if(0.8 < ab && ab < 1.25){
                center = ellipse.center;
                cv::circle(draw_img, center, 1,cv::Scalar(255, 0, 0), 5);
                std::cout << "succeced !!" << std::endl;
            }
            if(center.x != -1 && center.y != -1){
                //flag = true_;
                std:: cout << center.x << " " << center.y << std:: endl;
                std::cout << "h_low  = " << h_low  << "," <<
                          "h_high = " << h_high << "," <<
                          "s_low  = " << s_low  << "," <<
                          "s_high = " << s_high << "," <<
                          "v_low  = " << v_low  << "," <<
                          "v_high = " << v_high << "," <<
                          "B_low  = " << B_low  << "," <<
                          "B_high = " << B_high << "," <<
                          "G_low  = " << G_low  << "," <<
                          "G_high = " << G_high << "," <<
                          "R_low  = " << R_low  << "," <<
                          "R_high = " << R_high << "; " << std::endl;
            }


        }
    }

    imshow("img_template", draw_img);
    imshow("ellipse", draw_img);


    cv::waitKey(1);

    return center;

}

cv::Point GreenLight::findRedLightCenter(cv::Mat img){

    cv::Point center(-1,-1);
    //  bool flag = false;
    //process image and imshow result
//    cv::imshow("org", img);

    // gauss
    cv::GaussianBlur(img, img, cv::Size(5, 5), 0, 0);
//    cv::imshow("blur", img);

    // 腐蚀膨胀（闭运算？）
    cv::erode(img, img, 5);
    cv::dilate(img, img, 5);
//    cv::imshow("blur + erode + dilate", img);


    cv::Mat draw_img = img.clone();
    cv::Mat hsv, mask_hsv;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, cv::Scalar(h_low, s_low, v_low), cv::Scalar(h_high, s_high, v_high), mask_hsv);
    cv::Mat bgr, mask_bgr;
    bgr = img.clone();
    cv::inRange(bgr, cv::Scalar(R_B_low, R_G_low, R_R_low), cv::Scalar(R_B_high, R_G_high, R_R_high), mask_bgr);
    cv::Mat mask = mask_hsv & mask_bgr;
    cv::imshow("R_R_hsv", mask_hsv);
    cv::imshow("R_R_bgr", mask_bgr);
    cv::imshow("R_R_mask", mask);

    std::vector<std::vector<cv::Point>> contours_template;
    std::vector<cv::Vec4i> hierarchy;
    //寻找边界
    findContours(mask, contours_template, hierarchy,cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE, cv::Point());

    // 找到最大的轮廓
    double maxArea = 2000;      //750-1300 base
    double minArea = 30;      //750-1300 base

    //outpose  2000-2500  // 2150-2600
//    int i = -1;


    for (int i = 0; i < contours_template.size(); i++)
    {

        double area = contourArea(contours_template[i]);
        if(area>0){
            std::cout << "area: " << area << std::endl;
        }

        if (area < maxArea && area > minArea)
        {
//                maxArea = area;
            std::vector<std::vector<cv::Point>> contours_template_;
            std::vector<cv::Vec4i> hierarchy_;
            contours_template_.emplace_back(contours_template[i]);
            hierarchy_.emplace_back(hierarchy[i]);

            //绘制边界,查看是否是我们的目标轮廓
            drawContours(draw_img, contours_template_, 0, cv::Scalar(0, 255, 255), 1, 8, hierarchy_);
            cv::RotatedRect ellipse = fitEllipse(contours_template[i]);
            cv::ellipse(draw_img, ellipse, cv::Scalar(255, 0, 255), 2);
            float ab = float (ellipse.boundingRect() .width)/ float (ellipse.boundingRect().height);
            std::cout << "a/b: " << ab << std::endl;
            if(0.8 < ab && ab < 1.25){
                center = ellipse.center;
                cv::circle(draw_img, center, 1,cv::Scalar(255, 0, 0), 5);
                std::cout << "succeced !!" << std::endl;
            }
            if(center.x != -1 && center.y != -1){
                //flag = true_;
                std:: cout << center.x << " " << center.y << std:: endl;
                std::cout << "R_h_low  = " << h_low  << "," <<
                          "R_h_high = " << h_high << "," <<
                          "R_s_low  = " << s_low  << "," <<
                          "R_s_high = " << s_high << "," <<
                          "R_v_low  = " << v_low  << "," <<
                          "R_v_high = " << v_high << "," <<
                          "R_B_low  = " << R_B_low  << "," <<
                          "R_B_high = " << R_B_high << "," <<
                          "R_G_low  = " << R_G_low  << "," <<
                          "R_G_high = " << R_G_high << "," <<
                          "R_R_low  = " << R_R_low  << "," <<
                          "R_R_high = " << R_R_high << "; " << std::endl;
            }


        }
    }

    imshow("R_img_template", draw_img);
    imshow("R_ellipse", draw_img);


    cv::waitKey(1);

    return center;

}

//首先，对输入图像进行预处理，包括高斯模糊以滤除噪声，以及形态学闭运算（先腐蚀后膨胀）来连接可能断裂的目标区域并消除细小噪点；
//接着，进行颜色识别与过滤，算法同时利用HSV和BGR两个颜色空间进行阈值分割，生成对应的二值掩膜，并将两个掩膜进行“与”操作融合；
//然后，在融合后的二值图像上查找轮廓，并依据设定的面积范围进行初步筛选；
//对于通过面积筛选的轮廓，算法会进行椭圆拟合，并计算其外接矩形的宽高比，当宽高比接近1（代码中为0.8至1.25之间）时，认为该轮廓符合圆形或近似圆形光源的特征，并将其中心点坐标作为识别结果输出。
//整个算法通过多级过滤（颜色、面积、形状）来确保识别的准确性，并且设计了用于红色光源识别的类似函数。