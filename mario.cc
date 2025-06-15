#include "mario.hh"
#include <X11/X.h>
#include "checkpoint.hh"
#include "feather.hh"
#include "final.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

const int _ = -1;
const int r = pro2::red;
const int s = 0xecc49b;
const int b = 0x5e6ddc;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int w = 0x8d573c;
const int o = 0x00f9a931;

// clang-format off
const vector<vector<vector<int>>> Mario::mario_sprite_normal_ = {
    // Sprite del mario en estat base
    {
    {_, _, _, r, r, r, r, r, _, _, _, _},
    {_, _, r, r, r, r, r, r, r, r, r, _},
    {_, _, h, h, h, s, s, h, s, _, _, _},
    {_, h, s, h, s, s, s, h, s, s, s, _},
    {_, h, s, h, h, s, s, s, h, s, s, s},
    {_, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, s, s, s, s, s, s, s, _, _},
    {_, _, r, r, b, r, r, r, _, _, _, _},
    {_, r, r, r, b, r, r, b, r, r, r, _},
    {r, r, r, r, b, b, b, b, r, r, r, r},
    {g, g, r, b, y, b, b, y, b, r, g, g},
    {g, g, g, b, b, b, b, b, b, g, g, g},
    {g, g, b, b, b, b, b, b, b, b, g, g},
    {_, _, b, b, b, _, _, b, b, b, _, _},
    {_, w, w, w, _, _, _, _, w, w, w, _},
    {w, w, w, w, _, _, _, _, w, w, w, w},
    },
    // Sprite quan salta
    {
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, g, g, g},
    {_, _, _, _, _, _, r, r, r, r, r, r, _, _, g, g, g},
    {_, _, _, _, _, r, r, r, r, r, r, r, r, r, r, g, g},
    {_, _, _, _, _, h, h, h, h, s, s, h, s, _, r, r, r},
    {_, _, _, _, h, s, s, h, s, s, s, h, s, s, s, r, r},
    {_, _, _, _, h, s, s, h, h, s, s, s, h, s, s, s, r},
    {_, _, _, _, h, h, s, s, s, s, s, h, h, h, h, h, _},
    {_, _, _, _, _, _, s, s, s, s, s, s, s, s, h, _, _},
    {_, _, r, r, r, r, r, b, r, r, r, b, _, _, _, _, _},
    {_, r, r, r, r, r, r, r, b, r, r, r, b, _, _, _, w},
    {g, g, r, r, r, r, r, r, b, b, b, b, b, _, _, _, w},
    {g, g, g, _, _, b, r, b, b, b, y, b, y, b, w, w, w},
    {_, g, _, w, _, b, b, b, b, b, b, b, b, b, w, w, w},
    {_, _, w, w, w, b, b, b, b, b, b, b, b, b, w, w, w},
    {_, w, w, w, b, b, b, b, b, b, b, _, _, _, _, _, _},
    {_, w, _, _, b, b, b, b, _, _, _, _, _, _, _, _, _},
    },
    // Sprite per quan aconsegueix una feather
    {
    {_, _, _, _, _, _, _, r, r, r, r, r, _, _, _, _},
    {_, _, _, _, _, _, r, r, r, r, r, r, r, r, r, _},
    {_, _, _, _, _, _, h, h, h, s, s, h, s, _, _, _},
    {_, _, _, _, _, h, s, h, s, s, s, h, s, s, s, _},
    {_, _, _, _, _, h, s, h, h, s, s, s, h, s, s, s},
    {_, _, _, _, _, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, _, _, o, o, s, s, s, s, s, s, s, _, _},
    {_, _, _, _, o, o, r, r, b, r, r, r, _, _, _, _},
    {_, _, _, o, o, r, r, r, b, r, r, b, r, r, r, _},
    {_, _, o, o, r, r, r, r, b, b, b, b, r, r, r, r},
    {_, _, o, o, g, g, r, b, y, b, b, y, b, r, g, g},
    {_, _, o, o, g, g, g, b, b, b, b, b, b, g, g, g},
    {_, _, o, o, g, g, b, b, b, b, b, b, b, b, g, g},
    {_, o, o, o, o, o, b, b, b, _, _, b, b, b, _, _},
    {o, o, o, o, o, w, w, w, _, _, _, _, w, w, w, _},
    {o, _, o, _, w, w, w, w, _, _, _, _, w, w, w, w},
    },
    // Sprite quan salta amb feather
    {
    {_, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, g, g, g},
    {_, _, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, _, _, g, g, g},
    {_, _, _, _, _, _, _, _, _, _, r, r, r, r, r, r, r, r, r, r, g, g},
    {_, _, _, _, _, _, _, _, _, _, h, h, h, h, s, s, h, s, _, r, r, r},
    {_, _, _, _, _, _, _, _, _, h, s, s, h, s, s, s, h, s, s, s, r, r},
    {_, _, _, _, _, _, _, _, _, h, s, s, h, h, s, s, s, h, s, s, s, r},
    {_, _, _, _, _, _, _, _, _, h, h, s, s, s, s, s, h, h, h, h, h, _},
    {_, _, _, _, _, o, o, o, o, o, o, s, s, s, s, s, s, s, s, h, _, _},
    {_, _, _, o, o, o, o, r, r, r, r, r, b, r, r, r, b, _, _, _, _, _},
    {_, _, o, o, o, o, r, r, r, r, r, r, r, b, r, r, r, b, _, _, _, w},
    {_, o, o, o, o, g, g, r, r, r, r, r, r, b, b, b, b, b, _, _, _, w},
    {o, o, o, o, o, g, g, g, o, o, b, r, b, b, b, y, b, y, b, w, w, w},
    {o, o, o, o, o, o, g, o, w, o, b, b, b, b, b, b, b, b, b, w, w, w},
    {_, _, _, _, _, _, _, w, w, w, b, b, b, b, b, b, b, b, b, w, w, w},
    {_, _, _, _, _, _, w, w, w, b, b, b, b, b, b, b, _, _, _, _, _, _},
    {_, _, _, _, _, _, w, _, _, b, b, b, b, _, _, _, _, _, _, _, _, _},
    },
    };

// clang-format on

void Mario::paint(pro2::Window& window) const {
    const Pt top_left = {pos_.x - 6, pos_.y - 15};
    paint_sprite(window, top_left, mario_sprite_normal_[double_jump_*2 + not grounded_], looking_left_);

    // Dibuixem el contador de les vides
    lives_->paint(window);
}

void Mario::apply_physics_() {

    if (grounded_) {
        speed_.y = 0;
        accel_.y = 0;
    }

    // Always falling to check if we aren't grounded
    // If we are, we will return to the same spot

    const int gravity = 1;  // gravity = 1 pixel / frame_time^2
    speed_.y += gravity;

    if (accel_time_ > 0) {
        speed_.y += accel_.y;
        accel_time_--;
    }

    pos_.x += speed_.x;
    pos_.y += speed_.y;
}

void Mario::jump() {
    if (grounded_) {
        accel_.y = -6;
        grounded_ = false;
        accel_time_ = 2;
    }

    // Mirem si estem fent un double jump
    else if (not grounded_ and double_jump_) {
        speed_.y = 0;
        accel_.y = -6;
        grounded_ = false;

        // Eliminem una feather de les que hem agafat i la posem a no collected pq torni a apareixer
        double_jump_feather_->set_collected(false);
        double_jump_ = false;

        accel_time_ = 2;
    }
}

void Mario::update(pro2::Window& window, const set<Platform *> platforms,
                   set<Coin *> coins, set<Ice *> ices, set<Feather *> feathers,
                   vector<Checkpoint>& checkpoints, Final& final) {
    last_pos_ = pos_;
    if (window.was_key_pressed(jump_key_)) {
        jump();
    }

    // Velocitat horitzontal

    // Si està en gel apliquem una velocitat constant
    if (iced_) speed_.x = looking_left_*(-1)* 4 + (not looking_left_)* 4;
    else speed_.x = 0;

    if (window.is_key_down(left_key_)) {
        speed_.x = -4;
    } else if (window.is_key_down(right_key_)) {
        speed_.x = 4;
    }
    if (speed_.x != 0) {
        looking_left_ = speed_.x < 0;
    }


    // Mirem si hem caigut del escenari i eliminem una vida
    if (pos_.y > 1000) {
        respawn(window);
    }

    // Apply acceleration and speed
    apply_physics_();

    // Check position
    set_grounded(false);

    // Mirem colisions amb plataformes
    for (auto platform : platforms) {
        if (platform->has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            iced_ = false;
            set_y(platform->top());
        }
    }

    // Mirem colisions amb ice
    for (auto ice : ices) {
        if (ice->has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            iced_ = true;
            set_y(ice->top());
        }
    }

   // Mirem collisions amb monedes
    for (auto coin : coins) {
        if (interseccio_rectangles(coin->get_rect(), get_rect())) {
            if (not coin->is_collected()) {
                coin->set_collected();
            }
        }
    }

    // Mirem colisions amb feathers
    for (auto feather : feathers) {
        if (interseccio_rectangles(feather->get_rect(), get_rect())) {
            // Si agafem una feather desactivem la anterior i activem la nova
            if (double_jump_feather_!= NULL) double_jump_feather_->set_collected(false);
            feather->set_collected(true);
            double_jump_ = true;
            double_jump_feather_ = feather;
        }
    }

    // Mirem colisions amb checkpoints
    for (Checkpoint& checkpoint : checkpoints) {
        if (interseccio_rectangles(checkpoint.get_rect(), get_rect())) {
            // si fem un checkpoint, desactivem l'anterior i activem el nou
            if (currentcheckpoint_ != NULL) currentcheckpoint_->set_collected(false);
            checkpoint.set_collected(true);
            currentcheckpoint_ = &checkpoint;
        }
    }
}

// Funcio per respawnear el mario
void Mario::respawn(pro2::Window& window) {

    lives_->eliminar_vides();
    // Si no queden vides tornem al spawn original
    // Si tampoc hem tocat cap checkpoint tornem a spawn tot i que per el diseny del nivell no hauria de passar
    if (lives_->lives_left() == 0 or currentcheckpoint_ == NULL) {
        pos_.x = spawn_.x;
        pos_.y = spawn_.y;
    }
    else {
        pos_.x = currentcheckpoint_->pos().x;
        pos_.y = currentcheckpoint_->pos().y - 10;
    }

    speed_.y = 0;
    accel_.y = 0;
    window.set_camera_topleft({pos_.x - window.width() / 2, pos_.y - window.height() / 2});

    // eliminem double jump
    double_jump_ = false;
    if (double_jump_feather_ != NULL) double_jump_feather_->set_collected(false);
}


// Funcio per executar la animacio final del nivell
void Mario::acabar(const set<Platform *> platforms, Final& final, pro2::Window& window) {

    // Baixem la bandera fins tocar el terra

    // Mirem colisions amb plataformes
    for (auto platform : platforms) {
        if (platform->has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            iced_ = false;
            set_y(platform->top());
        }
    }


    if (not grounded_) {
        pos_.y += 2;
    }
    // Quan arribem el terra, movem el mario fins l'entrada del castell
    else if (pos_.x < final.get_rect_flag().left + 144) {
        pos_.x += 2*grounded_;

        // Movem la camara pq el mario estigui ben colocat
        window.move_camera({4, 0});
    }
    // Posem la escena final amb el missatge i peach
    else {
        final.set_endscreen();
    }

}
