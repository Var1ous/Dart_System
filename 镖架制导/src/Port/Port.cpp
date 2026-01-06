//
// Created by S1gMa on 25-2-14.
//

#include "Port.h"


Port::Port(TF is_openPort, UsePort usePort) {
    if(is_openPort == true_){
        this->is_openPort = true;
        this->port_path  = ("/dev/ttyUSB" + std::to_string(usePort)).data();
        this->serialPort_ptr = std::shared_ptr<SerialPort>(new SerialPort());
        this->serialPort_ptr->initSerialPort(this->port_path);
        this->fd = this->serialPort_ptr->fd;

    }else{
        std::cout << "!!! PORT IS CLOSE ，IS NOT OPEN" << std::endl;
        this->is_openPort = false;
    }

}

void Port::clearBuff() {
    tcflush(fd, TCIFLUSH);
}


void Port::sendGreenLightData(cv::Point goal_point, cv::Point now_point){
    int size = greenLight_size + CRC16_LEN;
   // int size = greenLight_size;
    std:: cout << size << std::endl;
    unsigned char outputData[size];

    DART_DATA dartData = {
            0xA55A,
            static_cast<float>(goal_point.x),
            static_cast<float>(goal_point.y),
            static_cast<float>(now_point.x),
            static_cast<float>(now_point.y)
    };
 //   std:: cout << dartData.data.current_x << " " << dartData.data.current_y << " " << dartData.data.target_x << " " << dartData.data.target_y << std:: endl;
    memcpy(outputData,dartData.u_char8,sizeof(dartData.u_char8));

    for (int i = 0; i < 20; i++) {
        printf("%X ",outputData[i]);
    }
    Append_CRC16_Check_Sum(outputData, size);
    int write_stauts = write(fd, outputData, size);
    std::cout << "write_stauts: " << write_stauts << std::endl;


}
