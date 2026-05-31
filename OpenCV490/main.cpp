#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
    std::cout << "Hello OpenCV!" << std::endl;
    cv::Mat img = cv::Mat::zeros(400, 600, CV_8UC3);
    cv::putText(img, "OpenCV is working!", cv::Point(50, 200), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 255, 0), 2);
    cv::imshow("Test Window", img);
    cv::waitKey(0);
    return 0;
}

