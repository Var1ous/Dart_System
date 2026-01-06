#include "Detection/GreenLight.h"

#include "Port/Port.h"

int main(){
    Image image(PictureSource::video, TF::true_);
    GreenLight greenLight;
    image.Init();
    greenLight.Init();
   // Port port(true_, UsePort::USB0);
    while(true) {
        //std:: cout<< "start" << std:: endl;
        cv::Mat img = image.Image_Get();
        if(!img.empty()){
            cv::Point center =  greenLight.findGreenLightCenter(img);
            while(true) {

                cv::Mat img = image.Image_Get();
                cv::Mat image = img.clone();
              //  greenLight.findGreenLightCenter(image);
                int x, y, X, Y;
                cv::Point center = greenLight.findGreenLightCenter(image);
                cv::Point Center = greenLight.findRedLightCenter(image);
                x = center.x;
                y = center.y;
                X = Center.x;
                Y = Center.y;
                cv::Point goal_point(Y, X);
                cv::Point now_point(y, x);
                std:: cout << goal_point << " " << now_point << std:: endl;
               if(cv::waitKey(20) == ' ') {
                   break;
               }
              //  port.sendGreenLightData(now_point, goal_point);
                std:: cout << goal_point << " " << now_point << std:: endl;
            }
        }
        std:: cout << "Find no image!!!" << std:: endl;
    }
    return 0;
}