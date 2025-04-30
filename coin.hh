#ifndef COIN_HH
#define COIN_HH

#include <vector>
#include "window.hh"

class Coin {
 private:
    pro2::Pt pos_;
 
    bool collected_ = false;

 public:
    Coin(pro2::Pt pos) : pos_(pos) {}

    void paint(pro2::Window& window) const;

    pro2::Pt pos() const {
        return pos_;
    }

    void set_collected() {
        collected_ = true;
        coins_total_ +=1;
    }

    bool is_collected() {
        return collected_;
    }

    int coins_total() {
        return coins_total_;
    }

 private:
    static const std::vector<std::vector<int>> coin_sprite_;

    static int coins_total_;
};


#endif