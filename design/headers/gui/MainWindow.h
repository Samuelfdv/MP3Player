#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>

// Forward declarations
class QPushButton;
class QListWidget;
class QSlider;
class QLabel;
class AudioPlayer;
class PlaylistManager;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onPlayClicked();
    void onPauseClicked();
    void onStopClicked();
    void onNextClicked();
    void onPreviousClicked();
    void onAddFilesClicked();
    void onRemoveFileClicked();
    void onVolumeChanged(int value);
    void onPlaylistItemDoubleClicked(int row);
    void onEqualizerSettingsChanged();

private:
    void setupUI();
    void setupConnections();
    void updatePlayerDisplay();
    void loadPlaylists();
    void savePlaylists();
    
    // Componentes da UI
    QPushButton* playButton_;
    QPushButton* pauseButton_;
    QPushButton* stopButton_;
    QPushButton* nextButton_;
    QPushButton* previousButton_;
    QPushButton* addFilesButton_;
    QPushButton* removeFileButton_;
    
    QListWidget* playlistWidget_;
    QSlider* volumeSlider_;
    QSlider* positionSlider_;
    QLabel* currentTimeLabel_;
    QLabel* totalTimeLabel_;
    QLabel* titleLabel_;
    QLabel* artistLabel_;
    
    // Modelos e serviços
    std::unique_ptr<AudioPlayer> audioPlayer_;
    std::unique_ptr<PlaylistManager> playlistManager_;
};

#endif