#include "AudioFile.h"
#include <stdexcept>

AudioFile::AudioFile(const std::string& filePath) 
    : filePath_(filePath), year_(0), duration_(0), bitrate_(0) {
    if (filePath.empty()) {
        throw std::invalid_argument("File path cannot be empty");
    }
}

std::string AudioFile::getFilePath() const { return filePath_; }
std::string AudioFile::getTitle() const { return title_; }
std::string AudioFile::getArtist() const { return artist_; }
std::string AudioFile::getAlbum() const { return album_; }
int AudioFile::getYear() const { return year_; }
std::chrono::seconds AudioFile::getDuration() const { return duration_; }
int AudioFile::getBitrate() const { return bitrate_; }
std::string AudioFile::getGenre() const { return genre_; }

void AudioFile::setTitle(const std::string& title) { title_ = title; }
void AudioFile::setArtist(const std::string& artist) { artist_ = artist; }
void AudioFile::setAlbum(const std::string& album) { album_ = album; }
void AudioFile::setYear(int year) { year_ = year; }
void AudioFile::setGenre(const std::string& genre) { genre_ = genre; }