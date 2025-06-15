#include "feather.hh"
#include "utils.hh"
#include "window.hh"

using namespace std;
using namespace pro2;

const int _ = -1;
const int b = pro2::black;
const int w = pro2::white;
const int o = 0x00f9a931;
const int y = pro2::yellow;
const int r = pro2::red;

// clang-format off

// Sprite del feather
const vector<vector<int>> Feather::sprite_ = {
    {_, b, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _},
    {b, b, b, o, o, b, b, _, _, _, _, _, _, _, _, _, _},
    {b, b, o, o, o, w, o, b, _, _, _, _, _, _, _, _, _},
    {b, o, o, o, o, w, o, w, b, _, _, _, _, _, _, _, _},
    {b, o, o, o, o, w, o, w, w, b, _, _, _, _, _, _, _},
    {_, b, w, w, w, w, o, w, w, w, b, _, _, _, _, _, _},
    {_, b, o, o, o, o, o, w, w, w, w, b, _, _, _, _, _},
    {_, _, b, w, w, w, w, o, w, w, w, w, b, _, _, _, _},
    {_, _, _, b, w, w, w, w, o, w, w, w, b, _, _, _, _},
    {_, _, _, _, b, w, w, w, w, o, w, w, w, b, _, _, _},
    {_, _, _, _, _, b, w, w, w, w, o, w, w, b, _, _, _},
    {_, _, _, _, _, _, b, w, w, w, w, o, w, b, _, _, _},
    {_, _, _, _, _, _, _, b, b, w, w, w, o, b, _, _, _},
    {_, _, _, _, _, _, _, _, _, b, b, b, b, o, b, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, b, o, b, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, b, b, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, b},
};

// Acció encarregada de actualitzar la posició del feather per que oscil·li
void Feather::oscillar_() {

    if (oscil_time_ > 0) {
        decimal_position_ += oscil_vel_;
        pos_.y = int(decimal_position_);
        oscil_time_--;
    }

    if (oscil_time_ <= 0) {
        oscil_vel_ *= -1;
        oscil_time_ = 20;
    }
}
// Acció per pintar la feather en la pantalla
void Feather::paint(pro2::Window& window) const {
    const Pt top_left = {get_rect().left, get_rect().top};
    if (not collected_) {
        paint_sprite(window, top_left, sprite_, false);
    }
}
