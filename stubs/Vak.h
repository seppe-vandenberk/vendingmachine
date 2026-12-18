#ifndef VAK_H
#define VAK_H

#include <queue>
#include <stdexcept>
#include <string>
#include <utility>

// Tijdelijke stub voor Vak (Team B) in zuiver C++ (AGENTS.md 2.7),
// zodat Team C (Productlevering) zelfstandig kan bouwen en testen
// totdat de echte FIFO-Vak-klasse van Team B wordt toegevoegd.
class Vak
{
public:
    Vak(std::string code = {}, std::string productNaam = {})
        : m_code(std::move(code))
        , m_productNaam(std::move(productNaam))
    {
    }

    const std::string &getCode() const { return m_code; }
    const std::string &getProductNaam() const { return m_productNaam; }
    bool heeftVoorraad() const { return !m_voorraad.empty(); }
    int voorraadAantal() const { return static_cast<int>(m_voorraad.size()); }

    void voegProductToe(const std::string &productNaam)
    {
        if (productNaam.empty()) {
            throw std::invalid_argument("Vak: productnaam mag niet leeg zijn");
        }
        if (m_productNaam.empty()) {
            m_productNaam = productNaam;
        }
        m_voorraad.push(productNaam);
    }

    std::string neemVolgendProduct()
    {
        if (m_voorraad.empty()) {
            return {};
        }
        std::string volgend = std::move(m_voorraad.front());
        m_voorraad.pop();
        return volgend;
    }

private:
    std::string m_code;
    std::string m_productNaam;
    std::queue<std::string> m_voorraad;
};

#endif // VAK_H
