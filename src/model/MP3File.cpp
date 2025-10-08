#include "MP3File.h"
#include <iostream>
#include <fstream>
#include <algorithm>

MP3File::MP3File(const std::string& filePath) : AudioFile(filePath) {}

bool MP3File::loadMetadata() {
    // Simulação de carregamento de metadata ID3
    // Em uma implementação real, usaria libmpg123 ou similar
    
    try {
        // Extrair nome do arquivo para título
        size_t lastSlash = filePath_.find_last_of("/\\");
        size_t lastDot = filePath_.find_last_of(".");
        std::string fileName = filePath_.substr(lastSlash + 1, lastDot - lastSlash - 1);
        
        title_ = fileName;
        artist_ = "Unknown Artist";
        album_ = "Unknown Album";
        year_ = 2024;
        duration_ = std::chrono::seconds(180); // 3 minutos simulado
        bitrate_ = 128;
        genre_ = "Unknown Genre";
        id3Version_ = "ID3v2.3";
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading MP3 metadata: " << e.what() << std::endl;
        return false;
    }
}

bool MP3File::isValid() const {
    // Verificação simples - em implementação real verificaria o header do arquivo
    return filePath_.length() > 4 && 
           filePath_.substr(filePath_.length() - 4) == ".mp3";
}

std::string MP3File::getID3Version() const { return id3Version_; }
bool MP3File::hasID3v2() const { return id3Version_.find("ID3v2") != std::string::npos; }