#ifndef CHECKPOINT_HH
#define CHECKPOINT_HH

#include <vector>
#include "window.hh"

/**
 * @class Checkpoint
 *
 * Implementa una mecanica per reapareixer si el mario mor
 */
class Checkpoint {
 private:
    pro2::Pt pos_;

    /**
     * @brief variabla que guarda si el checkpoint ha sigut activat
     */
    bool collected_ = false;

 public:
    Checkpoint(pro2::Pt pos) : pos_(pos) {}

    /**
     * @brief metode per pintar el checkpoint
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief retorna la posició del checkpoint
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief metode per actualitzar l'estat del checkpoint
     */
    void set_collected(bool collected) {
        collected_ = collected;
    }

    /**
     * @brief retorna el rectangle que conte el checkpoint
     */
    pro2::Rect get_rect() const {
        return {pos_.x - 5, pos_.y - 39, pos_.x + 19, pos_.y};
    }

 private:
    static const std::vector<std::vector<std::vector<int>>> sprite_;
};


#endif
