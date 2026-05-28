#ifndef ASSETS_H
#define ASSETS_H

#include "raylib.h"

// Declaramos las variables globales
extern Music musicaFondo;
extern Texture2D texturaNave; // <--- Agregamos esto
extern Sound playsound;
extern Texture2D texturaFondo;
extern Sound sonidoGameOver;

void CargarAssets();
void ActualizarMusica();
void LimpiarAssets();

#endif