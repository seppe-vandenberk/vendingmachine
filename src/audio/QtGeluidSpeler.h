#ifndef QTGELUIDSPELER_H
#define QTGELUIDSPELER_H

#include "GeluidSpeler.h"

#include <QAudio>
#include <QAudioFormat>
#include <QBuffer>
#include <QByteArray>
#include <QObject>

#include <deque>
#include <memory>

class QAudioSink;

// Audio – speelt deuntjes af via Qt Multimedia (standaard audio-uitgang).
// Deuntjes worden na elkaar afgespeeld (wachtrij), zodat bijvoorbeeld
// "betaling akkoord" en "betaling gelukt" niet door elkaar klinken.
class QtGeluidSpeler final : public QObject, public GeluidSpeler
{
    Q_OBJECT

public:
    explicit QtGeluidSpeler(QObject *parent = nullptr);
    ~QtGeluidSpeler() override;

    void speel(const Deuntje &deuntje) override;

private:
    static constexpr int sampleRate = 44100;

    void speelVolgende();
    void opStatusGewijzigd(QAudio::State status);
    static QByteArray naarPcm(const std::vector<float> &samples);

    QAudioFormat m_formaat;
    std::unique_ptr<QAudioSink> m_uitgang;
    QBuffer m_buffer;
    QByteArray m_huidigeData;
    std::deque<QByteArray> m_wachtrij;
    bool m_speeltAf = false;
};

#endif // QTGELUIDSPELER_H
