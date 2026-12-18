#include "QtGeluidSpeler.h"

#include "Deuntje.h"

#include <QAudioSink>
#include <QMediaDevices>
#include <QtDebug>

#include <algorithm>
#include <cstdint>

QtGeluidSpeler::QtGeluidSpeler(QObject *parent)
    : QObject(parent)
{
    m_formaat.setSampleRate(sampleRate);
    m_formaat.setChannelCount(1);
    m_formaat.setSampleFormat(QAudioFormat::Int16);

    const QAudioDevice apparaat = QMediaDevices::defaultAudioOutput();
    if (!apparaat.isFormatSupported(m_formaat)) {
        qWarning() << "QtGeluidSpeler: audioformaat niet ondersteund door" << apparaat.description();
    }
    m_uitgang = std::make_unique<QAudioSink>(apparaat, m_formaat);
    connect(m_uitgang.get(), &QAudioSink::stateChanged, this, &QtGeluidSpeler::opStatusGewijzigd);
}

QtGeluidSpeler::~QtGeluidSpeler()
{
    m_uitgang->stop();
}

void QtGeluidSpeler::speel(const Deuntje &deuntje)
{
    m_wachtrij.push_back(naarPcm(deuntje.genereer(sampleRate)));
    if (!m_speeltAf) {
        speelVolgende();
    }
}

void QtGeluidSpeler::speelVolgende()
{
    if (m_wachtrij.empty()) {
        m_speeltAf = false;
        return;
    }
    m_speeltAf = true;
    m_huidigeData = m_wachtrij.front();
    m_wachtrij.pop_front();

    m_buffer.close();
    m_buffer.setData(m_huidigeData);
    m_buffer.open(QIODevice::ReadOnly);
    m_uitgang->start(&m_buffer);
}

void QtGeluidSpeler::opStatusGewijzigd(QAudio::State status)
{
    if (status == QAudio::IdleState) {
        // Deuntje is uitgespeeld: na deze gebeurtenis het volgende starten.
        m_uitgang->stop();
        QMetaObject::invokeMethod(this, [this] { speelVolgende(); }, Qt::QueuedConnection);
    }
}

QByteArray QtGeluidSpeler::naarPcm(const std::vector<float> &samples)
{
    QByteArray pcm(static_cast<qsizetype>(samples.size() * sizeof(std::int16_t)), Qt::Uninitialized);
    auto *doel = reinterpret_cast<std::int16_t *>(pcm.data());
    for (std::size_t i = 0; i < samples.size(); ++i) {
        const float begrensd = std::clamp(samples[i], -1.0f, 1.0f);
        doel[i] = static_cast<std::int16_t>(begrensd * 32767.0f);
    }
    return pcm;
}
