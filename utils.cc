#include "utils.hh"
#include "geometry.hh"
#include "geometry.hh"
#include "window.hh"
using namespace std;

namespace pro2 {

void paint_hline(pro2::Window& window, int xini, int xfin, int y, Color color) {
    for (int x = xini; x <= xfin; x++) {
        window.set_pixel({x, y}, color);
    }
}

void paint_vline(pro2::Window& window, int x, int yini, int yfin, Color color) {
    for (int y = yini; y <= yfin; y++) {
        window.set_pixel({x, y}, color);
    }
}

void paint_sprite(pro2::Window&              window,
                  pro2::Pt                   orig,
                  const vector<vector<int>>& sprite,
                  bool                       mirror) {
    for (int i = 0; i < sprite.size(); i++) {
        const vector<int>& line = sprite[i];
        for (int j = 0; j < line.size(); j++) {
            const int _j = mirror ? line.size() - j - 1 : j;
            if (line[_j] >= 0) {
                window.set_pixel({orig.x + j, orig.y + i}, line[_j]);
            }
        }
    }
}

void paint_rectangle(pro2::Window&                     window,
                     pro2::Rect                        rect,
                     pro2::Color                       color) {

    for (int x = rect.left; x <= rect.right; ++x) {
        for (int y = rect.top; y <= rect.bottom; ++y) {
            window.set_pixel({x, y}, color);
        }
    }
}

bool interseccio_rectangles(pro2::Rect r1, pro2::Rect r2) {
    return (not (r1.left > r2.right or r1.right < r2.left or r1.top > r2.bottom or r1.bottom < r2.top));
}

}  // namespace pro2
