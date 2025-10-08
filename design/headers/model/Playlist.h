#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "AudioFile.h"
#include <memory>
#include <vector>
#include <string>

class Playlist {
public:
    explicit Playlist(const std::string& name);
    
    // Gerenciamento de arquivos
    void addFile(std::shared_ptr<AudioFile> audioFile);
    void removeFile(int index);
    void clear();
    
    // Navegação
    std::shared_ptr<AudioFile> getCurrent() const;
    std::shared_ptr<AudioFile> next();
    std::shared_ptr<AudioFile> previous();
    void setCurrentIndex(int index);
    
    // Getters
    std::string getName() const;
    void setName(const std::string& name);
    size_t getSize() const;
    bool isEmpty() const;
    std::vector<std::shared_ptr<AudioFile>> getFiles() const;
    int getCurrentIndex() const;

private:
    std::string name_;
    std::vector<std::shared_ptr<AudioFile>> files_;
    int currentIndex_;
};

#endif