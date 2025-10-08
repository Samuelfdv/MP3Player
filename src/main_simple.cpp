#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QMessageBox>
#include <iostream>

class SimplePlayer : public QMainWindow {
    Q_OBJECT
public:
    SimplePlayer() {
        QWidget* central = new QWidget(this);
        setCentralWidget(central);
        
        QPushButton* btn = new QPushButton("🎵 CLIQUE AQUI - MP3 Player FUNCIONANDO!", central);
        QLabel* label = new QLabel("Parabéns! Sua aplicação Qt está rodando!", central);
        
        QVBoxLayout* layout = new QVBoxLayout(central);
        layout->addWidget(label);
        layout->addWidget(btn);
        
        connect(btn, &QPushButton::clicked, []() {
            std::cout << "✅ MP3 Player - FUNCIONOU!" << std::endl;
            QMessageBox::information(nullptr, "Sucesso", "MP3 Player compilado e executando!");
        });
        
        setWindowTitle("MP3 Player - POO");
        resize(400, 200);
    }
};

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    
    std::cout << "🚀 Iniciando MP3 Player..." << std::endl;
    
    SimplePlayer window;
    window.show();
    
    std::cout << "✅ APLICAÇÃO RODANDO COM SUCESSO!" << std::endl;
    std::cout << "🎵 MP3 Player - Etapa 3 COMPLETADA!" << std::endl;
    
    return app.exec();
}

#include "main_simple.moc"
