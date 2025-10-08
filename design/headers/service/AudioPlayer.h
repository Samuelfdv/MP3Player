#ifndef AUDIOPLAYER_H
#define AUDIOPLAYER_H

#include "../model/AudioFile.h"
#include "../model/Playlist.h"
#include "../model/Equalizer.h"
#include <memory>

enum class PlayerState {
    Stopped,
    Playing,
    Paused
};

class AudioPlayer {
public:
    AudioPlayer();
    ~AudioPlayer();
    
    // Controles de reprodução
    bool play();
    bool pause();
    bool stop();
    bool playFile(std::shared_ptr<AudioFile> audioFile);
    
    // Controles de volume e posição
    void setVolume(float volume); // 0.0 a 1.0
    void setPosition(float position); // 0.0 a 1.0
    
    // Getters de estado
    PlayerState getState() const;
    float getVolume() const;
    float getPosition() const;
    std::shared_ptr<AudioFile> getCurrentFile() const;
    
    // Equalizador
    std::shared_ptr<Equalizer> getEqualizer();

private:
    PlayerState state_;
    std::shared_ptr<AudioFile> currentFile_;
    std::shared_ptr<Equalizer> equalizer_;
    float volume_;
    float position_;
    
    void initializeAudioEngine();
    void cleanupAudioEngine();
};

#endif