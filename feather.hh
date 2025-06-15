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
     * @brief variabla que guarda si el feather ha sigut recollida
     */
    bool collected_ = false;

    /**
     * @brief Dades necessaries per guardar la posició de la feather
     * quan oscil·la.
     *
     * Guardem una coord y decimal per poder assolir acceleracions
     * més baixes que 1. Aquest valor es convertit a enter quan
     * determinem la posició
     *
     */
    int oscil_time_ = 20;
    double oscil_vel_ = 0.3;
    double decimal_position_ = pos_.y;

 public:
    Feather(pro2::Pt pos) : pos_(pos) {}

    /**
     * @brief metode per pintar el feather
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief actualitza la posició del feather per que oscil·li
     */
    void oscillar_();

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
