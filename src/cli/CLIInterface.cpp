#include "CLIInterface.h"
#include <iostream>
#include <limits>
#include <thread>
#include <chrono>

CLIInterface::CLIInterface() {
    audioPlayer_ = std::make_unique<AudioPlayer>();
    playlistManager_ = std::make_unique<PlaylistManager>();
}

void CLIInterface::run() {
    std::cout << "=== MP3 Player CLI ===" << std::endl;
    std::cout << "Type 'help' for available commands" << std::endl;
    
    while (true) {
        showMainMenu();
        handleMainMenuInput();
    }
}

void CLIInterface::showMainMenu() {
    std::cout << "\n=== MAIN MENU ===" << std::endl;
    std::cout << "1. Playlist Management" << std::endl;
    std::cout << "2. Player Controls" << std::endl;
    std::cout << "3. Equalizer Settings" << std::endl;
    std::cout << "4. Exit" << std::endl;
    std::cout << "Select option: ";
}

void CLIInterface::handleMainMenuInput() {
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    try {
        switch (choice) {
            case 1:
                showPlaylistMenu();
                break;
            case 2:
                showPlayerMenu();
                break;
            case 3:
                showEqualizerMenu();
                break;
            case 4:
                std::cout << "Goodbye!" << std::endl;
                exit(0);
            default:
                std::cout << "Invalid option!" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
}

void CLIInterface::showPlaylistMenu() {
    std::cout << "\n=== PLAYLIST MANAGEMENT ===" << std::endl;
    std::cout << "1. Create Playlist" << std::endl;
    std::cout << "2. List Playlists" << std::endl;
    std::cout << "3. Select Playlist" << std::endl;
    std::cout << "4. Add Files to Current Playlist" << std::endl;
    std::cout << "5. Show Current Playlist" << std::endl;
    std::cout << "6. Remove File from Playlist" << std::endl;
    std::cout << "7. Save Playlist to File" << std::endl;
    std::cout << "8. Load Playlist from File" << std::endl;
    std::cout << "9. Back to Main Menu" << std::endl;
    std::cout << "Select option: ";
    
    handlePlaylistMenuInput();
}

void CLIInterface::handlePlaylistMenuInput() {
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    switch (choice) {
        case 1:
            createPlaylist();
            break;
        case 2:
            listPlaylists();
            break;
        case 3:
            selectPlaylist();
            break;
        case 4:
            addFilesToPlaylist();
            break;
        case 5:
            showCurrentPlaylist();
            break;
        case 6:
            removeFileFromPlaylist();
            break;
        case 7:
            savePlaylist();
            break;
        case 8:
            loadPlaylist();
            break;
        case 9:
            return;
        default:
            std::cout << "Invalid option!" << std::endl;
    }
}

void CLIInterface::createPlaylist() {
    std::string name;
    std::cout << "Enter playlist name: ";
    std::getline(std::cin, name);
    
    playlistManager_->createPlaylist(name);
}

void CLIInterface::listPlaylists() {
    auto playlists = playlistManager_->getAllPlaylists();
    if (playlists.empty()) {
        std::cout << "No playlists available." << std::endl;
        return;
    }
    
    std::cout << "\nAvailable Playlists:" << std::endl;
    for (size_t i = 0; i < playlists.size(); ++i) {
        std::cout << i + 1 << ". " << playlists[i]->getName() 
                  << " (" << playlists[i]->getSize() << " tracks)" << std::endl;
    }
}

void CLIInterface::selectPlaylist() {
    listPlaylists();
    
    auto playlists = playlistManager_->getAllPlaylists();
    if (playlists.empty()) {
        return;
    }
    
    std::cout << "Select playlist number: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (choice < 1 || choice > static_cast<int>(playlists.size())) {
        std::cout << "Invalid playlist number!" << std::endl;
        return;
    }
    
    playlistManager_->setCurrentPlaylist(choice - 1);
}

void CLIInterface::addFilesToPlaylist() {
    auto currentPlaylist = playlistManager_->getCurrentPlaylist();
    if (!currentPlaylist) {
        std::cout << "No playlist selected!" << std::endl;
        return;
    }
    
    std::string filePath;
    std::cout << "Enter file path (or 'done' to finish): ";
    
    while (std::getline(std::cin, filePath)) {
        if (filePath == "done") break;
        
        if (filePath.empty()) continue;
        
        try {
            auto audioFile = std::make_shared<MP3File>(filePath);
            if (audioFile->loadMetadata()) {
                playlistManager_->addToCurrentPlaylist(audioFile);
                std::cout << "Added: " << audioFile->getTitle() << std::endl;
            } else {
                std::cout << "Failed to load: " << filePath << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << "Error adding file: " << e.what() << std::endl;
        }
        
        std::cout << "Enter file path (or 'done' to finish): ";
    }
}

void CLIInterface::showCurrentPlaylist() {
    auto currentPlaylist = playlistManager_->getCurrentPlaylist();
    if (!currentPlaylist) {
        std::cout << "No playlist selected!" << std::endl;
        return;
    }
    
    std::cout << "\nCurrent Playlist: " << currentPlaylist->getName() << std::endl;
    auto files = currentPlaylist->getFiles();
    
    if (files.empty()) {
        std::cout << "Playlist is empty." << std::endl;
        return;
    }
    
    for (size_t i = 0; i < files.size(); ++i) {
        const auto& file = files[i];
        std::cout << i + 1 << ". " << file->getArtist() << " - " << file->getTitle()
                  << " [" << file->getDuration().count() << "s]" << std::endl;
    }
}

void CLIInterface::removeFileFromPlaylist() {
    auto currentPlaylist = playlistManager_->getCurrentPlaylist();
    if (!currentPlaylist) {
        std::cout << "No playlist selected!" << std::endl;
        return;
    }
    
    showCurrentPlaylist();
    
    std::cout << "Enter track number to remove: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    try {
        playlistManager_->removeFromCurrentPlaylist(choice - 1);
        std::cout << "Track removed." << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Error removing track: " << e.what() << std::endl;
    }
}

void CLIInterface::savePlaylist() {
    auto currentPlaylist = playlistManager_->getCurrentPlaylist();
    if (!currentPlaylist) {
        std::cout << "No playlist selected!" << std::endl;
        return;
    }
    
    std::string filePath;
    std::cout << "Enter file path to save: ";
    std::getline(std::cin, filePath);
    
    if (PlaylistSerializer::saveToFile(*currentPlaylist, filePath)) {
        std::cout << "Playlist saved successfully!" << std::endl;
    } else {
        std::cout << "Failed to save playlist!" << std::endl;
    }
}

void CLIInterface::loadPlaylist() {
    std::string filePath;
    std::cout << "Enter file path to load: ";
    std::getline(std::cin, filePath);
    
    auto playlist = PlaylistSerializer::loadFromFile(filePath);
    if (playlist) {
        playlistManager_->getAllPlaylists().push_back(std::move(playlist));
        std::cout << "Playlist loaded successfully!" << std::endl;
    } else {
        std::cout << "Failed to load playlist!" << std::endl;
    }
}

// Implementações similares para Player e Equalizer menus...
// [Código completo disponível no repositório]