#include "headers/assets.h"

Music musicaFondo;
Music musicaMenu;
Texture2D texturaNave;
Sound playsound;
Texture2D texturaFondo;
Sound sonidoGameOver;
Texture2D texturaBordeDer;
Texture2D texturaBordeIz;
Texture2D texturaFondoJuego;
Texture2D texturaFondoLogin;
Texture2D texturaFondoMenu;
Texture2D texturaFondoLvl;

void CargarAssets() {
    musicaFondo = LoadMusicStream("resources/soundtrack.mp3");
    if (musicaFondo.stream.buffer != nullptr) {
        SetMusicVolume(musicaFondo, 0.8f);
        TraceLog(LOG_INFO, ">>> MUSICA CARGADA CORRECTAMENTE");
    } else {
        TraceLog(LOG_WARNING, ">>> ERROR: NO SE ENCONTRO EL ARCHIVO DE MUSICA");
    }

    musicaMenu = LoadMusicStream("resources/Menu.mp3");
    if (musicaMenu.stream.buffer != nullptr) {
        SetMusicVolume(musicaMenu, 0.7f);
    }


    texturaNave = LoadTexture("resources/nave.png");
    playsound = LoadSound("resources/playsound.wav");
    texturaFondo = LoadTexture("resources/fondo.png");
    sonidoGameOver = LoadSound("resources/gameover.wav");
    texturaBordeDer = LoadTexture("resources/bordes_iz.jpg");
    texturaBordeIz = LoadTexture("resources/bordes_der.jpg");
    texturaFondoJuego = LoadTexture("resources/fondo.png");
    texturaFondoLogin = LoadTexture("resources/bcklog.png");
    texturaFondoMenu = LoadTexture("resources/fondomenu.jpg");
    texturaFondoLvl = LoadTexture("resources/fondolvl.jpg");
}

void ActualizarMusica() {
    if (musicaFondo.stream.buffer != nullptr) {
        UpdateMusicStream(musicaFondo);
    }
    if (musicaMenu.stream.buffer != nullptr) {
        UpdateMusicStream(musicaMenu);
    }
}

void LimpiarAssets() {
    if (musicaFondo.stream.buffer != nullptr) {
        UnloadMusicStream(musicaFondo);
        UnloadMusicStream(musicaMenu);
        UnloadTexture(texturaNave);
        UnloadSound(playsound);
        UnloadSound(sonidoGameOver);
        UnloadTexture(texturaBordeDer);
        UnloadTexture(texturaBordeIz);
        UnloadTexture(texturaFondoJuego);
        UnloadTexture(texturaFondoLogin);
        UnloadTexture(texturaFondoMenu);
        UnloadTexture(texturaFondoLvl);
    }
}