#ifndef VAK_H
#define VAK_H

#include <QString>

// Tijdelijke compile- en teststub voor Team B's Vak-contract.
class Vak
{
public:
    virtual ~Vak() = default;
    virtual bool heeftVoorraad() const = 0;
    virtual QString getCode() const = 0;
    virtual QString getProductNaam() const = 0;
    virtual QString neemVolgendProduct() = 0;
};

#endif // VAK_H
