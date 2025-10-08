# MP3 Player - Design e Arquitetura

## Visão Geral
Este projeto implementa um reprodutor de áudio MP3/WAV/OGG com interface gráfica usando Qt6 e C++ moderno.

## Arquitetura

### Padrões de Design Utilizados
- **MVC (Model-View-Controller)**: Separação clara entre modelo, visualização e controle
- **Strategy**: Para diferentes formatos de arquivo de áudio
- **Observer**: Para notificações de mudança de estado do player
- **Factory**: Para criação de objetos AudioFile
- **Singleton**: Para gerenciamento de recursos de áudio

### Estrutura de Diretórios


### Principais Componentes

#### Model (Domínio)
- `AudioFile`: Classe base abstrata para arquivos de áudio
- `MP3File`: Implementação específica para MP3 com suporte a metadata ID3
- `Playlist`: Gerenciamento de listas de reprodução
- `Equalizer`: Equalizador de 3 bandas com presets

#### Service (Serviços)
- `AudioPlayer`: Controlador principal de reprodução de áudio
- `PlaylistManager`: Gerenciador de múltiplas playlists

#### Persistence
- `PlaylistSerializer`: Serialização/desserialização de playlists

#### GUI
- `MainWindow`: Janela principal da aplicação
- `EqualizerDialog`: Diálogo de configuração do equalizador

## Dependências
- Qt6 (Core, Widgets)
- Bibliotecas de áudio: libsndfile, portaudio, mpg123, vorbis
- Compilador C++17 ou superior

## Compilação
```bash
mkdir build
cd build
cmake ..
make