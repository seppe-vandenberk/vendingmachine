#include "QtAchtergrondSpeler.h"

#include "Deuntje.h"

#include <QAudioSink>
#include <QMediaDevices>
#include <QtDebug>

#include <algorithm>
#include <cstdint>
#include <stdexcept>

QtAchtergrondSpeler::QtAchtergrondSpeler(double volume, QObject *parent)
    : QObject(parent)
    , m_volume(volume)
{
    if (volume < 0 || volume > 1) {
        throw std::invalid_argument("QtAchtergrondSpeler: volume moet tussen 0 en 1 liggen");
    }
    m_formaat.setSampleRate(sampleRate);
    m_formaat.setChannelCount(1);
    m_formaat.setSampleFormat(QAudioFormat::Int16);

    const QAudioDevice apparaat = QMediaDevices::defaultAudioOutput();
    if (!apparaat.isFormatSupported(m_formaat)) {
        qWarning() << "QtAchtergrondSpeler: audioformaat niet ondersteund door" << apparaat.description();
    }
    m_uitgang = std::make_unique<QAudioSink>(apparaat, m_formaat);
    m_uitgang->setVolume(volume);
    connect(m_uitgang.get(), &QAudioSink::stateChanged, this, &QtAchtergrondSpeler::opStatusGewijzigd);
}

QtAchtergrondSpeler::~QtAchtergrondSpeler()
{
    m_bezig = false;
    m_uitgang->stop();
}

void QtAchtergrondSpeler::start(const Deuntje &deuntje)
{
    const std::vector<float> samples = deuntje.genereer(sampleRate);
    m_data = QByteArray(static_cast<qsizetype>(samples.size() * sizeof(std::int16_t)), Qt::Uninitialized);
    auto *doel = reinterpret_cast<std::int16_t *>(m_data.data());
    for (std::size_t i = 0; i < samples.size(); ++i) {
        doel[i] = static_cast<std::int16_t>(std::clamp(samples[i], -1.0f, 1.0f) * 32767.0f);
    }

    m_bezig = true;
    m_uitgang->stop();
    speelVanafBegin();
}

void QtAchtergrondSpeler::stop()
{
    m_bezig = false;
    m_uitgang->stop();
}

bool QtAchtergrondSpeler::isBezig() const
{
    return m_bezig;
}

void QtAchtergrondSpeler::zetVolume(double volume)
{
    if (volume < 0 || volume > 1) {
        throw std::invalid_argument("QtAchtergrondSpeler: volume moet tussen 0 en 1 liggen");
    }
    m_volume = volume;
    m_uitgang->setVolume(volume);
}

double QtAchtergrondSpeler::getVolume() const
{
    return m_volume;
}

void QtAchtergrondSpeler::speelVanafBegin()
{
    m_buffer.close();
    m_buffer.setData(m_data);
    m_buffer.open(QIODevice::ReadOnly);
    m_uitgang->start(&m_buffer);
}

void QtAchtergrondSpeler::opStatusGewijzigd(QAudio::State status)
{
    if (status == QAudio::IdleState && m_bezig) {
        // Einde van de loop: na deze gebeurtenis opnieuw van voor af aan.
        m_uitgang->stop();
        QMetaObject::invokeMethod(this, [this] {
            if (m_bezig) {
                speelVanafBegin();
            }
        }, Qt::QueuedConnection);
    }
}
