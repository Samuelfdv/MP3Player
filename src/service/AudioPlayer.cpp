#include "AudioPlayer.h"
#include "AudioEngine.h"
#include <thread>
#include <chrono>

AudioPlayer::AudioPlayer() 
    : state_(PlayerState::Stopped), volume_(1.0f), position_(0.0f) {
    equalizer_ = std::make_shared<Equalizer>();
    audioEngine_ = std::make_unique<AudioEngine>();
    initializeAudioEngine();
}

AudioPlayer::~AudioPlayer() {
    cleanupAudioEngine();
}

bool AudioPlayer::play() {
    if (!currentFile_) {
        return false;
    }
    
    if (state_ == PlayerState::Paused) {
        if (audioEngine_->resume()) {
            state_ = PlayerState::Playing;
            return true;
        }
    } else {
        if (audioEngine_->playFile(currentFile_->getFilePath())) {
            audioEngine_->setEqualizer(*equalizer_);
            audioEngine_->setVolume(volume_);
            state_ = PlayerState::Playing;
            return true;
        }
    }
    return false;
}

bool AudioPlayer::pause() {
    if (state_ == PlayerState::Playing) {
        if (audioEngine_->pause()) {
            state_ = PlayerState::Paused;
            return true;
        }
    }
    return false;
}

bool AudioPlayer::stop() {
    if (state_ != PlayerState::Stopped) {
        if (audioEngine_->stop()) {
            state_ = PlayerState::Stopped;
            position_ = 0.0f;
            return true;
        }
    }
    return false;
}

bool AudioPlayer::playFile(std::shared_ptr<AudioFile> audioFile) {
    if (!audioFile) {
        throw std::invalid_argument("AudioFile cannot be null");
    }
    
    stop();
    currentFile_ = audioFile;
    
    if (!currentFile_->loadMetadata()) {
        return false;
    }
    
    return play();
}

void AudioPlayer::setVolume(float volume) {
    volume_ = std::max(0.0f, std::min(1.0f, volume));
    audioEngine_->setVolume(volume_);
}

void AudioPlayer::setPosition(float position) {
    position_ = std::max(0.0f, std::min(1.0f, position));
    // Em implementação real, isso seek na posição do arquivo
}

// ... restante da implementação