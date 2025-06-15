#include "ice.hh"
#include "window.hh"
using namespace std;

using pro2::Color;

const int b = pro2::black;
const int w = pro2::white;
const int a = 0x0049f6fc;
const int _ = -1;

// clang-format off

// sprite per el tile de gel
const vector<vector<int>> Ice::ice_texture_ = {
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
    {b, b, a, a, a, a, w, a, w, w, w, a, w, w, b, b},
    {b, a, a, w, w, w, w, w, w, a, w, w, w, w, a, b},
    {b, a, w, w, a, a, w, w, a, w, w, w, w, a, a, b},
    {b, a, w, a, a, w, w, a, w, w, w, w, a, a, a, b},
    {b, a, w, a, w, w, a, w, w, w, w, a, a, a, a, b},
    {b, w, w, w, a, a, w, w, w, w, a, a, a, b, w, b},
    {b, a, w, a, a, w, w, w, w, a, a, a, a, a, w, b},
    {b, w, w, w, w, w, w, w, a, a, a, a, w, a, a, b},
    {b, w, w, w, w, w, w, a, a, a, a, w, w, b, a, b},
    {b, a, w, w, w, w, a, a, a, a, w, w, a, b, a, b},
    {b, w, w, w, w, a, a, a, a, w, w, a, a, b, a, b},
    {b, w, w, w, a, a, a, a, w, w, a, a, b, b, a, b},
    {b, w, w, a, b, b, a, a, b, b, b, b, b, a, a, b},
    {b, b, a, a, a, a, w, w, a, a, a, a, a, a, b, b},
    {_, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _},
};
// clang-format on

// Acció per pintar el gel en la pantalla
void Ice::paint(pro2::Window& window) const {
    const int xsz = ice_texture_.size();
    const int ysz = ice_texture_[0].size();
    for (int i = top_ + 1; i <= bottom_; i++) {
        for (int j = left_; j <= right_; j++) {
            if (ice_texture_[(i - top_ - 1) % xsz][(j - left_) % ysz] >= 0) {
                window.set_pixel({j, i}, ice_texture_[(i - top_ - 1) % xsz][(j - left_) % ysz]);
            }
        }
    }
}

// Funcions per comprovar collisions amb el gel
bool Ice::has_crossed_floor_downwards(pro2::Pt plast, pro2::Pt pcurr) const {
    return (left_ <= plast.x && plast.x <= right_) && (left_ <= pcurr.x && pcurr.x <= right_) &&
           (plast.y <= top_ && pcurr.y >= top_);
}

bool Ice::is_pt_inside(pro2::Pt pt) const {
	return left_ <= pt.x && pt.x <= right_ && top_ <= pt.y && pt.y <= bottom_;
}
