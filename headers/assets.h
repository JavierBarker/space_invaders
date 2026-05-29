#ifndef ASSETS_H
#define ASSETS_H

#include "raylib.h"

// Declaramos las variables globales
extern Music musicaFondo;
extern Music musicaMenu;
extern Texture2D texturaNave; // <--- Agregamos esto
extern Sound playsound;
extern Texture2D texturaFondo;
extern Sound sonidoGameOver;
extern Texture2D texturaBordeIz;
extern Texture2D texturaBordeDer;
extern Texture2D texturaFondoJuego;
extern Texture2D texturaFondoLogin;
extern Texture2D texturaFondoMenu;
extern Texture2D texturaFondoLvl;

void CargarAssets();
void ActualizarMusica();
void LimpiarAssets();

#endif