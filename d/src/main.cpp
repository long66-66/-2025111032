#include<opencv2/opencv.hpp>
#include<iostream>
#include<vector>
#include<cmath>

int main() {
    std::string inputVideoPath = "/home/long/c++/d/output_0.avi";   //输入输出路径
    std::string outputVideoPath = "/home/long/c++/d/input_video.avi";
    cv::VideoCapture cap(inputVideoPath);
    if (!cap.isOpened()) {
        std::cerr << "Error: Could not open video." << std::endl;
        return -1;
    }

    cv::Point2f center(689,770);    //中心坐标，即车的位置
    cv::Point2f prev(0,0);
    double fps = 60.0;

    cv::Mat frame;  //原始图像
    cv::Mat croppedImage;  //新图像
    cv::Mat grayImg;    //灰度图像
    cv::Mat binaryImage;    //二值化图像
    cv::Mat contourImage;    //轮廓图像

    while (true) {
        cap >> frame;
        if (frame.empty()) {
            break;
        }  //按帧读取视频

        std::vector<cv::Mat> channels;  //分离通道
        split(frame, channels);
        //访问通道
        cv::Mat blueChannel = channels[0];
        cv::Mat greenChannel = channels[1];
        cv::Mat redChannel = channels[2];   

        cv::cvtColor(frame, grayImg, cv::COLOR_BGR2GRAY); //灰度图

        //二值化
        int thresholdValue = 128;
        cv::threshold(grayImg, binaryImage, thresholdValue, 255, cv::THRESH_BINARY);

        //去噪
        cv::GaussianBlur(binaryImage, binaryImage, cv::Size(5, 5), 0);
        //检测边缘
        cv::Mat edges;
        cv::Canny(binaryImage, edges, 100, 200);
        //查找轮廓
        std::vector<std::vector<cv::Point>> contours;
        std::vector<cv::Vec4i> hierarchy;
        cv::findContours(edges, contours, hierarchy, cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
        contourImage = cv::Mat::zeros(frame.size(), CV_8UC3);
        cv::drawContours(contourImage, contours, -1, cv::Scalar(255, 0, 0), 2);

        //计算角速度
        double angular_velocity = 0.0;

        if (!contours.empty()) {
            auto largest = *std::max_element(contours.begin(), contours.end(),
                [](auto& a, auto& b) { return cv::contourArea(a) < cv::contourArea(b); });

            if (cv::contourArea(largest) > 50) {
                cv::RotatedRect rect = cv::minAreaRect(largest);
                cv::Point2f current = rect.center;

                // 绘制装甲板边界框
                cv::Point2f vertices[4];
                rect.points(vertices);
                for (int i = 0; i < 4; i++) {
                    cv::line(frame, vertices[i], vertices[(i+1)%4], cv::Scalar(0, 255, 0), 2);
                }

                if (prev != cv::Point2f(0, 0)) {
                    double a1 = atan2(prev.y - center.y, prev.x - center.x);
                    double a2 = atan2(current.y - center.y, current.x - center.x);
                    double angle_diff = a2 - a1;

                    if (angle_diff > CV_PI) angle_diff -= 2 * CV_PI;
                    if (angle_diff < -CV_PI) angle_diff += 2 * CV_PI;

                    angular_velocity = angle_diff * fps;
                }
                prev = current;
            }
        }

        //显示角速度
        cv::putText(frame, "Vel: " + std::to_string(angular_velocity).substr(0, 6),
                   cv::Point(50, 50), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 255, 255), 2);
        
        //显示图像
        cv::imshow("Contour Image", contourImage);
        cv::imshow("Video", frame);
        if (cv::waitKey(10) >= 0) break;
    }
    cap.release();
    return 0;
}
