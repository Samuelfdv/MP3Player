#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QListWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QSlider>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>
#include <iostream>

class RealAudioPlayer : public QMainWindow {
    Q_OBJECT

public:
    RealAudioPlayer() {
        setupUI();
        setupAudio();
        setWindowTitle("MP3 Player - Áudio Real");
        setMinimumSize(500, 400);
    }

private slots:
    void onPlayClicked() {
        if (playlistWidget->currentItem()) {
            QString fileName = playlistWidget->currentItem()->text();
            QString filePath = filePaths[fileName];
            
            if (!filePath.isEmpty()) {
                player->setSource(QUrl::fromLocalFile(filePath));
                audioOutput->setVolume(volume);
                player->play();
                statusLabel->setText("Tocando: " + fileName);
                std::cout << "🎵 Tocando: " << filePath.toStdString() << std::endl;
            }
        } else {
            QMessageBox::information(this, "Aviso", "Selecione uma música da playlist!");
        }
    }

    void onPauseClicked() {
        player->pause();
        statusLabel->setText("Pausado");
    }

    void onStopClicked() {
        player->stop();
        statusLabel->setText("Parado");
    }

    void onAddFilesClicked() {
        QStringList files = QFileDialog::getOpenFileNames(
            this, "Selecionar Arquivos de Áudio", "", 
            "Arquivos de Áudio (*.mp3 *.wav *.ogg *.m4a)"
        );
        
        if (!files.isEmpty()) {
            for (const QString& file : files) {
                QString fileName = QFileInfo(file).fileName();
                playlistWidget->addItem(fileName);
                filePaths[fileName] = file;
                std::cout << "✅ Adicionado: " << file.toStdString() << std::endl;
            }
            statusLabel->setText("Adicionadas " + QString::number(files.size()) + " músicas");
        }
    }

    void onVolumeChanged(int value) {
        volume = value / 100.0f;
        audioOutput->setVolume(volume);
        statusLabel->setText("Volume: " + QString::number(value) + "%");
    }

    void onPlaylistDoubleClicked(QListWidgetItem* item) {
        QString fileName = item->text();
        QString filePath = filePaths[fileName];
        
        if (!filePath.isEmpty()) {
            player->setSource(QUrl::fromLocalFile(filePath));
            audioOutput->setVolume(volume);
            player->play();
            statusLabel->setText("Tocando: " + fileName);
            std::cout << "🎵 Tocando: " << filePath.toStdString() << std::endl;
        }
    }

private:
    void setupUI() {
        QWidget* centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);
        
        QVBoxLayout* layout = new QVBoxLayout(centralWidget);
        
        // Título
        QLabel* titleLabel = new QLabel("🎵 MP3 Player - ÁUDIO REAL", this);
        titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #2c3e50; padding: 10px;");
        layout->addWidget(titleLabel);
        
        // Status
        statusLabel = new QLabel("Pronto para tocar música real!", this);
        statusLabel->setStyleSheet("font-size: 14px; color: #27ae60; padding: 5px;");
        layout->addWidget(statusLabel);
        
        // Playlist
        QLabel* playlistLabel = new QLabel("Playlist (clique 2x para tocar):", this);
        layout->addWidget(playlistLabel);
        
        playlistWidget = new QListWidget(this);
        playlistWidget->setMinimumHeight(200);
        layout->addWidget(playlistWidget);
        
        // Controles
        QHBoxLayout* controlsLayout = new QHBoxLayout();
        
        playButton = new QPushButton("▶ Play", this);
        pauseButton = new QPushButton("⏸ Pause", this);
        stopButton = new QPushButton("⏹ Stop", this);
        addButton = new QPushButton("➕ Add Músicas", this);
        
        QString buttonStyle = "QPushButton { padding: 10px; font-size: 14px; margin: 2px; }";
        playButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #27ae60; color: white; }");
        pauseButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #f39c12; color: white; }");
        stopButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #e74c3c; color: white; }");
        addButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #3498db; color: white; }");
        
        controlsLayout->addWidget(playButton);
        controlsLayout->addWidget(pauseButton);
        controlsLayout->addWidget(stopButton);
        controlsLayout->addWidget(addButton);
        
        layout->addLayout(controlsLayout);
        
        // Volume
        QHBoxLayout* volumeLayout = new QHBoxLayout();
        volumeLayout->addWidget(new QLabel("🔊 Volume:", this));
        QSlider* volumeSlider = new QSlider(Qt::Horizontal, this);
        volumeSlider->setRange(0, 100);
        volumeSlider->setValue(80);
        volumeLayout->addWidget(volumeSlider);
        layout->addLayout(volumeLayout);
        
        // Informação
        QLabel* infoLabel = new QLabel("💡 Dica: Adicione arquivos MP3, WAV ou OGG do seu computador", this);
        infoLabel->setStyleSheet("font-size: 12px; color: #7f8c8d; padding: 10px;");
        layout->addWidget(infoLabel);
        
        // Conectar sinais
        connect(playButton, &QPushButton::clicked, this, &RealAudioPlayer::onPlayClicked);
        connect(pauseButton, &QPushButton::clicked, this, &RealAudioPlayer::onPauseClicked);
        connect(stopButton, &QPushButton::clicked, this, &RealAudioPlayer::onStopClicked);
        connect(addButton, &QPushButton::clicked, this, &RealAudioPlayer::onAddFilesClicked);
        connect(volumeSlider, &QSlider::valueChanged, this, &RealAudioPlayer::onVolumeChanged);
        connect(playlistWidget, &QListWidget::itemDoubleClicked, this, &RealAudioPlayer::onPlaylistDoubleClicked);
        
        // Conectar sinais do player
        connect(player, &QMediaPlayer::playbackStateChanged, this, &RealAudioPlayer::onPlaybackStateChanged);
        connect(player, &QMediaPlayer::errorOccurred, this, &RealAudioPlayer::onPlayerError);
    }

    void setupAudio() {
        audioOutput = new QAudioOutput(this);
        player = new QMediaPlayer(this);
        player->setAudioOutput(audioOutput);
        
        std::cout << "✅ Sistema de áudio REAL inicializado!" << std::endl;
        std::cout << "📁 Formatos suportados: MP3, WAV, OGG, M4A, etc." << std::endl;
    }

    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state) {
        switch (state) {
            case QMediaPlayer::PlayingState:
                std::cout << "🔊 Estado: TOCANDO" << std::endl;
                break;
            case QMediaPlayer::PausedState:
                std::cout << "⏸️ Estado: PAUSADO" << std::endl;
                break;
            case QMediaPlayer::StoppedState:
                std::cout << "⏹️ Estado: PARADO" << std::endl;
                break;
        }
    }

    void onPlayerError(QMediaPlayer::Error error, const QString& errorString) {
        std::cout << "❌ Erro no player: " << errorString.toStdString() << std::endl;
        QMessageBox::warning(this, "Erro de Áudio", 
            "Erro ao reproduzir arquivo:\n" + errorString +
            "\n\nCertifique-se de que o arquivo não está corrompido e é um formato suportado.");
    }

    QLabel* statusLabel;
    QListWidget* playlistWidget;
    QPushButton* playButton;
    QPushButton* pauseButton;
    QPushButton* stopButton;
    QPushButton* addButton;
    
    QMediaPlayer* player;
    QAudioOutput* audioOutput;
    QMap<QString, QString> filePaths;
    float volume = 0.8f;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    RealAudioPlayer window;
    window.show();
    
    std::cout << "==========================================" << std::endl;
    std::cout << "🎵 MP3 Player - REPRODUÇÃO REAL DE ÁUDIO" << std::endl;
    std::cout << "✅ Interface gráfica funcionando!" << std::endl;
    std::cout << "✅ Sistema de áudio REAL inicializado!" << std::endl;
    std::cout << "✅ Play/Pause/Stop funcionais" << std::endl;
    std::cout << "✅ Playlist com clique duplo" << std::endl;
    std::cout << "✅ Controle de volume real" << std::endl;
    std::cout << "✅ Suporte a MP3, WAV, OGG, M4A" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "💡 INSTRUÇÕES:" << std::endl;
    std::cout << "1. Clique em 'Add Músicas'" << std::endl;
    std::cout << "2. Selecione arquivos de áudio do seu PC" << std::endl;
    std::cout << "3. Clique 2x na música ou use os botões" << std::endl;
    std::cout << "==========================================" << std::endl;
    
    return app.exec();
}

#include "mp3player_real_audio.moc"