#ifndef MARIO_HH
#define MARIO_HH

#include <X11/X.h>
#include <vector>
#include <set>
#include "platform.hh"
#include "window.hh"
#include "coin.hh"
#include "feather.hh"
#include "checkpoint.hh"
#include "lives.hh"
#include "ice.hh"
#include "final.hh"

class Mario {
 private:
    pro2::Pt pos_, last_pos_;
    pro2::Pt spawn_;
    pro2::Pt speed_ = {0, 0};
    pro2::Pt accel_ = {0, 0};
    int      accel_time_ = 0;

    /**
     * @brief tecles per moure el mario
     */
    int jump_key_;
    int left_key_;
    int right_key_;

    bool grounded_ = false;
	bool looking_left_ = false;

	/**
     * @brief Variables per fer un doublejump
     */
	bool double_jump_ = false;
	Feather* double_jump_feather_ = NULL;

	/**
     * @brief Variables per fer un doublejump
     */
    Checkpoint* currentcheckpoint_ = NULL;

    /**
        * @brief Comptador per les vides
        */
    Lives* lives_ = new Lives(5);

    /**
        * @brief Variables per les plataformes de gel
        */
    bool iced_ = false;

	void apply_physics_();

 public:
    Mario(pro2::Pt pos, int jump_key, int left_key, int right_key)
    : pos_(pos),
      spawn_(pos),
      last_pos_(pos),
      jump_key_(jump_key),
      left_key_(left_key),
      right_key_(right_key)
      {
          currentcheckpoint_ = NULL;
      }

    /**
     * @brief metode per pintar el mario
     */
    void paint(pro2::Window& window) const;

    pro2::Pt pos() const {
        return pos_;
    }

    void set_y(int y) {
        pos_.y = y;
    }


    /**
     * @brief Funcio per respawnear el mario quan cau del nivell
     */
    void respawn(pro2::Window& window);

    bool is_grounded() const {
        return grounded_;
    }

    void set_grounded(bool grounded) {
        grounded_ = grounded;
        if (grounded_) {
            speed_.y = 0;
        }
    }

    void toggle_grounded() {
        set_grounded(!grounded_);
    }

    /**
     * @brief retorna el rectangle de l'esprite del mario
     */
    pro2::Rect get_rect() const {
        // El mario te la coord y de la seva posició al terra i no al centre
        return {pos_.x - 6, pos_.y - 15, pos_.x + 5, pos_.y};
    }

    void jump();

    void update(pro2::Window& window, const std::set<Platform *> platforms,
        std::set<Coin *> coins, std::set<Ice *> ices, std::set<Feather *> feathers,
        std::vector<Checkpoint>& checkpoints, Final& final);

    /**
     * @brief Funcio per mostrar la animacio al final del nivell
     */
    void acabar(const std::set<Platform *> platforms, Final& final, pro2::Window& window);

 private:
    static const std::vector<std::vector<std::vector<int>>> mario_sprite_normal_;

};

#endif
