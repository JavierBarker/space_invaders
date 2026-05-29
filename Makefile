# Makefile multiplataforma para Raylib (macOS y Windows)
# Soporte opcional de vcpkg para CPR y nlohmann-json en Windows
VCPKG_TARGET_TRIPLET ?= x64-windows
ifdef VCPKG_ROOT
VCPKG_INCLUDE = -I$(VCPKG_ROOT)/installed/$(VCPKG_TARGET_TRIPLET)/include
VCPKG_LIB = -L$(VCPKG_ROOT)/installed/$(VCPKG_TARGET_TRIPLET)/lib
endif

# Detectar sistema operativo
ifeq ($(OS),Windows_NT)
    # Configuración para Windows
    CXX = clang++
    TARGET = space_invaders.exe
    RM = del /f

    # Librerías Windows
    LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm -static-libgcc -static-libstdc++ $(VCPKG_LIB) -lcpr -lcurl -lws2_32 -lcrypt32 -lwinhttp

    # Flags de compilación Windows (agregado -mwindows para ocultar terminal)
    CXXFLAGS = -std=c++17 -Wall -I. -I./headers -I./apis $(VCPKG_INCLUDE) -mwindows

else
    # Configuración para macOS/Linux
    CXX = clang++
    TARGET = space_invaders
    RM = rm -f

    # Frameworks macOS
    LDFLAGS = -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lcpr -lcurl

    # Flags de compilación macOS
    CXXFLAGS = -std=c++17 -Wall -I. -I./headers -I./apis -I/usr/local/include -I/opt/homebrew/include
endif

# Encontrar automáticamente todos los archivos .cpp en el directorio y en apis/
SOURCES = $(wildcard *.cpp) $(wildcard apis/*.cpp)

# Regla principal
all: $(TARGET)

# Regla para compilar el ejecutable final directamente desde los fuentes
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES) $(LDFLAGS)

# Limpiar archivos compilados
clean:
	$(RM) $(TARGET)
	-del /f *.o

.PHONY: all cleanNo