#include <opencv2/opencv.hpp>
#include "../code/gs_img_org.h"
#include <iostream>
#include <string>

int main() {
    std::string img_path = "internet_pic.png";

    // Import image data
    cv::Mat img = cv::imread(img_path, cv::IMREAD_GRAYSCALE);

    if (img.empty()) { std::cerr << "Could not read " << img_path << "\n"; return 1; }

    // Create tree
    Image img_analyzed(img, 1, 5, 150);

    // print results
    img_analyzed.print_target_coords();
}
