#ifndef LIVES_HH
#define LIVES_HH

#include <vector>
#include "window.hh"

/**
 * @class Lives
 *
 * Afegeix la capacitat de comptar les vides que te el mario
 */
class Lives {
 private:
    /**
     * @brief variabla que guarda les vides amb les que comença el mario
     */
    int lives_inicials_;

    /**
     * @brief variabla que guarda les vides que li queden al mario
     */
    int lives_left_ = lives_inicials_;

 public:
    Lives(int lives) : lives_inicials_(lives) {}

    /**
     * @brief metode per pintar les vides
     */
    void paint(pro2::Window& window);

    /**
     * @brief retorna les vides que queden
     */
    int lives_left() {
        return lives_left_;
    }

    /**
     * @brief mètode per actualitzar l'estat de les vides
     */
    void eliminar_vides() {
        --lives_left_;
    }


 private:
    static const std::vector<std::vector<int>> sprite_;
    static const std::vector<std::vector<int>> game_over_;
    static const std::vector<std::vector<int>> message_;
};


#endif
