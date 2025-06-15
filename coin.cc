#include "coin.hh"
#include "utils.hh"
#include "window.hh"

using namespace std;
using namespace pro2;

const int _ = -1;
const int r = pro2::red;
const int b = pro2::black;
const int y = pro2::yellow;

// clang-format off

// Sprite per la moneda
const vector<vector<int>> Coin::coin_sprite_ = {
    {_, _, y, y, y, y, b, b, _, _},
    {_, y, y, y, y, y, y, b, b, _},
    {_, y, y, r, r, y, y, b, b, _},
    {y, y, r, y, y, r, y, y, b, b},
    {y, y, r, y, y, r, y, y, b, b},
    {y, y, r, y, y, r, y, y, b, b},
    {y, y, r, y, y, r, y, y, b, b},
    {y, y, r, y, y, r, y, y, b, b},
    {y, y, r, y, y, r, y, y, b, b},
    {y, y, r, y, y, r, y, y, b, b},
    {y, y, r, y, y, r, y, y, b, b},
    {_, y, y, r, r, y, y, b, b, _},
    {_, y, y, y, y, y, y, b, b, _},
    {_, _, y, y, y, y, b, b, _, _},
};

int Coin::coins_total_ = 0;

// Acció encarregada de actualitzar la posició de la moneda per que oscil·li
void Coin::oscillar_() {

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

// Acció per pintar la moneda en la pantalla
void Coin::paint(pro2::Window& window) const {
    const Pt top_left = {get_rect().left, get_rect().top};
    if (not collected_) {
        paint_sprite(window, top_left, coin_sprite_, false);
    }
}
