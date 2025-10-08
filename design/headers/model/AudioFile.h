#ifndef AUDIOFILE_H
#define AUDIOFILE_H

#include <string>
#include <memory>
#include <vector>
#include <chrono>

class AudioFile {
public:
    AudioFile(const std::string& filePath);
    virtual ~AudioFile() = default;

    // Getters
    std::string getFilePath() const;
    std::string getTitle() const;
    std::string getArtist() const;
    std::string getAlbum() const;
    int getYear() const;
    std::chrono::seconds getDuration() const;
    int getBitrate() const;
    std::string getGenre() const;

    // Setters
    void setTitle(const std::string& title);
    void setArtist(const std::string& artist);
    void setAlbum(const std::string& album);
    void setYear(int year);
    void setGenre(const std::string& genre);

    virtual bool loadMetadata() = 0;
    virtual bool isValid() const = 0;

protected:
    std::string filePath_;
    std::string title_;
    std::string artist_;
    std::string album_;
    int year_;
    std::chrono::seconds duration_;
    int bitrate_;
    std::string genre_;
};

#endif