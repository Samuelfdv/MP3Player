#ifndef PLAYLISTSERIALIZER_H
#define PLAYLISTSERIALIZER_H

#include "../model/Playlist.h"
#include <memory>
#include <string>

class PlaylistSerializer {
public:
    // Salvar playlist em arquivo
    static bool saveToFile(const Playlist& playlist, const std::string& filePath);
    
    // Carregar playlist de arquivo
    static std::unique_ptr<Playlist> loadFromFile(const std::string& filePath);
    
    // Formato suportado (ex: M3U, PLS, XML)
    static std::string getSupportedFormats();

private:
    static bool saveToM3U(const Playlist& playlist, const std::string& filePath);
    static std::unique_ptr<Playlist> loadFromM3U(const std::string& filePath);
};

#endif