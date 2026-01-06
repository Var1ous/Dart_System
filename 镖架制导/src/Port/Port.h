//
// Created by S1gMa on 25-2-14.
//

#ifndef GREENLIGHT_PORT_H
#define GREENLIGHT_PORT_H

#include "CRC_Check.h"
#include "serialport.h"
//#include "Timer.h"
#include "../General/General.h"
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>


class Port {
private:
    int fd;
    bool is_openPort;
    const char *port_path;
    std::shared_ptr<SerialPort> serialPort_ptr = nullptr ;
    int greenLight_size = 18;
    DART_DATA dartData;

public:
    Port(TF is_openPort, UsePort usePort);
    void clearBuff();
    void sendGreenLightData(cv::Point goal_point, cv::Point now_point);
};



#endif //GREENLIGHT_PORT_H
