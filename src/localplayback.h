/* Local MP3 playback backend for AsteroidOS. SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include <QObject>
#include <QProcess>
#include <QStringList>
#include <QTimer>
#include <QVariantMap>

#include "speakeramp.h"

class LocalPlayback : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.asteroidos.LocalMusic")
    Q_PROPERTY(QString title READ title NOTIFY trackChanged)
    Q_PROPERTY(QString artist READ artist NOTIFY trackChanged)
    Q_PROPERTY(int trackNumber READ trackNumber NOTIFY trackChanged)
    Q_PROPERTY(int trackCount READ trackCount NOTIFY trackChanged)
    Q_PROPERTY(bool playing READ playing NOTIFY playingChanged)
    Q_PROPERTY(qreal volume READ volume WRITE setVolume NOTIFY volumeChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(QString output READ output NOTIFY outputChanged)
public:
    explicit LocalPlayback(QObject *parent = nullptr);
    ~LocalPlayback() override;
    QString title() const;
    QString artist() const;
    int trackNumber() const;
    int trackCount() const;
    bool playing() const;
    qreal volume() const;
    QString status() const;
    QString output() const;
    Q_SCRIPTABLE Q_INVOKABLE QVariantMap open();
    Q_SCRIPTABLE Q_INVOKABLE QVariantMap snapshot() const;
    Q_SCRIPTABLE Q_INVOKABLE void playPause();
    Q_SCRIPTABLE Q_INVOKABLE void next();
    Q_SCRIPTABLE Q_INVOKABLE void previous();
    Q_SCRIPTABLE Q_INVOKABLE void reload();
    Q_SCRIPTABLE Q_INVOKABLE void setVolume(double volume);
signals:
    Q_SCRIPTABLE void stateChanged();
    void trackChanged();
    void playingChanged();
    void volumeChanged();
    void statusChanged();
    void outputChanged();
private:
    void startCurrentTrack();
    void launchCurrentTrack();
    void readPlayerOutput();
    void finishTrack(bool reachedEnd);
    void playTrack(int index);
    void stop();
    void applyVolumeToCurrentStream();
    int currentSinkInputId() const;
    QString preferredSink() const;
    void prepareSink(const QString &sink);
    void setSink(const QString &sink);
    void followSinkChanges();
    bool playerIsRunning() const;
    void savePlaybackState();
    void restorePlaybackState();
    void clearPlaybackState();
    void setStatus(const QString &status);
    void loadTracks(bool preserveSelection = false);
    QStringList m_tracks;
    QProcess m_process;
    QProcess m_soundCard;   // watch-audio-ensure while it brings the card up
    QTimer m_sinkWatcher;
    QTimer m_pauseRelease;  // a track paused this long is stopped, so the sound card can go down
    SpeakerAmp m_amplifier;
    QString m_sink;
    qint64 m_playerProcessId = 0;
    int m_currentTrack = -1;
    int m_pendingTrack = -1;
    qreal m_volume = 1.0;
    bool m_volumePending = false;
    bool m_reachedEnd = false;
    bool m_paused = false;
    bool m_userStopped = false;
    QString m_status;
};
