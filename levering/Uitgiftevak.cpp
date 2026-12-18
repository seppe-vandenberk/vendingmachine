#include "Uitgiftevak.h"

Uitgiftevak::Uitgiftevak(QObject *parent)
    : QObject(parent)
{
}

bool Uitgiftevak::plaatsProduct(const QString &vakCode,
                                const QString &productNaam,
                                const QString &detailMelding)
{
    if (m_bevatProduct) {
        return false;
    }

    m_bevatProduct = true;
    m_vakCode = vakCode;
    m_productNaam = productNaam;
    m_detailMelding = detailMelding;

    emit vakStatusGewijzigd(true, productNaam);
    emit volStatusGewijzigd(true);
    return true;
}

QString Uitgiftevak::neemUit()
{
    const QString productNaam = m_productNaam;
    leegVak();
    return productNaam;
}

void Uitgiftevak::leegVak()
{
    if (!m_bevatProduct) {
        return;
    }

    m_bevatProduct = false;
    m_vakCode.clear();
    m_productNaam.clear();
    m_detailMelding.clear();

    emit vakStatusGewijzigd(false, QString());
    emit volStatusGewijzigd(false);
}

bool Uitgiftevak::bevatProduct() const
{
    return m_bevatProduct;
}

QString Uitgiftevak::getProductNaam() const
{
    return m_productNaam;
}

QString Uitgiftevak::getVakCode() const
{
    return m_vakCode;
}

QString Uitgiftevak::getDetailMelding() const
{
    return m_detailMelding;
}
