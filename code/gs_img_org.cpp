#include "../code/gs_img_org.h"

using namespace std;

quadrant* Image::build_quad(int left, int up, int right, int bot, const cv::Mat& img) {
    // create a new quadrant node
    quadrant* ret = new quadrant;

    // define values of the quadrant structure
    ret->x_min = left;
    ret->y_min = up;
    ret->x_max = right;
    ret->y_max = bot; 

    // create the quadrant from the image
    cv::Rect roi(left, up, right - left, bot - up);
    cv::Mat quad = img(roi);

    // get the dimmest and brightest values for the range of the image
    cv::minMaxLoc(quad, &ret->min, &ret->max, NULL, NULL);

    // determine range between min and max
    ret->range = ret->max - ret->min;

    return ret;
}

void Image::build_tree(quadrant* quad) {
    // get useful values
    int left = quad->x_min;
    int center = (quad->x_max + quad->x_min) / 2;
    int right = quad->x_max;
    int up = quad->y_min;
    int mid = (quad->y_max + quad->y_min) / 2;
    int bot = quad->y_max;

    // check if quad needs to be split
    if((quad->range <= max_range) || (quad->max < dimmest_max)) {
        return;
    }

    // check for a large enough quadrant to split
    if(
        (quad->x_max - quad->x_min < min_quad_size * 2) || 
        (quad->y_max - quad->y_min < min_quad_size * 2)
    ) {
        return;
    }

    // create the 4 children if it hasn't been interrupted yet
    quad->upper_left = build_quad(left, up, center, mid, image);
    quad->upper_right = build_quad(center, up, right, mid, image);
    quad->lower_left = build_quad(left, mid, center, bot, image);
    quad->lower_right = build_quad(center, mid, right, bot, image);

    // recurse the 4 children to keep making more quadrants
    build_tree(quad->upper_left);
    build_tree(quad->upper_right);
    build_tree(quad->lower_left);
    build_tree(quad->lower_right);
}

bool Image::has_kids(quadrant* quad) {
    if(quad->upper_left != NULL) {
        return true;
    }

    if(quad->upper_right != NULL) {
        return true;
    }

    if(quad->lower_left != NULL) {
        return true;
    }

    if(quad->lower_right != NULL) {
        return true;
    }

    return false;
    
}

void Image::build_targ_list(quadrant* quad) {
    if(quad == NULL) {
        return;
    }
    else if((quad->max >= dimmest_max) && (!has_kids(quad))) {
        targets.push_back(quad);
    }

    build_targ_list(quad->upper_left);
    build_targ_list(quad->upper_right);
    build_targ_list(quad->lower_left);
    build_targ_list(quad->lower_right);
}

bool Image::is_neighbor(quadrant* q1, quadrant* q2) {
    if(
        (q1->x_min <= q2->x_max) &&
        (q1->x_max >= q2->x_min) &&
        (q1->y_min <= q2->y_max) &&
        (q1->y_max >= q2->y_min)
    ) {
        return true;
    }   
    return false;
}

void Image::compare_targ_nodes(std::queue<quadrant*>& comp) {
    // check if targets only has a single item, if so add it to the
    // completed queue and clear the targets vector
    if(targets.empty()) {
        cerr << "No possible targets were identifies" << endl;
        return;
    }
    
    if(targets.size() == 1) {
        comp.push(targets[0]);
        targets.pop_back();
        return;
    }

    // get the last item in the targets vector
    quadrant* quad = targets.back();
    targets.pop_back();

    for(long unsigned int i = 0; i < targets.size(); ++i) {
        //check if quadrants are neighbors
        if(is_neighbor(quad, targets[i])) {
            // combine if they are and readd to the vector
            quadrant* temp = build_quad(
                std::min(quad->x_min, targets[i]->x_min),
                std::min(quad->y_min, targets[i]->y_min),
                std::max(quad->x_max, targets[i]->x_max),
                std::max(quad->y_max, targets[i]->y_max),
                image
            );

            // remove the found neighbor from the list now that its merged
            targets.erase(targets.begin() + i);

            // add the merged quadrant back to the vector to check for more neighbors
            targets.push_back(temp);

            // add merged nodes to a vector for access later for deletion
            merged_nodes.push_back(temp);

            compare_targ_nodes(comp);

            return;
        }
    }

    // if no neighbor was found, add it to the completed queue
    comp.push(quad);

    // recurse again (until targets only has a single item left)
    compare_targ_nodes(comp);
}

void Image::refine_targ_list() {
    std::queue<quadrant*> comp;

    compare_targ_nodes(comp);

    while(!comp.empty()) {
        targets.push_back(comp.front());
        comp.pop();
    }
}

void Image::recursive_delete(quadrant* quad) {
    if(quad->upper_left != NULL) {
        recursive_delete(quad->upper_left);
    }

    if(quad->upper_right != NULL) {
        recursive_delete(quad->upper_right);
    }

    if(quad->lower_left != NULL) {
        recursive_delete(quad->lower_left);
    }

    if(quad->lower_right != NULL) {
        recursive_delete(quad->lower_right);
    }

    delete quad;
}

Image::Image(
    cv::Mat img, 
    int smallest_quad, 
    double largest_range, 
    double dim_max
) {
    // define smallest possible node dimension (width or height)
    min_quad_size = smallest_quad;

    // define the maximum relative brightness pixels are allowed to have within a quadrant
    max_range = largest_range;

    // copy opencv image object
    image = img;

    // define the dimmest local maximum value
    dimmest_max = dim_max;

    // define root node (entire image)
    root = build_quad(0, 0, image.cols, image.rows, image);

    // flesh out the rest of the tree
    build_tree(root);

    // determine potential targets
    build_targ_list(root);

    // clean up the potential targets
    refine_targ_list();
}

void Image::print_target_coords() {
    cout << "No." << "\t" << "X" << "\t" << "Y" << "\t" << "Max" << endl;
    for(long unsigned int i = 0; i < targets.size(); ++i) {
        cout << i + 1 << "\t";
        cout << (targets[i]->x_max + targets[i]->x_min) / 2.0 << "\t";
        cout << (targets[i]->y_max + targets[i]->y_min) / 2.0 << "\t";
        cout << targets[i]->max << endl;
    }
    // for(long unsigned int i = 0; i < targets.size(); ++i) {
    //     cout << i + 1 << "\t";
    //     cout << targets[i]->x_min << "\t";
    //     cout << targets[i]->x_max << "\t";
    //     cout << targets[i]->y_min << "\t";
    //     cout << targets[i]->y_max << endl;
    // }
}