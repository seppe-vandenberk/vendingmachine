#ifndef WISSELGELD_H
#define WISSELGELD_H

#include <cstddef>
#include <map>
#include <optional>
#include <utility>
#include <vector>

// Team A – UC04: berekent met welke munten een bedrag teruggegeven kan worden,
// rekening houdend met hoeveel munten er nog in elk buisje zitten.
//
// Greedy (grootste munt eerst) faalt bij beperkte buisjes: 60c met 1×50c en
// 3×20c geeft geen oplossing, terwijl 3×20c wel werkt. Daarom backtracking,
// die de oplossing met het minste aantal munten zoekt.
class Wisselgeld
{
public:
    // beschikbaar: coupure in cent → aantal stuks.
    // Geeft de munten terug (groot naar klein), of std::nullopt als het niet kan.
    std::optional<std::vector<int>> bereken(int bedragCent,
                                            const std::map<int, int> &beschikbaar) const;

private:
    using Soorten = std::vector<std::pair<int, int>>; // (coupure, aantal), groot → klein

    void zoek(const Soorten &soorten,
              std::size_t index,
              int restCent,
              std::vector<int> &huidig,
              std::optional<std::vector<int>> &beste) const;
};

#endif // WISSELGELD_H
