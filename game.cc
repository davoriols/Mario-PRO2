#include "game.hh"
#include "coin.hh"
#include "feather.hh"
#include "platform.hh"
#include "utils.hh"
using namespace pro2;

// guardo temporalment el spawn, que el vaig movent per probar diferents parts del nivell

Game::Game(int width, int height, pro2::Pt spawn)
    : mario_(spawn, Keys::Up, Keys::Left, Keys::Right),
      platforms_{
          // Spawn
          Platform(-100, 200, 250, 1000),
      },
      platFinder_(),
      ices_{
          Ice(100, 227, 100, 116)
      },
      iceFinder_(),
      coins_{},
      coinFinder_(),
      feathers_{
      },
      checkpoints_{
          Checkpoint({80, 250}),
          Checkpoint({50, 200}),
          Checkpoint({500, 200})
      },
      finished_(false) {


    // Plataformes salt simples
    platforms_.push_back(Platform(250, 350, 250, 261));
    platforms_.push_back(Platform(400, 500, 250, 261));
    platforms_.push_back(Platform(550, 650, 250, 261));

    coins_.push_back(Coin({225, 180}));
    coins_.push_back(Coin({375, 180}));
    coins_.push_back(Coin({525, 180}));
    coins_.push_back(Coin({675, 180}));


    // Introducció Feathers
    platforms_.push_back(Platform(700, 1000, 250, 1000));

    platforms_.push_back(Platform(1025, 1125, 300, 311));
    feathers_.push_back(Feather({1075, 280}));

    coins_.push_back(Coin({1065, 125}));
    platforms_.push_back(Platform(1080, 1300, 150, 161));

    checkpoints_.push_back(Checkpoint({1125, 150}));


    // Feather part 2 introducció ice
    feathers_.push_back(Feather({1225, 130}));
    coins_.push_back(Coin({1375, 140}));
    platforms_.push_back(Platform(1450, 1600, 150, 161));

    feathers_.push_back(Feather({1525, 130}));
    coins_.push_back(Coin({1675, 140}));

    ices_.push_back(Ice(1740, 1915, 150, 166));

    for (int i = 0; i <= 10; ++i) coins_.push_back(Coin({1750 + 16*i, 135}));

    platforms_.push_back(Platform(1925, 2100, 275, 286));

    // feather parkour
    checkpoints_.push_back(Checkpoint({1975, 275}));

    for (int i = 1; i < 90; i++) {
        for (int j = 0; j < 90 ; ++j) {
            // platforms_.push_back(Platform(250 + i * 200, 400 + i * 200, 150 + 50 *j, 161 + 50*j));
            // coins_.push_back(Coin({230 + i * 200, 90 + 50 * j}));
            // coins_.push_back(Coin({230 + i * 200 + 100, 87 + 50 * j}));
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

    for (Coin& coin :coins_) coin.oscillar_();

    for (Feather& feather : feathers_) feather.oscillar_();
}

void Game::update_camera(pro2::Window& window) {
    const Pt pos = mario_.pos();
    const Pt cam = window.camera_center();

    const int left = cam.x - window.width() / 4;
    const int right = cam.x + window.width() / 6;
    const int top = cam.y - window.height() / 6;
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
