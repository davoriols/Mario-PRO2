#ifndef FEATHER_HH
#define FEATHER_HH

#include <vector>
#include "window.hh"

/**
 * @class Coin
 *
 * La clase 'Coin' es dedica a generar monedes. Implementa un contador per les monedes totals, i
 * la capacitat d'osicil·lar com a animació.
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

    /**
     * @brief actualitza la posició de la moneda per que oscil·li
     */
    void oscillar_();

    void paint(pro2::Window& window) const;

    /**
     * @brief retorna la posició de la moneda
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief mètode per actualitzar l'estat de la moneda
     */
    void set_collected(bool collected) {
        collected_ = collected;
    }

    /**
     * @brief retorna el rectangle que conte la moneda
     * Com totes les monedes tenen el mateix sprite, el rectangle és el següent
     */
    pro2::Rect get_rect() const {
        return {pos_.x - 9, pos_.y - 9, pos_.x + 8, pos_.y + 8};
    }

 private:
    static const std::vector<std::vector<int>> sprite_;
};


#endif
