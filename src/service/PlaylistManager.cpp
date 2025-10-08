#include "PlaylistManager.h"
#include <stdexcept>
#include <iostream>

PlaylistManager::PlaylistManager() : currentPlaylistIndex_(-1) {}

void PlaylistManager::createPlaylist(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("Playlist name cannot be empty");
    }
    
    auto playlist = std::make_shared<Playlist>(name);
    playlists_.push_back(playlist);
    
    if (currentPlaylistIndex_ == -1) {
        currentPlaylistIndex_ = 0;
    }
    
    std::cout << "Created playlist: " << name << std::endl;
}

void PlaylistManager::removePlaylist(int index) {
    if (index < 0 || index >= static_cast<int>(playlists_.size())) {
        throw std::out_of_range("Invalid playlist index");
    }
    
    std::string name = playlists_[index]->getName();
    playlists_.erase(playlists_.begin() + index);
    
    if (playlists_.empty()) {
        currentPlaylistIndex_ = -1;
    } else if (currentPlaylistIndex_ >= static_cast<int>(playlists_.size())) {
        currentPlaylistIndex_ = playlists_.size() - 1;
    }
    
    std::cout << "Removed playlist: " << name << std::endl;
}

std::shared_ptr<Playlist> PlaylistManager::getPlaylist(int index) const {
    if (index < 0 || index >= static_cast<int>(playlists_.size())) {
        throw std::out_of_range("Invalid playlist index");
    }
    return playlists_[index];
}

std::shared_ptr<Playlist> PlaylistManager::getCurrentPlaylist() const {
    if (currentPlaylistIndex_ < 0 || currentPlaylistIndex_ >= static_cast<int>(playlists_.size())) {
        return nullptr;
    }
    return playlists_[currentPlaylistIndex_];
}

void PlaylistManager::setCurrentPlaylist(int index) {
    if (index < -1 || index >= static_cast<int>(playlists_.size())) {
        throw std::out_of_range("Invalid playlist index");
    }
    currentPlaylistIndex_ = index;
    
    if (index != -1) {
        std::cout << "Current playlist set to: " << playlists_[index]->getName() << std::endl;
    } else {
        std::cout << "No playlist selected" << std::endl;
    }
}

void PlaylistManager::addToCurrentPlaylist(std::shared_ptr<AudioFile> audioFile) {
    auto current = getCurrentPlaylist();
    if (!current) {
        throw std::runtime_error("No current playlist selected");
    }
    current->addFile(audioFile);
}

void PlaylistManager::removeFromCurrentPlaylist(int index) {
    auto current = getCurrentPlaylist();
    if (!current) {
        throw std::runtime_error("No current playlist selected");
    }
    current->removeFile(index);
}

void PlaylistManager::clearCurrentPlaylist() {
    auto current = getCurrentPlaylist();
    if (!current) {
        throw std::runtime_error("No current playlist selected");
    }
    current->clear();
}

std::shared_ptr<AudioFile> PlaylistManager::playNext() {
    auto current = getCurrentPlaylist();
    if (!current) {
        throw std::runtime_error("No current playlist selected");
    }
    return current->next();
}

std::shared_ptr<AudioFile> PlaylistManager::playPrevious() {
    auto current = getCurrentPlaylist();
    if (!current) {
        throw std::runtime_error("No current playlist selected");
    }
    return current->previous();
}

std::vector<std::shared_ptr<Playlist>> PlaylistManager::getAllPlaylists() const {
    return playlists_;
}

size_t PlaylistManager::getPlaylistCount() const {
    return playlists_.size();
}