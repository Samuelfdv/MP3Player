#ifndef CLIINTERFACE_H
#define CLIINTERFACE_H

#include "../service/AudioPlayer.h"
#include "../service/PlaylistManager.h"
#include "../persistence/PlaylistSerializer.h"
#include <memory>
#include <string>

class CLIInterface {
public:
    CLIInterface();
    void run();
    
private:
    void showMainMenu();
    void handleMainMenuInput();
    void showPlaylistMenu();
    void handlePlaylistMenuInput();
    void showPlayerMenu();
    void handlePlayerMenuInput();
    void showEqualizerMenu();
    void handleEqualizerMenuInput();
    
    void createPlaylist();
    void listPlaylists();
    void selectPlaylist();
    void addFilesToPlaylist();
    void showCurrentPlaylist();
    void removeFileFromPlaylist();
    void savePlaylist();
    void loadPlaylist();
    
    void playCurrent();
    void playNext();
    void playPrevious();
    void showCurrentTrackInfo();
    
    void changeEqualizerSettings();
    void showEqualizerStatus();
    
    std::unique_ptr<AudioPlayer> audioPlayer_;
    std::unique_ptr<PlaylistManager> playlistManager_;
};

#endif