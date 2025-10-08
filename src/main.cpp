#include <QApplication>
#include <QMainWindow>
#include "gui/MainWindow.h"
#include <iostream>
#include <memory>

int main(int argc, char *argv[]) {
    // Check if CLI mode is requested
    if (argc > 1 && std::string(argv[1]) == "cli") {
        std::cout << "CLI mode not available in GUI version. Use previous build." << std::endl;
        return 0;
    }
    
    // GUI mode
    QApplication app(argc, argv);
    
    // Set application properties
    app.setApplicationName("MP3 Player");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("POO-UFPB");
    
    try {
        MainWindow window;
        window.show();
        
        std::cout << "MP3 Player GUI started successfully!" << std::endl;
        
        return app.exec();
        
    } catch (const std::exception& e) {
        std::cerr << "Failed to start application: " << e.what() << std::endl;
        return 1;
    }
}