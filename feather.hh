#ifndef FEATHER_HH
#define FEATHER_HH

#include <vector>
#include "window.hh"

/**
 * @class Feather
 *
 * Afegeix la habilitat de fer un doble salt
 */
class Feather {
 private:
    pro2::Pt pos_;

    /**
     * @brief variabla que guarda si la moneda ha sigut recollida
     */
    bool collected_ = false;

 public:
    Feather(pro2::Pt pos) : pos_(pos) {}

    void paint(pro2::Window& window) const;

    /**
     * @brief retorna la posició del feather
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief mètode per actualitzar l'estat del feather
     */
    void set_collected(bool collected) {
        collected_ = collected;
    }

    /**
     * @brief retorna el rectangle que conte el feather
     */
    pro2::Rect get_rect() const {
        return {pos_.x - 9, pos_.y - 9, pos_.x + 8, pos_.y + 8};
    }

 private:
    static const std::vector<std::vector<int>> sprite_;
};


#endif
