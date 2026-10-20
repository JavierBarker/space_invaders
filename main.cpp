#include "raylib.h"
#include "./headers/SpaceInvaders.h"
#include "./headers/assets.h"
#include "./apis/ApiClient.h"
#include "./apis/GameApiConfig.h"
#include <string>
#include <iostream>

int main()
{

    bool programaEjecutandose = true;

    InitAudioDevice();

    ApiClient apiClient(GameApiConfig::BASE_URL, GameApiConfig::API_KEY, GameApiConfig::CODIGO_JUEGO);
    UsuarioApi usuarioApi;
    PartidaApi partidaApi;

    while (programaEjecutandose)
    {
        InitWindow(0, 0, "SPACE INVADERS");
        SetTargetFPS(60);
        SetWindowState(FLAG_WINDOW_RESIZABLE);
        MaximizeWindow();
        CargarAssets();
        PlayMusicStream(musicaMenu);

        // ==================== PANTALLA SPLASH ====================
        // Variables de transición del splash
        {
            float tiempoSplash = 0.0f; // Controla el tiempo transcurrido
            float durFadeIn = 1.2f;    // Duración de aparición
            float durHold = 1.5f;      // Duración que se mantiene
            float durFadeOut = 1.2f;   // Duración de desaparición
            float durTotal = durFadeIn + durHold + durFadeOut;

            // BUCLE SPLASH: Se ejecuta hasta que termina el tiempo O se cierra ventana
            while (!WindowShouldClose() && tiempoSplash < durTotal)
            {
                ActualizarMusica();
                tiempoSplash += GetFrameTime();

                int sw = GetScreenWidth();
                int sh = GetScreenHeight();

                float alphaLogo = 0.0f;
                if (tiempoSplash < durFadeIn)
                    alphaLogo = tiempoSplash / durFadeIn;
                else if (tiempoSplash < durFadeIn + durHold)
                    alphaLogo = 1.0f;
                else
                    alphaLogo = 1.0f - (tiempoSplash - durFadeIn - durHold) / durFadeOut;

                float alphaFondo = 0.0f;
                if (tiempoSplash > durFadeIn + durHold)
                    alphaFondo = (tiempoSplash - durFadeIn - durHold) / durFadeOut;

                alphaLogo = alphaLogo < 0.0f ? 0.0f : (alphaLogo > 1.0f ? 1.0f : alphaLogo);
                alphaFondo = alphaFondo < 0.0f ? 0.0f : (alphaFondo > 1.0f ? 1.0f : alphaFondo);

                unsigned char aLogo = (unsigned char)(alphaLogo * 255.0f);
                unsigned char aFondo = (unsigned char)(alphaFondo * 255.0f);

                BeginDrawing();
                ClearBackground(BLACK);

                DrawTexturePro(
                    texturaFondoLogin,
                    {0.0f, 0.0f, (float)texturaFondoLogin.width, (float)texturaFondoLogin.height},
                    {0.0f, 0.0f, (float)sw, (float)sh},
                    {0.0f, 0.0f}, 0.0f,
                    {255, 255, 255, aFondo});

                int fontSize1 = 72;
                const char *titulo = "SPACE INVADERS";
                int anchoT = MeasureText(titulo, fontSize1);
                DrawText(titulo, sw / 2 - anchoT / 2, sh / 2 - 80, fontSize1, {255, 220, 0, aLogo});

                int fontSize2 = 28;
                const char *sub = "GALAGA EDITION";
                int anchoS = MeasureText(sub, fontSize2);
                DrawText(sub, sw / 2 - anchoS / 2, sh / 2 + 10, fontSize2, {180, 180, 255, aLogo});

                EndDrawing();
            }
        }

        // ==================== PANTALLA LOGIN ====================
        // Variables de transición del login
        std::string usuario = "";         // DONDE SE GUARDA el texto del usuario
        std::string contrasena = "";      // DONDE SE GUARDA la contraseña
        bool ingresandoUsuario = true;    // true = campo usuario activo, false = campo contraseña activo
        bool loginExitoso = false;        // CONDICIÓN para pasar al menú
        bool mostrarError = false;        // CONDICIÓN para mostrar mensaje de error
        float tiempoError = 0;            // Controla cuánto tiempo se ve el error
        bool salirDelLogin = false;       // CONDICIÓN para salir del login (por ESC)
        std::string mensajeErrorApi = ""; // TEXTO del mensaje de error

        // BUCLE LOGIN: Se ejecuta mientras NO haya login exitoso Y NO se cierre con ESC
        while (!WindowShouldClose() && !loginExitoso && !salirDelLogin)
        {
            ActualizarMusica();
            float deltaTime = GetFrameTime();

            // ========== FUNCIONALIDAD TECLA ESC ==========
            // SOLO desde el login se puede cerrar el programa con ESC
            if (IsKeyPressed(KEY_ESCAPE))
            {
                // apiClient.cerrarSesion(); // Cierra sesión antes de salir
                salirDelLogin = true;         // CONDICIÓN para volver al login
                programaEjecutandose = false; // Esto cierra el programa completamente
                break;
            }

            // ========== GESTIÓN DE MENSAJES DE ERROR ==========
            // Muestra error por 2 segundos y luego desaparece
            if (mostrarError)
            {
                tiempoError += deltaTime;
                if (tiempoError >= 2.0f)
                {
                    mostrarError = false; // Oculta el error después de 2 segundos
                    tiempoError = 0;
                }
            }

            // ========== CAPTURA DE TEXTO EN LOGIN ==========
            // 1. CAPTURA: Obtiene las teclas presionadas
            int key = GetCharPressed();
            while (key > 0)
            {
                if (ingresandoUsuario)
                {
                    // Guarda el texto en variable 'usuario'
                    if (usuario.length() < 20 && key >= 32 && key <= 125) // Max 20 caracteres para usuario
                        usuario += (char)key;
                }
                else
                {
                    // Guarda el texto en variable 'contraseña'
                    if (contrasena.length() < 30 && key >= 32 && key <= 125) // Max 30 caracteres para contraseña
                        contrasena += (char)key;
                }
                key = GetCharPressed();
            }

            // 2. ========== FUNCIONALIDAD PARA BORRAR TEXTO CON BACKSPACE ==========
            if (IsKeyPressed(KEY_BACKSPACE))
            {
                if (ingresandoUsuario && !usuario.empty())
                    usuario.pop_back(); // Borra el último carácter del usuario
                else if (!ingresandoUsuario && !contrasena.empty())
                    contrasena.pop_back(); // Borra el último carácter de la contraseña
            }

            // 3. ========== FUNCIONALIDAD PARA ALTERNAR ENTRE CAMPOS CON TAB ==========
            if (IsKeyPressed(KEY_TAB))
            {
                ingresandoUsuario = !ingresandoUsuario; // Alterna entre usuario y contraseña
            }

            // 4. VALIDACIÓN: Tecla ENTER
            if (IsKeyPressed(KEY_ENTER))
            {
                // if (ingresandoUsuario)
                // {
                //     if (!usuario.empty())
                //     {
                //         ingresandoUsuario = false;
                //     }
                //     else
                //     {
                //         mostrarError = true;
                //         tiempoError = 0;
                //         mensajeErrorApi = "Ingrese usuario antes de continuar.";
                //     }
                // }
                // else
                // {
                //     if (!contrasena.empty())
                //     {
                //         if (apiClient.loginJugador(usuario, contrasena, usuarioApi, mensajeErrorApi))
                //         {
                //             loginExitoso = true;
                //             mostrarError = false;
                //         }
                //         else
                //         {
                //             mostrarError = true;
                //             tiempoError = 0;
                //             usuario = "";
                //             contrasena = "";
                //             ingresandoUsuario = true;
                //         }
                //     }
                //     else
                //     {
                //         mostrarError = true;
                //         tiempoError = 0;
                //         mensajeErrorApi = "Ingrese contraseña antes de continuar.";
                //     }
                // }

                // VALIDACIÓN para pasar de usuario a contraseña
                // VALIDACIÓN para pasar de login a menú
                loginExitoso = true; // TEMPORAL: Siempre exitoso
                mostrarError = false;
            }

            auto DrawTextShadow = [](const char *txt, int x, int y, int size, Color color)
            {
                DrawText(txt, x + 2, y + 2, size, {0, 0, 0, 200});
                DrawText(txt, x, y, size, color);
            };

            BeginDrawing();
            ClearBackground(BLACK);
            int screenWidth = GetScreenWidth();
            int screenHeight = GetScreenHeight();
            DrawTexturePro(
                texturaFondoLogin,
                {0.0f, 0.0f, (float)texturaFondoLogin.width, (float)texturaFondoLogin.height},
                {0.0f, 0.0f, (float)screenWidth, (float)screenHeight},
                {0.0f, 0.0f}, 0.0f, WHITE);

            int currentWidth = GetScreenWidth();

            int fontSizeTitulo = 50;
            int anchoTitulo = MeasureText("SPACE INVADERS", fontSizeTitulo);
            DrawTextShadow("SPACE INVADERS", currentWidth / 2 - anchoTitulo / 2, 80, fontSizeTitulo, YELLOW); // Título

            int fontSizeSub = 30;
            int anchoSub = MeasureText("LOGIN SYSTEM", fontSizeSub);
            DrawTextShadow("LOGIN SYSTEM", currentWidth / 2 - anchoSub / 2, 150, fontSizeSub, LIGHTGRAY); // Subtítulo

            int marcoAncho = 500;
            int marcoAlto = 180;
            DrawRectangleLines(currentWidth / 2 - marcoAncho / 2, 220, marcoAncho, marcoAlto, YELLOW);

            DrawTextShadow("USUARIO:", currentWidth / 2 - 220, 260, 25, WHITE); // Label usuario
            DrawRectangle(currentWidth / 2 - 100, 255, 300, 35, DARKGRAY);
            DrawRectangleLines(currentWidth / 2 - 100, 255, 300, 35, ingresandoUsuario ? YELLOW : GRAY);
            DrawTextShadow(usuario.c_str(), currentWidth / 2 - 90, 260, 25, WHITE);
            if (ingresandoUsuario && ((int)(GetTime() * 2) % 2 == 0))
                DrawText("_", currentWidth / 2 - 90 + MeasureText(usuario.c_str(), 25), 260, 25, YELLOW);

            DrawTextShadow("CONTRASENA:", currentWidth / 2 - 220, 320, 25, WHITE); // Label contraseña
            DrawRectangle(currentWidth / 2 - 100, 315, 300, 35, DARKGRAY);
            DrawRectangleLines(currentWidth / 2 - 100, 315, 300, 35, !ingresandoUsuario ? YELLOW : GRAY);

            // Muestra la CONTRASEÑA como ASTERISCOS (*)
            std::string passOculta;
            passOculta.assign(contrasena.length(), '*'); // Reemplaza cada letra con *
            DrawTextShadow(passOculta.c_str(), currentWidth / 2 - 90, 320, 25, WHITE);

            // Cursor parpadeante (muestra "_" cada medio segundo)
            if (!ingresandoUsuario && ((int)(GetTime() * 2) % 2 == 0))
                DrawText("_", currentWidth / 2 - 90 + MeasureText(passOculta.c_str(), 25), 320, 25, YELLOW);

            DrawTextShadow("TAB - Cambiar campo", currentWidth / 2 - 180, 420, 15, LIGHTGRAY);            // Instrucción
            DrawTextShadow("ENTER - Siguiente/Login", currentWidth / 2 - 170, 440, 15, LIGHTGRAY);        // Instrucción
            DrawTextShadow("F11 - Pantalla completa", currentWidth / 2 - 160, 460, 15, LIGHTGRAY);        // Instrucción
            DrawTextShadow("ESC - Cerrar programa", currentWidth / 2 - 150, 480, 15, {255, 80, 80, 255}); // Instrucción (en rojo)

            // MENSAJE DE ERROR (aparece cuando mostrarError = true)
            if (mostrarError)
            {
                const char *errorText = mensajeErrorApi.empty() ? "! CREDENCIALES INCORRECTAS !" : mensajeErrorApi.c_str();
                int anchoError = MeasureText(errorText, 20);
                DrawTextShadow(errorText, currentWidth / 2 - anchoError / 2, 520, 20, RED);
            }

            EndDrawing();
        }

        // ========== VALIDACIÓN PARA PASAR AL MENÚ ==========
        // CONDICIÓN: loginExitoso true Y programaEjecutandose true
        if (loginExitoso && programaEjecutandose)
        {
            if (!IsMusicStreamPlaying(musicaMenu))
            {
                PlayMusicStream(musicaMenu);
            }
            float opacidadFondo = 0.0f;
            // int tokens = usuarioApi.saldoTokens;
            int tokens = 45;

            // Variables de transición del menú
            bool enMenu = true;
            bool tokensAgotados = false;
            bool salirAlLogin = false;

            // Consultar ranking al entrar al menú
            std::vector<RankingItem> ranking;
            std::string mensajeErrorRanking = "";
            // apiClient.consultarRanking(ranking, mensajeErrorRanking);

            while (enMenu && !WindowShouldClose() && !salirAlLogin)
            {
                ActualizarMusica();
                int opcionSeleccionada = 0;

                // Variables del sub-bucle de opciones del menú
                bool enJuego = false;
                bool mostrarMensajeError = false;
                float tiempoErrorMenu = 0;

                Color COLOR_RETRO_AMARILLO = {255, 255, 100, 255};
                Color COLOR_RETRO_VERDE = {100, 255, 100, 255};
                Color COLOR_RETRO_ROJO = {255, 80, 80, 255};

                // Cambiar título de la ventana existente
                SetWindowTitle("SPACE INVADERS - MENU CLASSIC");
                MaximizeWindow();

                while (!WindowShouldClose() && !enJuego && !salirAlLogin)
                {
                    ActualizarMusica();
                    if (!IsMusicStreamPlaying(musicaMenu) && !enJuego)
                    {
                        PlayMusicStream(musicaMenu);
                    }
                    float deltaTime = GetFrameTime();
                    int w = GetScreenWidth();
                    int h = GetScreenHeight();
                    if (opacidadFondo < 1.0f)
                    {
                        opacidadFondo += deltaTime * 1.5f;
                        if (opacidadFondo > 1.0f)
                            opacidadFondo = 1.0f; // Asegurar que no pase del límite
                    }
                    // En el menú principal, ESC ahora vuelve al LOGIN (NO cierra el programa)
                    if (IsKeyPressed(KEY_ESCAPE))
                    {
                        salirAlLogin = true;
                        break;
                    }

                    if (mostrarMensajeError)
                    {
                        tiempoErrorMenu += deltaTime;
                        if (tiempoErrorMenu >= 2.0f)
                        {
                            mostrarMensajeError = false;
                            tiempoErrorMenu = 0;
                        }
                    }

                    // Si los tokens se agotaron, solo permitir seleccionar SALIR
                    if (tokens <= 15)
                    {
                        tokensAgotados = true;
                        opcionSeleccionada = 1;
                    }

                    if (!tokensAgotados)
                    {
                        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
                            opcionSeleccionada = (opcionSeleccionada - 1 + 2) % 2;
                        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                            opcionSeleccionada = (opcionSeleccionada + 1) % 2;
                    }

                    // VALIDACIÓN para pasar al JUEGO (cuando selecciona JUGAR y tiene tokens)
                    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
                    {
                        if (opcionSeleccionada == 0 && !tokensAgotados)
                        {
                            if (tokens >= 15) // costo de los tokens para jugar
                            {
                                tokens -= 15;
                                enJuego = true; // CAMBIA A PANTALLA DE JUEGO
                                // Llamar al API para iniciar partida
                                std::string mensajeError = "";
                                // if (apiClient.iniciarPartida(partidaApi, mensajeError, "1.0", GameApiConfig::COSTO_PARTIDA))
                                // {
                                //     // Partida iniciada exitosamente en el servidor
                                //     tokens -= GameApiConfig::COSTO_PARTIDA;
                                //     usuarioApi.saldoTokens = partidaApi.saldoDespues;  // Actualiza saldo con respuesta del API
                                //     enJuego = true;
                                // }
                                // else
                                // {
                                //     // Error al iniciar partida en el servidor
                                //     mensajeErrorApi = "Error al iniciar partida: " + mensajeError;
                                //     mostrarMensajeError = true;
                                // }
                            }
                            else
                            {
                                mostrarMensajeError = true;
                            }
                        }
                        else if (opcionSeleccionada == 1)
                        {
                            salirAlLogin = true; // Esto vuelve al login (NO cierra el programa)
                            break;
                        }
                    }

                    BeginDrawing();
                    ClearBackground(BLACK);
                    Color colorConFade = Fade(WHITE, opacidadFondo);
                    DrawTexturePro(
                        texturaFondoMenu,
                        {0.0f, 0.0f, (float)texturaFondoMenu.width, (float)texturaFondoMenu.height},
                        {0.0f, 0.0f, (float)w, (float)h},
                        {0.0f, 0.0f},
                        0.0f,
                        colorConFade);

                    int currentWidth = GetScreenWidth();
                    int currentHeight = GetScreenHeight();

                    const char *titulo = "SPACE INVADERS";
                    int fontSizeTitulo = 60;
                    int anchoTitulo = MeasureText(titulo, fontSizeTitulo);
                    DrawText(titulo, currentWidth / 2 - anchoTitulo / 2, 80, fontSizeTitulo, COLOR_RETRO_VERDE);
                    DrawText(titulo, currentWidth / 2 - anchoTitulo / 2 + 2, 82, fontSizeTitulo, COLOR_RETRO_AMARILLO);
                    DrawText(titulo, currentWidth / 2 - anchoTitulo / 2, 80, fontSizeTitulo, COLOR_RETRO_VERDE);

                    DrawLine(currentWidth / 2 - 200, 150, currentWidth / 2 + 200, 150, COLOR_RETRO_AMARILLO);

                    const char *opciones[2];
                    if (tokensAgotados)
                    {
                        opciones[0] = "JUGAR (BLOQUEADO)";
                        opciones[1] = "SALIR AL LOGIN";
                    }
                    else
                    {
                        opciones[0] = "> JUGAR <";
                        opciones[1] = "SALIR AL LOGIN";
                    }

                    for (int i = 0; i < 2; i++)
                    {
                        Color colorOpcion;
                        if (tokensAgotados && i == 0)
                        {
                            colorOpcion = DARKGRAY;
                        }
                        else
                        {
                            colorOpcion = (i == opcionSeleccionada) ? COLOR_RETRO_AMARILLO : GRAY;
                        }

                        int sizeTexto = (i == opcionSeleccionada && !(tokensAgotados && i == 0)) ? 35 : 30;
                        int anchoTexto = MeasureText(opciones[i], sizeTexto);

                        if (i == opcionSeleccionada && !(tokensAgotados && i == 0) && (int)(GetTime() * 5) % 2 == 0)
                        {
                            DrawText(opciones[i], currentWidth / 2 - anchoTexto / 2, 250 + i * 70, sizeTexto, COLOR_RETRO_ROJO);
                        }
                        else
                        {
                            DrawText(opciones[i], currentWidth / 2 - anchoTexto / 2, 250 + i * 70, sizeTexto, colorOpcion);
                        }
                    }

                    std::string textoTokens;
                    if (tokensAgotados)
                    {
                        textoTokens = "TOKENS: 0 - GAME OVER";
                    }
                    else
                    {
                        textoTokens = "TOKENS: " + std::to_string(tokens);
                    }

                    int fontSizeTokens = 25;
                    int anchoTokens = MeasureText(textoTokens.c_str(), fontSizeTokens);
                    DrawRectangle(currentWidth - anchoTokens - 25, 25, anchoTokens + 15, 35, DARKGRAY);
                    DrawRectangleLines(currentWidth - anchoTokens - 25, 25, anchoTokens + 15, 35, COLOR_RETRO_AMARILLO);
                    DrawText(textoTokens.c_str(), currentWidth - anchoTokens - 20, 30, fontSizeTokens, tokensAgotados ? RED : COLOR_RETRO_VERDE);

                    DrawCircle(currentWidth - anchoTokens - 35, 42, 8, COLOR_RETRO_AMARILLO);
                    DrawCircle(currentWidth - anchoTokens - 35, 42, 4, GOLD);

                    std::string textoUsuario = std::string("USUARIO: ") + usuarioApi.username;
                    int fontSizeUsuario = 18;
                    int anchoUsuario = MeasureText(textoUsuario.c_str(), fontSizeUsuario);
                    DrawRectangle(25, 25, anchoUsuario + 15, 35, DARKGRAY);
                    DrawRectangleLines(25, 25, anchoUsuario + 15, 35, COLOR_RETRO_AMARILLO);
                    DrawText(textoUsuario.c_str(), 30, 30, fontSizeUsuario, COLOR_RETRO_VERDE);

                    std::string textoCorreo = std::string("CORREO: ") + usuarioApi.correo;
                    int fontSizeCorreo = 18;
                    int anchoCorreo = MeasureText(textoCorreo.c_str(), fontSizeCorreo);
                    DrawRectangle(25, 70, anchoCorreo + 15, 35, DARKGRAY);
                    DrawRectangleLines(25, 70, anchoCorreo + 15, 35, COLOR_RETRO_AMARILLO);
                    DrawText(textoCorreo.c_str(), 30, 75, fontSizeCorreo, COLOR_RETRO_VERDE);

                    std::string textoCosto = "COSTO: 15 TOKENS";
                    int fontSizeCosto = 18;
                    int anchoTokensCosto = MeasureText(textoCosto.c_str(), fontSizeCosto);
                    DrawText(textoCosto.c_str(), currentWidth - anchoTokensCosto - 25, 70, fontSizeCosto, GRAY);

                    // Dibujar tabla de ranking
                    int rankingX = currentWidth - 450;
                    int rankingY = 150;
                    int rowHeight = 30;
                    int colWidth1 = 40;  // Puesto
                    int colWidth2 = 200; // Usuario
                    int colWidth3 = 80;  // Score
                    int colWidth4 = 60;  // Nivel

                    // Encabezado
                    DrawRectangle(rankingX, rankingY, colWidth1 + colWidth2 + colWidth3 + colWidth4, rowHeight, DARKGRAY);
                    DrawRectangleLines(rankingX, rankingY, colWidth1 + colWidth2 + colWidth3 + colWidth4, rowHeight, COLOR_RETRO_AMARILLO);
                    DrawText("#", rankingX + 5, rankingY + 7, 16, COLOR_RETRO_AMARILLO);
                    DrawText("USUARIO", rankingX + colWidth1 + 5, rankingY + 7, 16, COLOR_RETRO_AMARILLO);
                    DrawText("SCORE", rankingX + colWidth1 + colWidth2 + 5, rankingY + 7, 16, COLOR_RETRO_AMARILLO);
                    DrawText("LVL", rankingX + colWidth1 + colWidth2 + colWidth3 + 5, rankingY + 7, 16, COLOR_RETRO_AMARILLO);

                    // Filas del ranking (máximo 5)
                    int maxRanking = (ranking.size() > 5) ? 5 : ranking.size();
                    for (int i = 0; i < maxRanking; i++)
                    {
                        int rowY = rankingY + (i + 1) * rowHeight;
                        Color rowColor = (i == 0) ? GOLD : (i % 2 == 0 ? DARKGRAY : BLACK);
                        DrawRectangle(rankingX, rowY, colWidth1 + colWidth2 + colWidth3 + colWidth4, rowHeight, rowColor);
                        DrawRectangleLines(rankingX, rowY, colWidth1 + colWidth2 + colWidth3 + colWidth4, rowHeight, GRAY);

                        // Puesto
                        DrawText(TextFormat("%d", i + 1), rankingX + 5, rowY + 7, 14, COLOR_RETRO_VERDE);

                        // Usuario
                        DrawText(ranking[i].username.c_str(), rankingX + colWidth1 + 5, rowY + 7, 14, WHITE);

                        // Score
                        DrawText(TextFormat("%d", ranking[i].bestScore), rankingX + colWidth1 + colWidth2 + 5, rowY + 7, 14, COLOR_RETRO_VERDE);

                        // Nivel
                        DrawText(TextFormat("%d", ranking[i].bestNivel), rankingX + colWidth1 + colWidth2 + colWidth3 + 5, rowY + 7, 14, COLOR_RETRO_VERDE);
                    }

                    if (mostrarMensajeError)
                    {
                        const char *errorMsg = "!TOKENS INSUFICIENTES!";
                        int fontSizeError = 25;
                        int anchoError = MeasureText(errorMsg, fontSizeError);
                        DrawRectangle(currentWidth / 2 - anchoError / 2 - 10, currentHeight - 80, anchoError + 20, 40, RED);
                        DrawText(errorMsg, currentWidth / 2 - anchoError / 2, currentHeight - 70, fontSizeError, WHITE);
                    }

                    if (tokensAgotados)
                    {
                        const char *gameOverMsg = "!!! GAME OVER - TOKENS AGOTADOS !!!";
                        int fontSizeGO = 30;
                        int anchoGO = MeasureText(gameOverMsg, fontSizeGO);
                        DrawRectangle(currentWidth / 2 - anchoGO / 2 - 10, currentHeight / 2 - 50, anchoGO + 20, 50, RED);
                        DrawText(gameOverMsg, currentWidth / 2 - anchoGO / 2, currentHeight / 2 - 30, fontSizeGO, BLACK);

                        const char *thanksMsg = "GRACIAS POR JUGAR";
                        int fontSizeThanks = 20;
                        int anchoThanks = MeasureText(thanksMsg, fontSizeThanks);
                        DrawText(thanksMsg, currentWidth / 2 - anchoThanks / 2, currentHeight / 2 + 20, fontSizeThanks, YELLOW);
                    }

                    if (tokens < 15 && tokens > 0 && !tokensAgotados)
                    {
                        const char *warnMsg = "!POCOS TOKENS! Gana partidas para recargar (necesitas 15 tokens para jugar)";
                        int fontSizeWarn = 15;
                        int anchoWarn = MeasureText(warnMsg, fontSizeWarn);
                        DrawText(warnMsg, currentWidth / 2 - anchoWarn / 2, currentHeight - 100, fontSizeWarn, ORANGE);
                    }

                    int fontSizeInst = 18;
                    if (tokensAgotados)
                    {
                        DrawText("PRESIONA [ENTER] para SALIR AL LOGIN",
                                 currentWidth / 2 - 250, currentHeight - 40, fontSizeInst, {0, 0, 0, 180});
                        DrawText("PRESIONA [ENTER] para SALIR AL LOGIN",
                                 currentWidth / 2 - 252, currentHeight - 42, fontSizeInst, LIGHTGRAY);
                    }
                    else
                    {
                        DrawText("USE [W/S] o [UP/DOWN]   [ENTER] para SELECCIONAR   [ESC] LOGOUT",
                                 currentWidth / 2 - 450, currentHeight - 40, fontSizeInst, {0, 0, 0, 180});
                        DrawText("USE [W/S] o [UP/DOWN]   [ENTER] para SELECCIONAR   [ESC] LOGOUT",
                                 currentWidth / 2 - 452, currentHeight - 42, fontSizeInst, LIGHTGRAY);
                    }

                    EndDrawing();
                }

                // ========== TRANSICIÓN AL JUEGO ==========
                if (enJuego)
                {

                    int w = GetScreenWidth();
                    int h = GetScreenHeight();
                    StopMusicStream(musicaMenu);
                    PlayMusicStream(musicaFondo);
                    PlaySound(playsound);

                    float tiempoIntro = 0.0f;
                    while (!WindowShouldClose() && tiempoIntro < 3.0f)
                    {
                        tiempoIntro += GetFrameTime();
                        ActualizarMusica();

                        BeginDrawing();
                        ClearBackground(BLACK);

                        // Alerta Parpadeante Roja
                        if ((int)(tiempoIntro * 4) % 2 == 0)
                        {
                            DrawText("!!! WARNING !!!", w / 2 - MeasureText("!!! WARNING !!!", 40) / 2, h / 2 - 80, 40, RED);
                        }
                        else
                        {
                            DrawText("!!! WARNING !!!", w / 2 - MeasureText("!!! WARNING !!!", 40) / 2, h / 2 - 80, 40, (Color){80, 0, 0, 255});
                        }

                        DrawText("INTRUSOS DETECTADOS. PREPARANDO NAVE...", w / 2 - MeasureText("INTRUSOS DETECTADOS. PREPARANDO NAVE...", 20) / 2, h / 2 - 10, 20, WHITE);

                        // Barra de progreso interactiva
                        float progresoBarra = (tiempoIntro / 3.0f) * 300.0f;
                        DrawRectangle(w / 2 - 150, h / 2 + 40, 300, 15, DARKGRAY);
                        DrawRectangle(w / 2 - 150, h / 2 + 40, (int)progresoBarra, 15, LIME);

                        DrawText("PREPARE FOR BATTLE", w / 2 - MeasureText("PREPARE FOR BATTLE", 25) / 2, h / 2 + 80, 25, COLOR_RETRO_AMARILLO);

                        EndDrawing();
                    }

                    GameSpaceInvaders(tokens, apiClient, partidaApi.idPartida); // EJECUTA EL JUEGO
                    StopMusicStream(musicaFondo);

                    // Actualiza tokens locales y ranking después del game over
                    // usuarioApi.saldoTokens = tokens;
                    // apiClient.consultarRanking(ranking, mensajeErrorRanking);

                    if (tokens <= 15 && tokens > 0)
                    {
                        tokensAgotados = true;
                        // Mostrar mensaje de tokens agotados
                        float tiempoMensaje = 0;
                        while (!WindowShouldClose() && tiempoMensaje < 3.0f)
                        {
                            tiempoMensaje += GetFrameTime();
                            BeginDrawing();
                            ClearBackground(BLACK);
                            int w = GetScreenWidth();
                            int h = GetScreenHeight();
                            const char *msg = "SE HAN AGOTADO LOS TOKENS";
                            int fontSize = 35;
                            int ancho = MeasureText(msg, fontSize);
                            DrawText(msg, w / 2 - ancho / 2, h / 2 - 40, fontSize, RED);
                            DrawText("Presiona ESC para volver al menu", w / 2 - MeasureText("Presiona ESC para volver al menu", 20) / 2, h / 2 + 20, 20, YELLOW);
                            EndDrawing();

                            if (IsKeyPressed(KEY_ESCAPE))
                            {
                                break;
                            }
                        }
                    }
                    if (salirAlLogin)
                    {
                        PlayMusicStream(musicaMenu);
                    }
                }
            }

            // ========== VALIDACIÓN PARA VOLVER AL LOGIN ==========
            if (salirAlLogin)
            {
                // apiClient.cerrarSesion(); // Cierra sesión antes de volver al login
                LimpiarAssets();
                CloseWindow(); // Cierra ventana actual para abrir login de nuevo
            }
        }
        else if (!loginExitoso && !salirDelLogin)
        {
            programaEjecutandose = false;
            break;
        }
    }
    // apiClient.cerrarSesion(); // Cierra sesión antes de finalizar el programa
    LimpiarAssets();
    if (IsWindowReady())
    {
        CloseWindow();
    }
    CloseAudioDevice();
    return 0;
}