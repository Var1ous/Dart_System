//
// Created by S1gMa on 25-2-14.
//

#ifndef TIMER_TEST_GREEN_LIGHT_H
#define TIMER_TEST_GREEN_LIGHT_H

#include "../Image/Image.h"

class GreenLight {
private:
//old
//    int h_low  = 60 ,
//        h_high = 140,
//        s_low  = 80 ,
//        s_high = 255,
//        v_low  = 141,
//        v_high = 255,
//        B_low  = 0  ,
//        B_high = 255,
//        G_low  = 201,
//        G_high = 255,
//        R_low  = 0  ,
//        R_high = 179;
//    int h_low  = 30,h_high = 120,s_low  = 40,s_high = 255,v_low  = 138,v_high = 255,B_low  = 100,B_high = 255,G_low  = 220,G_high = 255,R_low  = 100,R_high = 245;
   // int h_low  = 30,h_high = 120,s_low  = 40,s_high = 255,v_low  = 138,v_high = 255,B_low  = 90,B_high = 255,G_low  = 220,G_high = 255,R_low  = 60,R_high = 245;
//    int h_low  = 30,h_high = 120,s_low  = 40,s_high = 255,v_low  = 138,v_high = 255,B_low  = 90,B_high = 255,G_low  = 220,G_high = 255,R_low  = 60,R_high = 245;
    int h_low  = 0,h_high = 180,s_low  = 0,s_high = 255,v_low  = 60,v_high = 255,B_low  = 68,B_high = 255,G_low  = 54,G_high = 255,R_low  = 85,R_high = 255;
    int R_B_low  = 0,R_B_high = 255,R_G_low  = 0,R_G_high = 255,R_R_low  = 76,R_R_high = 255;


    cv::Point goal_point;
public:
    void Init();
    cv::Point findGreenLightCenter(cv::Mat img);

    cv::Point findRedLightCenter(cv::Mat img);

};


#endif //TIMER_TEST_GREEN_LIGHT_H
