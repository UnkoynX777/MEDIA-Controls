# 🎬 Media Controls Global Shortcuts

> Controle sua reprodução de mídia globalmente no Windows com atalhos personalizados e alta performance.

Desenvolvido por **[UnkoynX777](https://github.com/UnkoynX777)**.

---

## 📋 Sobre o Projeto

O **Media Controls** é uma aplicação standalone robusta escrita em C++ moderno (C++17) que utiliza a API do Windows (Hooks) para permitir o controle de players de mídia (Spotify, VLC, YouTube no navegador, etc.) mesmo quando eles não estão em foco.

Diferente das teclas de mídia padrões, este projeto permite **configuração total** dos atalhos, integração com a bandeja do sistema (Tray Icon) e detecção inteligente de players.

## ✨ Funcionalidades

- **🎹 Atalhos Globais**: Controle sua música de qualquer lugar, mesmo dentro de jogos em tela cheia.
- **⚙️ Totalmente Configurável**: Interface gráfica integrada para alterar os atalhos facilmente.
- **🚀 Leve e Rápido**: Escrito em C++ nativo, consumo de memória insignificante.
- **Tray Icon**: Menu na bandeja do sistema para acesso rápido às configurações ou pausar o serviço.
- **Smart Control**: Utiliza `WM_APPCOMMAND` para compatibilidade máxima com players modernos.
- **Persistência**: Suas configurações são salvas automaticamente em `config.ini`.

## ⌨️ Atalhos Padrão

| Ação | Atalho Padrão |
| :--- | :--- |
| **Play / Pause** | `Alt` + `W` |
| **Próximo** | `Alt` + `E` |
| **Anterior** | `Alt` + `Q` |
| **Aumentar Volume** | `Alt` + `Seta Cima` |
| **Diminuir Volume** | `Alt` + `Seta Baixo` |

> *Você pode alterar qualquer atalho clicando no ícone da bandeja e selecionando "Settings".*

## 🛠️ Como Compilar

### Pré-requisitos
- **CMake** (3.10 ou superior)
- Compilador C++ (MSVC / Visual Studio recomendado ou MinGW)

### Passo a Passo

1. Clone o repositório:
   ```bash
   git clone https://github.com/UnkoynX777/MEDIA-Controls.git
   cd MEDIA-Controls
   ```

2. Execute o script de build automático (Windows):
   ```cmd
   build.bat
   ```

   *Ou compile manualmente:*
   ```bash
   mkdir build && cd build
   cmake ..
   cmake --build . --config Release
   ```

3. O executável `MediaControls.exe` será gerado na pasta `build/Release`.

## 🚀 Como Usar

1. Execute o `MediaControls.exe`.
2. Um ícone aparecerá na bandeja do sistema (perto do relógio).
3. Use os atalhos definidos para controlar seu áudio.
4. Clique com o botão direito no ícone para abrir as **Configurações** ou **Sair**.

## 💻 Tecnologias

- **C++17**
- **Windows API** (Win32, Hooks, GDI)
- **CMake**

## 📄 Licença

Este projeto é livre para uso e estudos. Sinta-se à vontade para contribuir!

---
Feito com 💜 por [UnkoynX7](https://github.com/UnkoynX777)
