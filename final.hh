#ifndef FINAL_HH
#define FINAL_HH

#include <vector>
#include "window.hh"


/**
 * @class Final
 *
 * Clase encarregada de que es pugui guanyar
 */
class Final {
 private:
    pro2::Pt pos_;

    /**
     * @brief variabla que guarda si hem recollit la flag
     */
    bool collected_ = false;
    bool endscreen_ = false;

 public:
    Final(pro2::Pt pos) : pos_(pos) {}

    /**
     * @brief metode per pintar la flag i el castell
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief retorna la posició de la flag
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief mètode per actualitzar l'estat de la flag
     */
    void set_collected() {
        collected_ = true;
    }

    /**
     * @brief retorna l'estat de collected_
     */
    bool is_collected() {
        return collected_;
    }

    /**
     * @brief mètode per mostrar la pantalla final
     */
    void set_endscreen() {
        endscreen_ = true;
    }

    /**
     * @brief retorna el rectangle que conte el flag
     */
    pro2::Rect get_rect_flag() const {
        return {pos_.x, pos_.y - 167, pos_.x + 16, pos_.y};
    }

 private:
    static const std::vector<std::vector<int>> castle_;
    static const std::vector<std::vector<int>> flag_;
    static const std::vector<std::vector<int>> endmessage_;
    static const std::vector<std::vector<int>> peach_;
};


#endif
