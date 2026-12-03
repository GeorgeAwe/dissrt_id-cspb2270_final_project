#include <opencv2/opencv.hpp>
#include "../code/gs_img_org.h"
#include <iostream>
#include <string>

using namespace std;

void image_analysis(std::string img_path) {
    // Import image data
    cv::Mat img = cv::imread(img_path, cv::IMREAD_GRAYSCALE);

    if (img.empty()) { std::cerr << "Could not read " << img_path << "\n"; return; }

    // Create tree
    Image img_analyzed(img, 1, 5, 150);

    // print results
    img_analyzed.print_target_coords();
}

void output_divider() {
    cout << "\n\n";
    cout << "================================================";
    cout << "\n\n";
}

int main() {
    cout << "8x8 pixel image with single 'target'" << endl;
    image_analysis("small_1_target.png");
    output_divider();
    
    cout << "500x500 pixel image with nine 'targets'" << endl;
    image_analysis("medium_9_targets.png");
    output_divider();

    cout << "2048x2048 pixel image with 14 'targets'" << endl;
    image_analysis("large_14_targets.png");
    output_divider();
    
    cout << "2048x2048 pixel image with 40 simulated targets" << endl;
    image_analysis("simulated_targets.png");
}
