# Makefile multiplataforma para Raylib (macOS y Windows)
# Detectar sistema operativo
ifeq ($(OS),Windows_NT)
    # Configuración para Windows
    CXX = g++
    TARGET = space_invaders.exe
    RM = del /f

    # Librerías Windows
    LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm -static-libgcc -static-libstdc++

    # Flags de compilación Windows (agregado -mwindows para ocultar terminal)
    CXXFLAGS = -std=c++17 -Wall -I. -I./include -mwindows

else
    # Configuracion para Linux/WSL
    CXX = g++
    TARGET = space_invaders
    RM = rm -f

    # Librerias Linux
    LDFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

    # Flags de compilación macOS
    CXXFLAGS = -std=c++17 -Wall -I. -I./include
endif

# Encontrar automáticamente todos los archivos .cpp en el directorio
SOURCES = $(wildcard *.cpp)

# Regla principal
all: $(TARGET)

# Regla para compilar el ejecutable final directamente desde los fuentes
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES) $(LDFLAGS)

# Limpiar archivos compilados
clean:
	$(RM) $(TARGET)
	-del /f *.o

.PHONY: all clean
