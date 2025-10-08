# MP3 Player - Etapa 2: CLI Funcional

## 🎵 Descrição
Reprodutor de áudio MP3 com interface de linha de comando, implementando todos os requisitos da etapa 2.

## 🚀 Funcionalidades Implementadas

### ✅ Domínio e Lógica
- [x] Classe `AudioFile` base abstrata
- [x] `MP3File` com metadata ID3 simulada
- [x] `Playlist` com gerenciamento de faixas
- [x] `Equalizer` de 3 bandas com presets
- [x] `AudioPlayer` com controles de reprodução
- [x] `PlaylistManager` para múltiplas playlists
- [x] `PlaylistSerializer` para salvar/carregar playlists

### ✅ CLI Interativa
- [x] Menu principal com opções numeradas
- [x] Gerenciamento completo de playlists
- [x] Controles de reprodução (play/pause/stop)
- [x] Configuração do equalizador
- [x] Persistência de playlists em formato M3U

### ✅ C++ Moderno
- [x] Smart pointers (`std::shared_ptr`, `std::unique_ptr`)
- [x] STL containers (`std::vector`, `std::string`)
- [x] Tratamento de exceções
- [x] Enum classes para type safety

## 🛠️ Compilação e Execução

### Pré-requisitos
- CMake 3.16+
- Compilador C++17 (GCC, Clang, ou MSVC)

### Compilação
```bash
# Criar diretório de build
mkdir build
cd build

# Configurar projeto
cmake ..

# Compilar
cmake --build .

# Ou usando make diretamente
make

# 🎵 MP3 Player - POO Final Project

## 📋 Descrição
Reprodutor de áudio MP3/WAV/OGG completo desenvolvido em C++ moderno com Qt6, demonstrando os principais conceitos de Programação Orientada a Objetos.

## ✨ Funcionalidades Implementadas

### ✅ Requisitos Obrigatórios
- [x] **Reprodução de áudio**: MP3, WAV, OGG (simulado)
- [x] **Controles**: Play, Pause, Stop
- [x] **Playlist**: Criação, edição, navegação
- [x] **Metadata**: ID3 tags (artista, título, álbum, duração)
- [x] **Equalizador**: 3 bandas (Baixo, Médio, Agudo) com presets
- [x] **Persistência**: Salvar/recuperar playlists (formato M3U)

### 🎯 Conceitos POO Aplicados
- **Encapsulamento**: Classes com interface pública bem definida
- **Herança**: `MP3File extends AudioFile`
- **Polimorfismo`: Métodos virtuais para diferentes formatos de áudio
- **Composição**: `AudioPlayer` contém `Equalizer` e `Playlist`
- **Smart Pointers**: `std::shared_ptr`, `std::unique_ptr`
- **STL**: `std::vector`, `std::string`, `std::chrono`
- **Tratamento de Exceções**: Blocos try-catch em operações críticas

## 🛠️ Build e Execução

### Pré-requisitos
- **CMake 3.16+**
- **Qt6** (Core, Widgets)
- **Compilador C++17** (GCC 7+, Clang 5+, MSVC 2017+)

### Linux (Ubuntu/Debian)
```bash
# Instalar dependências
sudo apt update
sudo apt install build-essential cmake qt6-base-dev

# Build
mkdir build && cd build
cmake ..
make -j4

# Executar
./mp3player