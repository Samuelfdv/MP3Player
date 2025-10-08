#include "PlaylistSerializer.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool PlaylistSerializer::saveToFile(const Playlist& playlist, const std::string& filePath) {
    try {
        return saveToM3U(playlist, filePath);
    } catch (const std::exception& e) {
        std::cerr << "Error saving playlist: " << e.what() << std::endl;
        return false;
    }
}

std::unique_ptr<Playlist> PlaylistSerializer::loadFromFile(const std::string& filePath) {
    try {
        return loadFromM3U(filePath);
    } catch (const std::exception& e) {
        std::cerr << "Error loading playlist: " << e.what() << std::endl;
        return nullptr;
    }
}

std::string PlaylistSerializer::getSupportedFormats() {
    return "M3U, M3U8";
}

bool PlaylistSerializer::saveToM3U(const Playlist& playlist, const std::string& filePath) {
    std::ofstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing: " + filePath);
    }
    
    // Write M3U header
    file << "#EXTM3U\n";
    
    // Write each track
    auto files = playlist.getFiles();
    for (size_t i = 0; i < files.size(); ++i) {
        const auto& audioFile = files[i];
        file << "#EXTINF:" << audioFile->getDuration().count() 
             << "," << audioFile->getArtist() << " - " << audioFile->getTitle() << "\n";
        file << audioFile->getFilePath() << "\n";
    }
    
    file.close();
    std::cout << "Playlist saved to: " << filePath << " with " << files.size() << " tracks" << std::endl;
    return true;
}

std::unique_ptr<Playlist> PlaylistSerializer::loadFromM3U(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for reading: " + filePath);
    }
    
    // Extract playlist name from file path
    size_t lastSlash = filePath.find_last_of("/\\");
    size_t lastDot = filePath.find_last_of(".");
    std::string playlistName = filePath.substr(lastSlash + 1, lastDot - lastSlash - 1);
    
    auto playlist = std::make_unique<Playlist>(playlistName);
    
    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines and comments (except EXTINF)
        if (line.empty() || (line[0] == '#' && line.substr(0, 7) != "#EXTINF")) {
            continue;
        }
        
        if (line.substr(0, 7) == "#EXTINF") {
            // This is metadata line, next line should be file path
            if (std::getline(file, line) && !line.empty()) {
                auto audioFile = std::make_shared<MP3File>(line);
                if (audioFile->loadMetadata()) {
                    playlist->addFile(audioFile);
                }
            }
        } else {
            // Regular file path
            auto audioFile = std::make_shared<MP3File>(line);
            if (audioFile->loadMetadata()) {
                playlist->addFile(audioFile);
            }
        }
    }
    
    file.close();
    std::cout << "Playlist loaded from: " << filePath << " with " << playlist->getSize() << " tracks" << std::endl;
    return playlist;
}