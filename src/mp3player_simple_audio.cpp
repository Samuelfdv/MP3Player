#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QListWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QProcess>
#include <QDir>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include <iostream>

class SimpleAudioPlayer : public QMainWindow {
    Q_OBJECT

public:
    SimpleAudioPlayer() {
        setupUI();
        setWindowTitle("MP3 Player - Reprodução de Áudio");
        setMinimumSize(500, 400);
    }

private slots:
    void onPlayClicked() {
        if (playlistWidget->currentItem()) {
            QString fileName = playlistWidget->currentItem()->text();
            QString filePath = filePaths[fileName];
            
            if (!filePath.isEmpty()) {
                playWithExternalPlayer(filePath);
                statusLabel->setText("Tocando: " + fileName);
            }
        } else {
            QMessageBox::information(this, "Aviso", "Selecione uma música da playlist!");
        }
    }

    void onAddFilesClicked() {
        QStringList files = QFileDialog::getOpenFileNames(
            this, "Selecionar Arquivos de Áudio", QDir::homePath(), 
            "Arquivos de Áudio (*.mp3 *.wav *.ogg *.m4a *.flac)"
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

    void onPlaylistDoubleClicked(QListWidgetItem* item) {
        QString fileName = item->text();
        QString filePath = filePaths[fileName];
        
        if (!filePath.isEmpty()) {
            playWithExternalPlayer(filePath);
            statusLabel->setText("Tocando: " + fileName);
        }
    }

private:
    void setupUI() {
        QWidget* centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);
        
        QVBoxLayout* layout = new QVBoxLayout(centralWidget);
        
        // Título
        QLabel* titleLabel = new QLabel("🎵 MP3 Player - Reprodução de Áudio", this);
        titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #2c3e50; padding: 10px;");
        layout->addWidget(titleLabel);
        
        // Status
        statusLabel = new QLabel("Pronto para tocar música!", this);
        statusLabel->setStyleSheet("font-size: 14px; color: #27ae60; padding: 5px;");
        layout->addWidget(statusLabel);
        
        // Playlist
        QLabel* playlistLabel = new QLabel("Playlist (clique 2x para tocar):", this);
        layout->addWidget(playlistLabel);
        
        playlistWidget = new QListWidget(this);
        playlistWidget->setMinimumHeight(250);
        layout->addWidget(playlistWidget);
        
        // Controles
        QHBoxLayout* controlsLayout = new QHBoxLayout();
        
        QPushButton* playButton = new QPushButton("▶ Reproduzir", this);
        QPushButton* addButton = new QPushButton("➕ Add Músicas", this);
        
        QString buttonStyle = "QPushButton { padding: 12px; font-size: 14px; margin: 5px; }";
        playButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #27ae60; color: white; }");
        addButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #3498db; color: white; }");
        
        controlsLayout->addWidget(playButton);
        controlsLayout->addWidget(addButton);
        
        layout->addLayout(controlsLayout);
        
        // Informação
        QLabel* infoLabel = new QLabel(
            "💡 Como usar:\n"
            "1. Clique em 'Add Músicas' e selecione arquivos MP3/WAV do seu computador\n"
            "2. Clique 2x em qualquer música para reproduzir\n"
            "3. Ou selecione e clique em 'Reproduzir'", 
            this
        );
        infoLabel->setStyleSheet("font-size: 12px; color: #7f8c8d; padding: 10px; background-color: #f8f9fa; border-radius: 5px;");
        infoLabel->setWordWrap(true);
        layout->addWidget(infoLabel);
        
        // Conectar sinais
        connect(playButton, &QPushButton::clicked, this, &SimpleAudioPlayer::onPlayClicked);
        connect(addButton, &QPushButton::clicked, this, &SimpleAudioPlayer::onAddFilesClicked);
        connect(playlistWidget, &QListWidget::itemDoubleClicked, this, &SimpleAudioPlayer::onPlaylistDoubleClicked);
        
        std::cout << "==========================================" << std::endl;
        std::cout << "🎵 MP3 Player - PRONTO PARA USAR!" << std::endl;
        std::cout << "==========================================" << std::endl;
    }

    void playWithExternalPlayer(const QString& filePath) {
        std::cout << "🎵 Iniciando reprodução: " << filePath.toStdString() << std::endl;
        
        #ifdef _WIN32
            // No Windows, usar start para abrir com programa padrão
            QProcess::startDetached("cmd", QStringList() << "/c" << "start" << "\"\"" << filePath);
        #else
            // No Linux/Mac
            QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
        #endif
        
        QMessageBox::information(this, "Reproduzindo", 
            "Música sendo reproduzida!\n\n"
            "Arquivo: " + QFileInfo(filePath).fileName() +
            "\n\nO arquivo será aberto no player padrão do seu sistema.");
    }

    QLabel* statusLabel;
    QListWidget* playlistWidget;
    QMap<QString, QString> filePaths;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    SimpleAudioPlayer window;
    window.show();
    
    return app.exec();
}

#include "mp3player_simple_audio.moc"
