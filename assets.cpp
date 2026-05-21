#include "headers/assets.h"

Music musicaFondo;
Texture2D texturaNave;
Sound playsound;
Texture2D texturaFondo;
Sound sonidoGameOver;

void CargarAssets() {
    musicaFondo = LoadMusicStream("resources/musica.mp3");
    if (musicaFondo.stream.buffer != nullptr) {
        PlayMusicStream(musicaFondo);
        SetMusicVolume(musicaFondo, 0.8f);
        TraceLog(LOG_INFO, ">>> MUSICA CARGADA CORRECTAMENTE");
    } else {
        TraceLog(LOG_WARNING, ">>> ERROR: NO SE ENCONTRO EL ARCHIVO DE MUSICA");
    }

    texturaNave = LoadTexture("resources/nave.png");
    playsound = LoadSound("resources/playsound.wav");
    texturaFondo = LoadTexture("resources/fondo.png");
    sonidoGameOver = LoadSound("resources/gameover.wav");
}

void ActualizarMusica() {
    // Solo actualizamos si hay algo que actualizar
    if (musicaFondo.stream.buffer != nullptr) {
        UpdateMusicStream(musicaFondo);
    }
}

void LimpiarAssets() {
    if (musicaFondo.stream.buffer != nullptr) {
        UnloadMusicStream(musicaFondo);
        UnloadTexture(texturaNave);
        UnloadSound(playsound);
        UnloadSound(sonidoGameOver);
    }
}