#ifndef ICE_HH
#define ICE_HH

#include <vector>
#include "window.hh"

class Ice {
 private:
    int left_, right_, top_, bottom_;

	static const std::vector<std::vector<int>> ice_texture_;

 public:
    Ice() : left_(0), right_(0), top_(0), bottom_(0) {}

    Ice(const Ice& other)
        : left_(other.left_), right_(other.right_), top_(other.top_), bottom_(other.bottom_) {}

    Ice(int left, int right, int top, int bottom)
        : left_(left), right_(right), top_(top), bottom_(bottom) {}

    /**
     * @brief metode per pintar el ice
     */
    void paint(pro2::Window& window) const;


    /**
     * @brief Funció per comprovar collisions amb el ice
     */
    bool has_crossed_floor_downwards(pro2::Pt plast, pro2::Pt pcurr) const;
    bool is_pt_inside(pro2::Pt pt) const;

    int top() const {
        return top_;
    }

    pro2::Rect get_rect() const {
        return {left_, top_, right_, bottom_};
    }
};

#endif
