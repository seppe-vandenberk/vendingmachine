#include "Keypad.h"

#include <QGridLayout>
#include <QPushButton>

Keypad::Keypad(int rijen, int kolommen, QWidget *parent)
    : QWidget(parent)
{
    auto *grid = new QGridLayout(this);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(4);

    int positie = 0;
    const auto plaats = [this, grid, &positie](const QString &tekst) {
        auto *toets = new QPushButton(tekst, this);
        toets->setCursor(Qt::PointingHandCursor);
        grid->addWidget(toets, positie / kToetsenPerRij, positie % kToetsenPerRij);
        ++positie;
        return toets;
    };

    for (int rij = 0; rij < rijen; ++rij) {
        const QChar letter(u'A' + rij);
        connect(plaats(QString(letter)), &QPushButton::clicked, this,
                [this, letter] { drukLetter(letter); });
    }
    for (int kolom = 1; kolom <= kolommen; ++kolom) {
        connect(plaats(QString::number(kolom)), &QPushButton::clicked, this,
                [this, kolom] { drukCijfer(kolom); });
    }
    // "Wis" en niet "C": dat zou botsen met rij C.
    connect(plaats(tr("Wis")), &QPushButton::clicked, this, &Keypad::wis);
    connect(plaats(tr("OK")), &QPushButton::clicked, this, &Keypad::bevestig);
}

void Keypad::wis()
{
    m_invoer.clear();
    emit gewist();
}

void Keypad::drukLetter(QChar letter)
{
    m_invoer = QString(letter); // een nieuwe letter begint een nieuwe code
    emit invoerGewijzigd(m_invoer);
}

void Keypad::drukCijfer(int cijfer)
{
    if (m_invoer.size() != 1)
        return; // eerst een letter, en maar één cijfer
    m_invoer += QString::number(cijfer);
    emit invoerGewijzigd(m_invoer);
}

void Keypad::bevestig()
{
    const QString code = m_invoer;
    m_invoer.clear();
    emit codeBevestigd(code);
}
