#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QListWidget>
#include <QSlider>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QGroupBox>
#include <QTime>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    
    audioPlayer_ = std::make_unique<AudioPlayer>();
    playlistManager_ = std::make_unique<PlaylistManager>();
    
    setupUI();
    setupConnections();
    
    setWindowTitle("MP3 Player - POO");
    setMinimumSize(800, 600);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    
    // Player info section
    setupPlayerInfo(mainLayout);
    
    // Playlist section
    setupPlaylistSection(mainLayout);
    
    // Controls section
    setupControls(mainLayout);
    
    // Equalizer section
    setupEqualizer(mainLayout);
}

void MainWindow::setupPlayerInfo(QVBoxLayout* mainLayout) {
    QGroupBox* infoGroup = new QGroupBox("Now Playing", this);
    QVBoxLayout* infoLayout = new QVBoxLayout(infoGroup);
    
    titleLabel_ = new QLabel("No track selected", this);
    titleLabel_->setStyleSheet("font-size: 16px; font-weight: bold;");
    
    artistLabel_ = new QLabel("", this);
    artistLabel_->setStyleSheet("font-size: 14px; color: #666;");
    
    infoLayout->addWidget(titleLabel_);
    infoLayout->addWidget(artistLabel_);
    
    mainLayout->addWidget(infoGroup);
}

void MainWindow::setupPlaylistSection(QVBoxLayout* mainLayout) {
    QGroupBox* playlistGroup = new QGroupBox("Playlist", this);
    QVBoxLayout* playlistLayout = new QVBoxLayout(playlistGroup);
    
    // Playlist controls
    QHBoxLayout* playlistControls = new QHBoxLayout();
    
    addFilesButton_ = new QPushButton("Add Files", this);
    removeFileButton_ = new QPushButton("Remove", this);
    clearPlaylistButton_ = new QPushButton("Clear", this);
    savePlaylistButton_ = new QPushButton("Save", this);
    loadPlaylistButton_ = new QPushButton("Load", this);
    
    playlistControls->addWidget(addFilesButton_);
    playlistControls->addWidget(removeFileButton_);
    playlistControls->addWidget(clearPlaylistButton_);
    playlistControls->addWidget(savePlaylistButton_);
    playlistControls->addWidget(loadPlaylistButton_);
    
    // Playlist widget
    playlistWidget_ = new QListWidget(this);
    playlistWidget_->setSelectionMode(QListWidget::SingleSelection);
    
    playlistLayout->addLayout(playlistControls);
    playlistLayout->addWidget(playlistWidget_);
    
    mainLayout->addWidget(playlistGroup);
}

void MainWindow::setupControls(QVBoxLayout* mainLayout) {
    QGroupBox* controlsGroup = new QGroupBox("Player Controls", this);
    QVBoxLayout* controlsLayout = new QVBoxLayout(controlsGroup);
    
    // Progress section
    QHBoxLayout* progressLayout = new QHBoxLayout();
    currentTimeLabel_ = new QLabel("00:00", this);
    positionSlider_ = new QSlider(Qt::Horizontal, this);
    totalTimeLabel_ = new QLabel("00:00", this);
    
    positionSlider_->setRange(0, 1000);
    
    progressLayout->addWidget(currentTimeLabel_);
    progressLayout->addWidget(positionSlider_);
    progressLayout->addWidget(totalTimeLabel_);
    
    // Control buttons
    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    
    previousButton_ = new QPushButton("⏮", this);
    playButton_ = new QPushButton("▶", this);
    pauseButton_ = new QPushButton("⏸", this);
    stopButton_ = new QPushButton("⏹", this);
    nextButton_ = new QPushButton("⏭", this);
    
    // Style buttons
    QString buttonStyle = "QPushButton { font-size: 16px; padding: 8px; }";
    previousButton_->setStyleSheet(buttonStyle);
    playButton_->setStyleSheet(buttonStyle);
    pauseButton_->setStyleSheet(buttonStyle);
    stopButton_->setStyleSheet(buttonStyle);
    nextButton_->setStyleSheet(buttonStyle);
    
    buttonsLayout->addWidget(previousButton_);
    buttonsLayout->addWidget(playButton_);
    buttonsLayout->addWidget(pauseButton_);
    buttonsLayout->addWidget(stopButton_);
    buttonsLayout->addWidget(nextButton_);
    
    // Volume control
    QHBoxLayout* volumeLayout = new QHBoxLayout();
    volumeLayout->addWidget(new QLabel("Volume:", this));
    volumeSlider_ = new QSlider(Qt::Horizontal, this);
    volumeSlider_->setRange(0, 100);
    volumeSlider_->setValue(80);
    volumeLayout->addWidget(volumeSlider_);
    
    controlsLayout->addLayout(progressLayout);
    controlsLayout->addLayout(buttonsLayout);
    controlsLayout->addLayout(volumeLayout);
    
    mainLayout->addWidget(controlsGroup);
}

void MainWindow::setupEqualizer(QVBoxLayout* mainLayout) {
    QGroupBox* equalizerGroup = new QGroupBox("Equalizer", this);
    QHBoxLayout* equalizerLayout = new QHBoxLayout(equalizerGroup);
    
    // Low frequency
    QVBoxLayout* lowLayout = new QVBoxLayout();
    lowLayout->addWidget(new QLabel("Bass", this));
    lowGainSlider_ = new QSlider(Qt::Vertical, this);
    lowGainSlider_->setRange(-12, 12);
    lowGainSlider_->setValue(0);
    lowLayout->addWidget(lowGainSlider_);
    
    // Mid frequency
    QVBoxLayout* midLayout = new QVBoxLayout();
    midLayout->addWidget(new QLabel("Mid", this));
    midGainSlider_ = new QSlider(Qt::Vertical, this);
    midGainSlider_->setRange(-12, 12);
    midGainSlider_->setValue(0);
    midLayout->addWidget(midGainSlider_);
    
    // High frequency
    QVBoxLayout* highLayout = new QVBoxLayout();
    highLayout->addWidget(new QLabel("Treble", this));
    highGainSlider_ = new QSlider(Qt::Vertical, this);
    highGainSlider_->setRange(-12, 12);
    highGainSlider_->setValue(0);
    highLayout->addWidget(highGainSlider_);
    
    // Presets
    QVBoxLayout* presetLayout = new QVBoxLayout();
    presetLayout->addWidget(new QLabel("Presets", this));
    
    flatButton_ = new QPushButton("Flat", this);
    rockButton_ = new QPushButton("Rock", this);
    jazzButton_ = new QPushButton("Jazz", this);
    classicalButton_ = new QPushButton("Classical", this);
    
    presetLayout->addWidget(flatButton_);
    presetLayout->addWidget(rockButton_);
    presetLayout->addWidget(jazzButton_);
    presetLayout->addWidget(classicalButton_);
    
    equalizerLayout->addLayout(lowLayout);
    equalizerLayout->addLayout(midLayout);
    equalizerLayout->addLayout(highLayout);
    equalizerLayout->addLayout(presetLayout);
    
    mainLayout->addWidget(equalizerGroup);
}

void MainWindow::setupConnections() {
    // Player controls
    connect(playButton_, &QPushButton::clicked, this, &MainWindow::onPlayClicked);
    connect(pauseButton_, &QPushButton::clicked, this, &MainWindow::onPauseClicked);
    connect(stopButton_, &QPushButton::clicked, this, &MainWindow::onStopClicked);
    connect(nextButton_, &QPushButton::clicked, this, &MainWindow::onNextClicked);
    connect(previousButton_, &QPushButton::clicked, this, &MainWindow::onPreviousClicked);
    
    // Playlist controls
    connect(addFilesButton_, &QPushButton::clicked, this, &MainWindow::onAddFilesClicked);
    connect(removeFileButton_, &QPushButton::clicked, this, &MainWindow::onRemoveFileClicked);
    connect(clearPlaylistButton_, &QPushButton::clicked, this, &MainWindow::onClearPlaylistClicked);
    connect(savePlaylistButton_, &QPushButton::clicked, this, &MainWindow::onSavePlaylistClicked);
    connect(loadPlaylistButton_, &QPushButton::clicked, this, &MainWindow::onLoadPlaylistClicked);
    
    // Volume and position
    connect(volumeSlider_, &QSlider::valueChanged, this, &MainWindow::onVolumeChanged);
    connect(positionSlider_, &QSlider::sliderMoved, this, &MainWindow::onPositionChanged);
    
    // Equalizer controls
    connect(lowGainSlider_, &QSlider::valueChanged, this, &MainWindow::onEqualizerChanged);
    connect(midGainSlider_, &QSlider::valueChanged, this, &MainWindow::onEqualizerChanged);
    connect(highGainSlider_, &QSlider::valueChanged, this, &MainWindow::onEqualizerChanged);
    
    // Presets
    connect(flatButton_, &QPushButton::clicked, this, [this]() { audioPlayer_->getEqualizer()->setFlat(); updateEqualizerSliders(); });
    connect(rockButton_, &QPushButton::clicked, this, [this]() { audioPlayer_->getEqualizer()->setRock(); updateEqualizerSliders(); });
    connect(jazzButton_, &QPushButton::clicked, this, [this]() { audioPlayer_->getEqualizer()->setJazz(); updateEqualizerSliders(); });
    connect(classicalButton_, &QPushButton::clicked, this, [this]() { audioPlayer_->getEqualizer()->setClassical(); updateEqualizerSliders(); });
    
    // Playlist selection
    connect(playlistWidget_, &QListWidget::itemDoubleClicked, this, &MainWindow::onPlaylistItemDoubleClicked);
}

void MainWindow::onPlayClicked() {
    if (playlistWidget_->currentRow() >= 0) {
        onPlaylistItemDoubleClicked(playlistWidget_->currentItem());
    } else if (playlistWidget_->count() > 0) {
        playlistWidget_->setCurrentRow(0);
        onPlaylistItemDoubleClicked(playlistWidget_->item(0));
    }
    
    if (audioPlayer_->play()) {
        updatePlayerDisplay();
    }
}

void MainWindow::onPauseClicked() {
    if (audioPlayer_->pause()) {
        updatePlayerDisplay();
    }
}

void MainWindow::onStopClicked() {
    if (audioPlayer_->stop()) {
        updatePlayerDisplay();
    }
}

void MainWindow::onNextClicked() {
    auto nextFile = playlistManager_->playNext();
    if (nextFile) {
        audioPlayer_->playFile(nextFile);
        updatePlaylistDisplay();
        updatePlayerDisplay();
    }
}

void MainWindow::onPreviousClicked() {
    auto prevFile = playlistManager_->playPrevious();
    if (prevFile) {
        audioPlayer_->playFile(prevFile);
        updatePlaylistDisplay();
        updatePlayerDisplay();
    }
}

void MainWindow::onAddFilesClicked() {
    QStringList files = QFileDialog::getOpenFileNames(
        this,
        "Select Audio Files",
        "",
        "Audio Files (*.mp3 *.wav *.ogg);;All Files (*)"
    );
    
    if (files.isEmpty()) return;
    
    // Create default playlist if none exists
    if (playlistManager_->getPlaylistCount() == 0) {
        playlistManager_->createPlaylist("Default Playlist");
    }
    
    for (const QString& filePath : files) {
        try {
            auto audioFile = std::make_shared<MP3File>(filePath.toStdString());
            if (audioFile->loadMetadata()) {
                playlistManager_->addToCurrentPlaylist(audioFile);
            }
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Error", QString("Failed to load file: %1").arg(e.what()));
        }
    }
    
    updatePlaylistDisplay();
}

void MainWindow::onRemoveFileClicked() {
    int currentRow = playlistWidget_->currentRow();
    if (currentRow >= 0) {
        try {
            playlistManager_->removeFromCurrentPlaylist(currentRow);
            updatePlaylistDisplay();
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Error", QString("Failed to remove file: %1").arg(e.what()));
        }
    }
}

void MainWindow::onClearPlaylistClicked() {
    try {
        playlistManager_->clearCurrentPlaylist();
        updatePlaylistDisplay();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Error", QString("Failed to clear playlist: %1").arg(e.what()));
    }
}

void MainWindow::onSavePlaylistClicked() {
    QString filePath = QFileDialog::getSaveFileName(
        this,
        "Save Playlist",
        "",
        "M3U Playlist (*.m3u);;All Files (*)"
    );
    
    if (filePath.isEmpty()) return;
    
    auto currentPlaylist = playlistManager_->getCurrentPlaylist();
    if (currentPlaylist && PlaylistSerializer::saveToFile(*currentPlaylist, filePath.toStdString())) {
        QMessageBox::information(this, "Success", "Playlist saved successfully!");
    } else {
        QMessageBox::warning(this, "Error", "Failed to save playlist!");
    }
}

void MainWindow::onLoadPlaylistClicked() {
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Load Playlist",
        "",
        "M3U Playlist (*.m3u);;All Files (*)"
    );
    
    if (filePath.isEmpty()) return;
    
    auto playlist = PlaylistSerializer::loadFromFile(filePath.toStdString());
    if (playlist) {
        playlistManager_->getAllPlaylists().push_back(std::move(playlist));
        playlistManager_->setCurrentPlaylist(playlistManager_->getPlaylistCount() - 1);
        updatePlaylistDisplay();
        QMessageBox::information(this, "Success", "Playlist loaded successfully!");
    } else {
        QMessageBox::warning(this, "Error", "Failed to load playlist!");
    }
}

void MainWindow::onVolumeChanged(int value) {
    audioPlayer_->setVolume(value / 100.0f);
}

void MainWindow::onPositionChanged(int value) {
    audioPlayer_->setPosition(value / 1000.0f);
}

void MainWindow::onEqualizerChanged() {
    auto equalizer = audioPlayer_->getEqualizer();
    equalizer->setLowGain(lowGainSlider_->value());
    equalizer->setMidGain(midGainSlider_->value());
    equalizer->setHighGain(highGainSlider_->value());
}

void MainWindow::onPlaylistItemDoubleClicked(QListWidgetItem* item) {
    int row = playlistWidget_->row(item);
    auto currentPlaylist = playlistManager_->getCurrentPlaylist();
    if (currentPlaylist) {
        currentPlaylist->setCurrentIndex(row);
        auto file = currentPlaylist->getCurrent();
        if (file) {
            audioPlayer_->playFile(file);
            updatePlayerDisplay();
        }
    }
}

void MainWindow::updatePlayerDisplay() {
    auto currentFile = audioPlayer_->getCurrentFile();
    if (currentFile) {
        titleLabel_->setText(QString::fromStdString(currentFile->getTitle()));
        artistLabel_->setText(QString::fromStdString(currentFile->getArtist()));
        
        int duration = static_cast<int>(currentFile->getDuration().count());
        QTime totalTime(0, 0, 0);
        totalTime = totalTime.addSecs(duration);
        totalTimeLabel_->setText(totalTime.toString("mm:ss"));
    } else {
        titleLabel_->setText("No track selected");
        artistLabel_->setText("");
        totalTimeLabel_->setText("00:00");
    }
    
    // Update control buttons state
    PlayerState state = audioPlayer_->getState();
    playButton_->setEnabled(state != PlayerState::Playing);
    pauseButton_->setEnabled(state == PlayerState::Playing);
    stopButton_->setEnabled(state != PlayerState::Stopped);
}

void MainWindow::updatePlaylistDisplay() {
    playlistWidget_->clear();
    
    auto currentPlaylist = playlistManager_->getCurrentPlaylist();
    if (!currentPlaylist) return;
    
    auto files = currentPlaylist->getFiles();
    for (const auto& file : files) {
        QString entry = QString("%1 - %2 [%3s]")
            .arg(QString::fromStdString(file->getArtist()))
            .arg(QString::fromStdString(file->getTitle()))
            .arg(file->getDuration().count());
        playlistWidget_->addItem(entry);
    }
    
    // Highlight current track
    int currentIndex = currentPlaylist->getCurrentIndex();
    if (currentIndex >= 0 && currentIndex < playlistWidget_->count()) {
        playlistWidget_->setCurrentRow(currentIndex);
    }
}

void MainWindow::updateEqualizerSliders() {
    auto equalizer = audioPlayer_->getEqualizer();
    lowGainSlider_->setValue(static_cast<int>(equalizer->getLowGain()));
    midGainSlider_->setValue(static_cast<int>(equalizer->getMidGain()));
    highGainSlider_->setValue(static_cast<int>(equalizer->getHighGain()));
}