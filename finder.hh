#ifndef FINDER_HH
#define FINDER_HH

#include <cassert>
#include "geometry.hh"
#include "utils.hh"
#include <set>
#include <map>
#include <vector>

template <class T>

class Finder {
 private:

    std::vector<std::vector<std::set<T *>>> contenidor_;
    std::map<T *, std::set<std::pair<int, int>>> coordenades_;

    int contenidorSize = 20000;
    int cellSize = 2000;


 public:
    Finder() {
        contenidor_.resize(contenidorSize / cellSize, std::vector<std::set<T*>>(contenidorSize / cellSize));
    }

    /**
     * @brief Retorna un set amb els indexos de container_ que intersequen el rectangle
     *
     * @param rect El rectangle del qual busquem la intersecció
     *
     * @returns un set amb els indexos de container_ que intersequen el rectangle
     */
    std::set<std::pair<int, int>> interseccioCelles (pro2::Rect r) const {

        std::set<std::pair<int, int>> celles;

        // trobem les celles que interseca el rectangle
        std::pair<int, int> intervali = {r.top / cellSize, r.bottom / cellSize};
        std::pair<int, int> intervalj = {r.left / cellSize, r.right / cellSize};

        for (int i = intervali.first; i <= intervali.second; ++i) {
            for (int j = intervalj.first; j <= intervalj.second; ++j) {

                celles.insert({i, j});

            }
        }

        return celles;
    }

    /**
     * @brief Afageix elements al finder
     */
    void add(T *t){
        // per cada cella on interseca t afegim t a aquella cella i guardem la coordenada
        std::set<std::pair<int, int>> coords = interseccioCelles(t->get_rect());

        for (auto coord : coords) {
            contenidor_[coord.first][coord.second].insert(t);
            coordenades_[t].insert({coord.first, coord.second});
        }
    }

    /**
     * @brief Actualitza elements al finder
     */
    void update(T *t) {
        remove(t);
        add(t);
    }

    /**
     * @brief Elimina elements al finder
     */
    void remove(T *t) {
        // Eliminem t de les celles on estava
        auto it = coordenades_.find(t);
        assert(it != coordenades_.end());

        auto coords = it->second;

        // Eliminem la cada t de cada cella
        for (auto coord : coords) {
            contenidor_[coord.first][coord.second].erase(t);
        }
        // Eliminem les coordenades de t
        coordenades_.erase(it);
    }

    /**
     * @brief Retorna el conjunt d'objectes amb rectangles
     *        total o parcialment dins de `rect`.
     *
     * Si el nombre de rectangles del contenidor és `n`, el
     * cost de l'algorisme ha de ser O(log n).
     *
     * @param rect El rectangle de cerca
     *
     * @returns Un conjunt de punters a objectes que tenen un
     *          rectangle parcial o totalment dins de `rect`
     */
    std::set<T *> query(pro2::Rect qrect) const {
        std::set<T *> visible;

        // obtenim les celles on qrect observa
        std::set<std::pair<int, int>> coords = interseccioCelles(qrect);

        for (auto coord : coords) {

            // Per cada cella que veu qrect, mirem si sobrelapa els elements de la cella
            for (auto it : contenidor_[coord.first][coord.second]) {
                pro2::Rect rect = (it)->get_rect();

                // Condicio que determina si sobrelapa o no
                if (pro2::interseccio_rectangles(rect, qrect)) {

                    visible.insert(it);
                }
            }
        }

        return visible;
    }
};


#endif
