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

void Coin::paint(pro2::Window& window) const {
    const Pt top_left = {pos_.x - 5, pos_.y - 7};
    if (not collected_) {
        paint_sprite(window, top_left, coin_sprite_, false);
    }
}