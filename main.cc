#include <vector>
#include "game.hh"
#include "window.hh"

using namespace std;

const int WIDTH = 480, HEIGHT = 320;
const int ZOOM = 2;
const int FPS = 48;

int main() {
    pro2::Window window("Mario Pro 2", WIDTH, HEIGHT, ZOOM);
    window.set_fps(FPS);

    // He afegit spawn temporalment, ho haig de treure
    // pro2::Pt spawn = {3200, 200};
    pro2::Pt spawn = {80, 150};
    window.set_camera_topleft({spawn.x - WIDTH / 2, spawn.y - HEIGHT / 2});
    // Aixo entre mig sha de treure
    Game game(WIDTH, HEIGHT, spawn);


    while (window.next_frame() && !game.is_finished()) {
        game.update(window);
        game.paint(window);
    }
}
