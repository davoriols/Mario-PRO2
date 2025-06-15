#ifndef COIN_HH
#define COIN_HH

#include <vector>
#include "window.hh"

/**
 * @class Coin
 *
 * La clase 'Coin' es dedica a generar monedes. Implementa un contador per les monedes totals, i
 * la capacitat d'osicil·lar com a animació.
 */
class Coin {
 private:
    pro2::Pt pos_;

    /**
     * @brief variabla que guarda si la moneda ha sigut recollida
     */
    bool collected_ = false;

    /**
     * @brief Dades necessaries per guardar la posició de la moneda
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
    Coin(pro2::Pt pos) : pos_(pos) {}

    /**
     * @brief actualitza la posició de la moneda per que oscil·li
     */
    void oscillar_();

    /**
     * @brief metode per pintar la moneda
     */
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
    void set_collected() {
        collected_ = true;
        coins_total_ +=1;
    }

    /**
     * @brief metode per saber si la moneda ha sigut recollida
     */
    bool is_collected() {
        return collected_;
    }

    /**
     * @brief metode per saber el nombre de monedes que s'han recollit en total
     */
    int coins_total() {
        return coins_total_;
    }

    /**
     * @brief retorna el rectangle que conte la moneda
     * Com totes les monedes tenen el mateix sprite, el rectangle és el següent
     */
    pro2::Rect get_rect() const {
        return {pos_.x - 5, pos_.y - 7, pos_.x + 4, pos_.y + 6};
    }

 private:
    static const std::vector<std::vector<int>> coin_sprite_;

    static int coins_total_;
};


#endif
