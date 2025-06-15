#ifndef GAME_HH
#define GAME_HH

#include <vector>
#include "feather.hh"
#include "finder.hh"
#include "ice.hh"
#include "mario.hh"
#include "platform.hh"
#include "window.hh"
#include "checkpoint.hh"
#include "coin.hh"
#include "final.hh"

class Game {
    pro2::Pt                 spawn_;
    Mario                    mario_;

    std::vector<Platform>    platforms_;
    Finder<Platform>         platFinder_;

    std::vector<Ice>         ices_;
    Finder<Ice>              iceFinder_;

    std::vector<Coin>        coins_;
    Finder<Coin>             coinFinder_;

    std::vector<Feather>     feathers_;
    Finder<Feather>          feathFinder_;

    Final                    final_;

    std::vector<Checkpoint>  checkpoints_; // Com tindrem pocs checkpoints, no fem finder

    bool finished_;
    bool paused_ = false;

    void process_keys(pro2::Window& window);
    void update_objects(pro2::Window& window);
    void update_camera(pro2::Window& window);

 public:
    Game(int width, int height, pro2::Pt spawn);

    void update(pro2::Window& window);
    void paint(pro2::Window& window);

    bool is_finished() const {
        return finished_;
    }

    /**
     * @brief retorna si el joc esta pausat
     */
    bool is_paused() const {
        return paused_;
    }

 private:
    static constexpr int sky_blue = 0x5c94fc;
};

#endif
