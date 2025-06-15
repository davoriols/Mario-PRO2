#include "lives.hh"
#include "utils.hh"
#include "window.hh"

using namespace std;
using namespace pro2;

const int _ = -1;
const int b = pro2::black;
const int w = pro2::white;
const int y = pro2::yellow;
const int r = pro2::red;

// clang-format off

// Sprite per lives
const vector<vector<int>> Lives::sprite_ = {
    {_, _, b, b, b, _, _, _, b, b, b, _, _},
    {_, b, r, r, r, b, _, b, r, r, r, b, _},
    {b, r, w, w, r, r, b, r, r, r, r, r, b},
    {b, r, w, r, r, r, r, r, r, r, r, r, b},
    {b, r, r, r, r, r, r, r, r, r, r, r, b},
    {b, r, w, r, r, r, r, r, r, r, r, r, b},
    {_, b, r, r, r, r, r, r, r, r, r, b, _},
    {_, _, b, r, r, r, r, r, r, r, b, _, _},
    {_, _, _, b, r, r, r, r, r, b, _, _, _},
    {_, _, _, _, b, r, r, r, b, _, _, _, _},
    {_, _, _, _, _, b, r, b, _, _, _, _, _},
    {_, _, _, _, _, _, b, _, _, _, _, _, _}
};

// Missatge de game over
const vector<vector<int>> Lives::game_over_ = {
    {_, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w},
    {_, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w},
    {w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w},
    {w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w},
    {w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w},
    {w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w},
    {_, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w},
    {_, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
    {_, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, _},
};

// Subtitol de gameover
const vector<vector<int>> Lives::message_ = {
    {w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, _, _, w, w, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, _, _},
    {w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, _, _, w, w, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, _, _},
    {w, w, w, w, _, _, w, w, _, _, w, w, w, w, _, _, w, w, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, _, _, w, w, _, _, _, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, _, _, w, w},
    {w, w, w, w, _, _, w, w, _, _, w, w, w, w, _, _, w, w, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, _, _, w, w, _, _, _, w, w, w, w, _, _, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, _, _, w, w},
    {w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, _, _, _, _, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, w, w, _, _, w, w, w, w, _, _, _, w, w, w, w, _, _, _, _, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, _, _},
    {w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, _, _, _, _, w, w, w, w, _, _, _, _, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, w, w, _, _, w, w, w, w, _, _, _, w, w, w, w, _, _, _, _, w, w, w, w, _, _, _, _, _, _, w, w, w, w, w, w, _, _},
    {w, w, w, w, _, _, _, _, _, _, w, w, w, w, _, _, w, w, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, _, _, w, w, w, w, _, _, _, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, _, _, w, w},
    {w, w, w, w, _, _, _, _, _, _, w, w, w, w, _, _, w, w, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, _, _, w, w, w, w, _, _, _, w, w, w, w, _, _, _, _, w, w, w, w, w, w, w, w, _, _, w, w, w, w, _, _, w, w},
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
};

// Acció per pintar les vides en la pantalla
void Lives::paint(pro2::Window& window) {
    for (int i = 0; i < lives_left_; ++i) {
        const Pt top_left = {window.camera_rect().left + 5 + 18*i, window.camera_rect().top + 5};
        paint_sprite(window, top_left, sprite_, false);
    }

    // Si no queden vides pintem la pantalla de gameover
    if (lives_left_ == 0) {
        paint_rectangle(window, window.camera_rect(), pro2::black);
        const Pt gameover_top_left = {window.camera_center().x - 51, window.camera_center().y - 40};
        paint_sprite(window, gameover_top_left, game_over_, false);

        const Pt message_top_left = {window.camera_center().x - 51, window.camera_center().y + 40};
        paint_sprite(window, message_top_left, message_, false);

        if (window.was_key_pressed(Keys::Return)) {
            lives_left_ = lives_inicials_;
        }
    }
}
