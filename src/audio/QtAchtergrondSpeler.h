#ifndef QTACHTERGRONDSPELER_H
#define QTACHTERGRONDSPELER_H

#include "AchtergrondSpeler.h"

#include <QAudio>
#include <QAudioFormat>
#include <QBuffer>
#include <QByteArray>
#include <QObject>

#include <memory>

class QAudioSink;

// Audio – speelt achtergrondmuziek in een lus via Qt Multimedia, met een eigen
// audio-uitgang op laag volume. De betaalgeluiden (QtGeluidSpeler) klinken
// er gewoon bovenop.
class QtAchtergrondSpeler final : public QObject, public AchtergrondSpeler
{
    Q_OBJECT

public:
    // volume: 0 (stil) .. 1 (vol). Gooit std::invalid_argument daarbuiten.
    explicit QtAchtergrondSpeler(double volume = 0.12, QObject *parent = nullptr);
    ~QtAchtergrondSpeler() override;

    void start(const Deuntje &deuntje) override;
    void stop() override;
    bool isBezig() const override;
    void zetVolume(double volume) override;
    double getVolume() const override;

private:
    static constexpr int sampleRate = 44100;

    void speelVanafBegin();
    void opStatusGewijzigd(QAudio::State status);

    QAudioFormat m_formaat;
    std::unique_ptr<QAudioSink> m_uitgang;
    QBuffer m_buffer;
    QByteArray m_data;
    double m_volume;
    bool m_bezig = false;
};

#endif // QTACHTERGRONDSPELER_H
