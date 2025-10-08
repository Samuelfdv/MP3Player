#include "Playlist.h"
#include <stdexcept>
#include <iostream>

Playlist::Playlist(const std::string& name) 
    : name_(name), currentIndex_(-1) {}

void Playlist::addFile(std::shared_ptr<AudioFile> audioFile) {
    if (!audioFile) {
        throw std::invalid_argument("AudioFile cannot be null");
    }
    files_.push_back(audioFile);
    if (currentIndex_ == -1) {
        currentIndex_ = 0;
    }
}

void Playlist::removeFile(int index) {
    if (index < 0 || index >= static_cast<int>(files_.size())) {
        throw std::out_of_range("Invalid file index");
    }
    files_.erase(files_.begin() + index);
    
    if (files_.empty()) {
        currentIndex_ = -1;
    } else if (currentIndex_ >= static_cast<int>(files_.size())) {
        currentIndex_ = files_.size() - 1;
    }
}

void Playlist::clear() {
    files_.clear();
    currentIndex_ = -1;
}

std::shared_ptr<AudioFile> Playlist::getCurrent() const {
    if (currentIndex_ < 0 || currentIndex_ >= static_cast<int>(files_.size())) {
        return nullptr;
    }
    return files_[currentIndex_];
}

std::shared_ptr<AudioFile> Playlist::next() {
    if (files_.empty()) return nullptr;
    
    currentIndex_ = (currentIndex_ + 1) % files_.size();
    return getCurrent();
}

std::shared_ptr<AudioFile> Playlist::previous() {
    if (files_.empty()) return nullptr;
    
    currentIndex_ = (currentIndex_ - 1 + files_.size()) % files_.size();
    return getCurrent();
}

void Playlist::setCurrentIndex(int index) {
    if (index < -1 || index >= static_cast<int>(files_.size())) {
        throw std::out_of_range("Invalid current index");
    }
    currentIndex_ = index;
}

std::string Playlist::getName() const { return name_; }
void Playlist::setName(const std::string& name) { name_ = name; }
size_t Playlist::getSize() const { return files_.size(); }
bool Playlist::isEmpty() const { return files_.empty(); }
std::vector<std::shared_ptr<AudioFile>> Playlist::getFiles() const { return files_; }
int Playlist::getCurrentIndex() const { return currentIndex_; }