#ifndef MP3FILE_H
#define MP3FILE_H

#include "AudioFile.h"

class MP3File : public AudioFile {
public:
    MP3File(const std::string& filePath);
    
    bool loadMetadata() override;
    bool isValid() const override;
    
    // Métodos específicos para MP3
    std::string getID3Version() const;
    bool hasID3v2() const;

private:
    std::string id3Version_;
    bool parseID3v1();
    bool parseID3v2();
};

#endif