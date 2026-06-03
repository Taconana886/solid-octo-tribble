#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;
bool isLightBlob(const vector<Point>& contour, double& aspectRatio, double& angle) {
    RotatedRect rotatedRect = minAreaRect(contour);
    float width = rotatedRect.size.width;
    float height = rotatedRect.size.height;
    if (width == 0 || height == 0) return false;
    if (width > height) {
        aspectRatio = width / height;
    } else {
        aspectRatio = height / width;
    }
    angle = rotatedRect.angle;
    if (aspectRatio < 2.5) return false;
    double area = contourArea(contour);
    if (area < 30 || area > 5000) return false;
    if (fabs(angle) < 20.0) return false; 
    
    return true;
}

int main() {
    
    Mat src = imread("test.jpg");
    if (src.empty()) {
        cout << "Could not load image!" << endl;
        return -1;
    }
    Mat gray, binary;
    cvtColor(src, gray, COLOR_BGR2GRAY);
    threshold(gray, binary, 0, 255, THRESH_BINARY | THRESH_OTSU);
    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 7));
    morphologyEx(binary, binary, MORPH_CLOSE, kernel);
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(binary, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    vector<RotatedRect> lightBlobs;
    vector<vector<Point>> validContours;
    
    for (const auto& contour : contours) {
        double aspectRatio, angle;
        if (isLightBlob(contour, aspectRatio, angle)) {
            RotatedRect rect = minAreaRect(contour);
            lightBlobs.push_back(rect);
            validContours.push_back(contour);
        }
    }
    
    
    Mat result = src.clone();
  
    for (size_t i = 0; i < lightBlobs.size(); i++) {
        Point2f vertices[4];
        lightBlobs[i].points(vertices);
        for (int j = 0; j < 4; j++) {
            line(result, vertices[j], vertices[(j+1)%4], Scalar(0, 255, 0), 2);
        }
        circle(result, lightBlobs[i].center, 3, Scalar(0, 0, 255), -1);
       
        cout << "Light " << i << ": Center=(" << lightBlobs[i].center.x << ","
             << lightBlobs[i].center.y << "), Angle=" << lightBlobs[i].angle << endl;
    }
    
    
    imshow("Binary", binary);
    imshow("Result", result);
    waitKey(0);
    
    return 0;
}
![alt text](image-1.png)