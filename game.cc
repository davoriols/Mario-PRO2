#include "game.hh"
#include "coin.hh"
#include "platform.hh"
#include "utils.hh"
using namespace pro2;

Game::Game(int width, int height)
    : mario_({width / 2, 150}, Keys::Up, Keys::Left, Keys::Right),
      platforms_{
          Platform(100, 300, 200, 211),
          Platform(0, 200, 250, 261),
          Platform(250, 400, 150, 161),
      },
      platFinder_(),
      ices_{
          Ice(100, 227, 100, 116)
      },
      iceFinder_(),
      coins_{
          Coin({150, 172}),
          Coin({50, 200}),
      },
      coinFinder_(),
      feathers_{
          Feather({70, 200})
      },
      checkpoints_{
          Checkpoint({width / 2, 200}),
          Checkpoint({50, 200}),
          Checkpoint({500, 200})
      },
      finished_(false) {
    for (int i = 1; i < 90; i++) {
        for (int j = 0; j < 90 ; ++j) {
            platforms_.push_back(Platform(250 + i * 200, 400 + i * 200, 150 + 50 *j, 161 + 50*j));
            coins_.push_back(Coin({230 + i * 200, 90 + 50 * j}));
            coins_.push_back(Coin({230 + i * 200 + 100, 87 + 50 * j}));
        }
    }

    // Afegim cada plataforma a un Finder de plataformes:
    for (Platform& plat : platforms_) {
        platFinder_.add(&plat);
    }

    // I cada ice
    for (Ice& ice : ices_) {
        iceFinder_.add(&ice);
    }

    // I cada moneda
    for (Coin& coin : coins_) {
        coinFinder_.add(&coin);
    }

}

void Game::process_keys(pro2::Window& window) {
    if (window.is_key_down(Keys::Escape)) {
        finished_ = true;
        return;
    }

    if (window.was_key_pressed('P')) {
        paused_ = not paused_;
        return;
    }
}

void Game::update_objects(pro2::Window& window) {

    // Pasem només les monedes visibles
    std::set<Coin *> coinVisibles = coinFinder_.query(window.camera_rect());
    // Pasem només les plataformes visibles
    std::set<Platform *> platVisibles = platFinder_.query(window.camera_rect());
    // Pasem només les ices visibles
    std::set<Ice *> iceVisibles = iceFinder_.query(window.camera_rect());

    mario_.update(window, platVisibles, coinVisibles, iceVisibles, feathers_, checkpoints_);

    for (Coin& coin :coins_) {
        coin.oscillar_();
    }
}

void Game::update_camera(pro2::Window& window) {
    const Pt pos = mario_.pos();
    const Pt cam = window.camera_center();

    const int left = cam.x - window.width() / 4;
    const int right = cam.x + window.width() / 4;
    const int top = cam.y - window.height() / 4;
    const int bottom = cam.y + window.height() / 4;

    int dx = 0, dy = 0;
    if (pos.x > right) {
        dx = pos.x - right;
    } else if (pos.x < left) {
        dx = pos.x - left;
    }
    if (pos.y < top) {
        dy = pos.y - top;
    } else if (pos.y > bottom) {
        dy = pos.y - bottom;
    }

    window.move_camera({dx, dy});
}

void Game::update(pro2::Window& window) {
    process_keys(window);

    if (not paused_) {
        update_objects(window);
        update_camera(window);
    }
}

void Game::paint(pro2::Window& window) {
    window.clear(sky_blue);

    // Dibuixem plataformes
    std::set<Platform *> platVisibles = platFinder_.query(window.camera_rect());

    for (auto plat : platVisibles) {
        plat->paint(window);
    }

    // Dibuixem ices
    std::set<Ice *> iceVisibles = iceFinder_.query(window.camera_rect());

    for (auto ice : iceVisibles) {
        ice->paint(window);
    }

    // Dibuixem monedes
    std::set<Coin *> coinVisibles = coinFinder_.query(window.camera_rect());

    for (auto coin : coinVisibles) {
        coin->paint(window);
    }

    // Dibuixem feathers
    for (auto feather : feathers_) {
        feather.paint(window);
    }

    // Dibuixem checkpoints
    for (auto checkpoint : checkpoints_) {
        checkpoint.paint(window);
    }


    mario_.paint(window);

}
