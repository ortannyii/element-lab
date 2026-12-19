#include "app/SoundPlayer.h"

#include <QUrl>

SoundPlayer::SoundPlayer(QObject* parent)
    : QObject(parent)
{
    auto setup = [](QSoundEffect& e, const char* path) {
        e.setSource(QUrl(QString::fromLatin1(path)));
        e.setLoopCount(1);
    };
    setup(m_select, "qrc:/sounds/select.wav");
    setup(m_discover, "qrc:/sounds/discover.wav");
    setup(m_success, "qrc:/sounds/success.wav");
    setup(m_explosion, "qrc:/sounds/explosion.wav");
    setup(m_warn, "qrc:/sounds/warn.wav");
}

void SoundPlayer::play(QSoundEffect& effect, qreal volume)
{
    if (!m_enabled)
        return;
    effect.setVolume(volume);
    effect.play();
}

void SoundPlayer::playSelect() { play(m_select, 0.25); }
void SoundPlayer::playDiscover() { play(m_discover, 0.55); }
void SoundPlayer::playSuccess() { play(m_success, 0.55); }
void SoundPlayer::playExplosion() { play(m_explosion, 0.5); }
void SoundPlayer::playWarn() { play(m_warn, 0.4); }
