#include "MuziekBediening.h"

#include "AchtergrondSpeler.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>

#include <cmath>

MuziekBediening::MuziekBediening(AchtergrondSpeler &speler, const Deuntje &muziek, QWidget *parent)
    : QWidget(parent)
    , m_speler(speler)
    , m_muziek(muziek)
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    m_aan = new QCheckBox(tr("Achtergrondmuziek"), this);
    layout->addWidget(m_aan);

    m_intensiteit = new QSlider(Qt::Horizontal, this);
    m_intensiteit->setRange(0, 100);
    m_intensiteit->setPageStep(10);
    m_intensiteit->setFixedWidth(120);
    m_intensiteit->setToolTip(tr("Intensiteit van de achtergrondmuziek"));
    layout->addWidget(m_intensiteit);

    m_procent = new QLabel(this);
    m_procent->setMinimumWidth(m_procent->fontMetrics().horizontalAdvance(QStringLiteral("100 %")));
    layout->addWidget(m_procent);

    // Begin bij het volume dat de speler al heeft.
    const int startProcent = static_cast<int>(std::lround(m_speler.getVolume() * 100));
    m_intensiteit->setValue(startProcent);
    toonIntensiteit(startProcent);

    connect(m_aan, &QCheckBox::toggled, this, [this](bool aan) {
        if (aan)
            m_speler.start(m_muziek);
        else
            m_speler.stop();
        m_intensiteit->setEnabled(aan);
    });
    connect(m_intensiteit, &QSlider::valueChanged, this, [this](int procent) {
        m_speler.zetVolume(procent / 100.0);
        toonIntensiteit(procent);
    });
}

void MuziekBediening::zetAan(bool aan)
{
    m_aan->setChecked(aan);
    m_intensiteit->setEnabled(aan); // ook als de toestand niet wijzigt
}

void MuziekBediening::zetIntensiteit(int procent)
{
    m_intensiteit->setValue(procent); // QSlider begrenst tot 0–100
}

bool MuziekBediening::isAan() const
{
    return m_aan->isChecked();
}

int MuziekBediening::getIntensiteit() const
{
    return m_intensiteit->value();
}

void MuziekBediening::toonIntensiteit(int procent)
{
    m_procent->setText(tr("%1 %").arg(procent));
}
