#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    cv::Mat t = cv::Mat::zeros(8, 8, CV_8UC1);
    t.at<uchar>(2, 5) = 255;                 // row 2, col 5
    cv::imwrite("smoke.png", t);

    cv::Mat back = cv::imread("smoke.png", cv::IMREAD_GRAYSCALE);
    std::cout << "OpenCV " << CV_VERSION << ", " << back.cols << "x" << back.rows
              << ", pixel(2,5) = " << int(back.at<uchar>(2, 5)) << "\n";
}
