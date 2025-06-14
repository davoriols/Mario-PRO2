#include "end.hh"
#include "utils.hh"
#include "window.hh"

using namespace std;
using namespace pro2;

const int _ = -1;
const int b = pro2::black;
const int w = pro2::white;
const int r = 0xc84d0b;

// clang-format off
const vector<vector<int>> End::castle_ = {
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, w, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b, w, w, w, w, w, w, w, w, w, b, b, b, b, b, b, b, w, w, w, w, w, w, w, w, w, b, b, b, b, b, b, b, w, w, w, w, w, w, w, w, w, b, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _,},
{w, w, w, w, _, _, _, _, _, _, _, _, w, w, w, w, w, w, w, w, r, r, r, b, r, r, r, w, w, w, w, w, w, w, w, w, r, r, r, b, r, r, r, w, w, w, w, w, w, w, w, w, r, r, r, b, r, r, r, w, w, w, w, w, w, w, w, w, _, _, _, _, _, _, _, w, w, w, w, w,},
{r, r, r, w, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, w, r, r, r, b, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, b, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, b, r, r, r, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r,},
{r, r, r, w, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, w, r, r, r, b, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, b, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, b, r, r, r, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r,},
{r, r, r, w, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, w, b, b, b, b, b, b, b, w, r, r, r, r, r, r, r, w, b, b, b, b, b, b, b, w, r, r, r, r, r, r, r, w, b, b, b, b, b, b, b, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r,},
{r, r, r, w, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r,},
{r, r, r, w, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r,},
{r, r, r, w, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, r, r, r, r, r, r, r, w, _, _, _, _, _, _, _, w, r, r, r, r,},
{b, b, b, w, w, w, w, w, w, w, w, w, b, b, b, b, b, b, b, w, w, w, w, w, w, w, w, w, b, b, b, b, b, b, b, w, w, w, w, w, w, w, w, w, b, b, b, b, b, b, b, w, w, w, w, w, w, w, w, w, b, b, b, b, b, b, b, w, w, w, w, w, w, w, w, w, b, b, b, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, b, b, b, b, b, b, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, b, b, b, b, b, b, b, b, b, b, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, b, b, b, b, b, b, b, b, b, b, b, b, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r, r, r, r, b, r, r, r, r,},
{b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b, b,},
};

// Acció per pintar la feather en la pantalla
void End::paint(pro2::Window& window) const {
    const Pt top_left = {get_rect().left, get_rect().top};
    if (not collected_) {
        paint_sprite(window, top_left, castle_, false);
    }
}
