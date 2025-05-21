#include "game.hh"
#include "coin.hh"
#include "utils.hh"
using namespace pro2;

Game::Game(int width, int height)
    : mario_({width / 2, 150}, Keys::Up, Keys::Left, Keys::Right),
      mario2_({width / 2 + 30, 150}, 'W', 'A', 'D'),
      platforms_{
          Platform(100, 300, 200, 211),
          Platform(0, 200, 250, 261),
          Platform(250, 400, 150, 161),
      },
      platFinder_(),
      coins_{
          Coin({150, 172}),
          Coin({50, 200}),
      },
      coinFinder_(),
      finished_(false) {
    for (int i = 1; i < 90; i++) {
        for (int j = 0; j < 90 ; ++j) {
            platforms_.push_back(Platform(250 + i * 200, 400 + i * 200, 150 + 50 *j, 161 + 50*j));
            coins_.push_back(Coin({230 + i * 200, 90 + 50 * j}));
            coins_.push_back(Coin({230 + i * 200 + 100, 87 + 14 * j}));
        }
    }

    // Afegim cada plataforma a un Finder de plataformes:
    for (Platform& plat : platforms_) {
        platFinder_.add(&plat);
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
    mario_.update(window, platforms_, coins_);
    mario2_.update(window, platforms_, coins_);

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

    // Codi per centrar càmera (exercici 0.4), ho trec pq molesta
    // dx = pos.x - window.camera_center().x;
    // dy = pos.y - window.camera_center().y;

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

    std::set<const Platform *> platVisibles = platFinder_.query(window.camera_rect());

    for (auto plat : platVisibles) {
        plat->paint(window);
    }

    std::set<const Coin *> coinVisibles = coinFinder_.query(window.camera_rect());

    for (auto coin : coinVisibles) {
        coin->paint(window);
    }

    // for (const Coin& c : coins_) {
    //     c.paint(window);
    // }

    mario_.paint(window);
    mario2_.paint(window);


    // Pintem un marc
    paint_hline(window, window.camera_rect().left, window.camera_rect().right, window.camera_rect().top);
    paint_hline(window, window.camera_rect().left, window.camera_rect().right, window.camera_rect().bottom - 1);

    paint_vline(window, window.camera_rect().left, window.camera_rect().top, window.camera_rect().bottom);
    paint_vline(window, window.camera_rect().right - 1, window.camera_rect().top, window.camera_rect().bottom);

    // Podem obtenir les monedes recol·lectades tant de cada jugador com en total
    // std::cout << "monedes mario1 " << mario_.coins_collected() << std::endl;
    // std::cout << "monedes mario2 " << mario2_.coins_collected() << std::endl;
    // std::cout << "monedes total " << coins_[0].coins_total() << std::endl;
}
