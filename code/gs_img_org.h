#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

// nodes that will compose the quad tree of the image's quadrants
struct quadrant {
    // quadrant dimensions
    int x_min;
    int x_max;
    int y_min;
    int y_max;

    // quadrant's quadrants (quad tree node's 4 children)
    quadrant* upper_left = NULL;
    quadrant* upper_right = NULL;
    quadrant* lower_left = NULL;
    quadrant* lower_right = NULL;

    // details regarding this quadrant's pixels' stats
    double max;
    double min;
    double range;
};

// class that contains all the data related to the image and the
// quad tree being used to help analyze the image
class Image {
private:
    cv::Mat image;
    quadrant* root;
    
    // smallest size that a quadrant can be
    int min_quad_size;

    // largest acceptable range of pixel brightness within a quadrant
    double max_range;

    // dimmest a local max must be to be worth pursuing
    double dimmest_max;

    // vector of possible targets (the local maximums)
    std::vector<quadrant*> targets;

    // vector of combined nodes (inaccessible via the tree)
    std::vector<quadrant*> merged_nodes;

    // defines a quadrant using the supplied image and dimensions
    quadrant* build_quad(
        int left,
        int up,
        int right,
        int bot,
        const cv::Mat& img
    );

    // builds the quad tree by calling build_quad until end conditions are met
    void build_tree(quadrant* quad);

    // helper function to check and see if node actually has kids
    bool has_kids(quadrant* quad);

    // builds a vector of quad nodes that qualify as local maximums
    void build_targ_list(quadrant* quad);

    // helper function for refine_targ_list() that checks if the provided
    // nodes edges are touching
    bool is_neighbor(quadrant* q1, quadrant* q2);

    // helper function for refine_targ_list that recursively compares
    // the last node in targets to the rest to see if any are neighbors
    // and merges them if they are
    void compare_targ_nodes(std::queue<quadrant*>& comp);

    // filters through the initial targets and combines those that touch
    void refine_targ_list();

    void recursive_delete(quadrant* quad);

public:
    Image(
        cv::Mat img,
        int smallest_quad, 
        double largest_range, 
        double dim_max
    );

    ~Image() {
        recursive_delete(root);

        for(long unsigned int i = 0; i < merged_nodes.size(); ++i) {
            delete merged_nodes[i];
        }
    }

    // function to print locations of all potential targets to the terminal
    void print_target_coords();
};