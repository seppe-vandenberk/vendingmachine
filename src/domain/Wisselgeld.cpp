#include "Wisselgeld.h"

#include <algorithm>
#include <stdexcept>

std::optional<std::vector<int>> Wisselgeld::bereken(int bedragCent,
                                                    const std::map<int, int> &beschikbaar) const
{
    if (bedragCent < 0) {
        throw std::invalid_argument("Wisselgeld: bedrag mag niet negatief zijn");
    }

    Soorten soorten;
    for (auto it = beschikbaar.rbegin(); it != beschikbaar.rend(); ++it) {
        if (it->first > 0 && it->second > 0) {
            soorten.emplace_back(it->first, it->second);
        }
    }

    std::vector<int> huidig;
    std::optional<std::vector<int>> beste;
    zoek(soorten, 0, bedragCent, huidig, beste);
    return beste;
}

void Wisselgeld::zoek(const Soorten &soorten,
                      std::size_t index,
                      int restCent,
                      std::vector<int> &huidig,
                      std::optional<std::vector<int>> &beste) const
{
    if (restCent == 0) {
        if (!beste || huidig.size() < beste->size()) {
            beste = huidig;
        }
        return;
    }
    if (index == soorten.size()) {
        return;
    }
    // Er is nog minstens één munt nodig: kan dit nog beter worden dan de beste?
    if (beste && huidig.size() + 1 >= beste->size()) {
        return;
    }

    const auto [coupure, aantal] = soorten[index];
    const int maxStuks = std::min(aantal, restCent / coupure);

    for (int stuks = maxStuks; stuks >= 0; --stuks) {
        huidig.insert(huidig.end(), stuks, coupure);
        zoek(soorten, index + 1, restCent - stuks * coupure, huidig, beste);
        huidig.resize(huidig.size() - stuks);
    }
}
