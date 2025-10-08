#ifndef PLAYLISTMANAGER_H
#define PLAYLISTMANAGER_H

#include "../model/Playlist.h"
#include <memory>
#include <vector>

class PlaylistManager {
public:
    PlaylistManager();
    
    // Gerenciamento de playlists
    void createPlaylist(const std::string& name);
    void removePlaylist(int index);
    std::shared_ptr<Playlist> getPlaylist(int index) const;
    std::shared_ptr<Playlist> getCurrentPlaylist() const;
    void setCurrentPlaylist(int index);
    
    // Operações com a playlist atual
    void addToCurrentPlaylist(std::shared_ptr<AudioFile> audioFile);
    void removeFromCurrentPlaylist(int index);
    void clearCurrentPlaylist();
    
    // Navegação na playlist atual
    std::shared_ptr<AudioFile> playNext();
    std::shared_ptr<AudioFile> playPrevious();
    
    // Listagem
    std::vector<std::shared_ptr<Playlist>> getAllPlaylists() const;
    size_t getPlaylistCount() const;

private:
    std::vector<std::shared_ptr<Playlist>> playlists_;
    int currentPlaylistIndex_;
};

#endif