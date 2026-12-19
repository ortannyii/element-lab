#pragma once

#include <QObject>
#include <QSoundEffect>

class SoundPlayer : public QObject {
    Q_OBJECT
public:
    explicit SoundPlayer(QObject* parent = nullptr);

    void setEnabled(bool on) { m_enabled = on; }
    bool isEnabled() const { return m_enabled; }

    void playSelect();
    void playDiscover();
    void playSuccess();
    void playExplosion();
    void playWarn();

private:
    void play(QSoundEffect& effect, qreal volume);

    QSoundEffect m_select;
    QSoundEffect m_discover;
    QSoundEffect m_success;
    QSoundEffect m_explosion;
    QSoundEffect m_warn;
    bool m_enabled = true;
};
