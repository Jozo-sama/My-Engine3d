# Variables
CXX = g++
SRC = Mesh.cpp Object.cpp Engine.cpp Game.cpp main.cpp 
INCLUDE = -I include
LIBS = -L lib -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf
OUT = jeu

# Règle par défaut
all:
	$(CXX) $(SRC) -o $(OUT) $(INCLUDE) $(LIBS)

# Nettoyer les fichiers compilés
clean:
	del $(OUT).exe
