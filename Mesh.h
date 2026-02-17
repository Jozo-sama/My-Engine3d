#ifndef MESH_H
#define MESH_H
#include <SDL.h>
#include <string>
#include <vector>
#include "glm/vec4.hpp"
#include "glm/vec2.hpp"
#include "glm/vec3.hpp"
#include "fstream"
#include <sstream>
#include <SDL_image.h>
#include <iostream>
#include "glm/mat4x4.hpp"
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <math.h>
#include "Constantes.h"

    typedef struct Triangle{//un triangle est un tableau de 3 vertices
        glm::vec4 vertices[3] = {{0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}};//les 3 sommets du triangles
        glm::vec3 textureVertices[3] = {{0, 0, 1}, {0, 0, 1}, {0, 0, 1}};//les 3 sommets utilisés pour déterminer quel partie de la texture utilisé
        glm::vec3 normal{0.0f, 0.0f, 0.0f};//la normal pour chaque triangle
        float light_level = 0;
        SDL_Color color = {19, 19, 19, 19};
    }Triangle;

    typedef struct Material{
        std::string ImageFilename;//string qui va contenir le chemin vers l'image de la texture
        SDL_Surface* surface = nullptr;//
    }Material;

    class Mesh{
        public:
            Mesh(Material material);//le constructeur
            std::vector<Triangle>& getTriangles();//retourne le vecteurs de triangle
            SDL_Surface* getSurface();//retourne le pointeur de surface du Mesh
            bool loadTexture();//charger la texture d'un objet
            void addTriangle(Triangle triangle);//cette méthode permet d'ajouter un triangle à notre vecteur de triangle
            std::string getImageFileName();
            ~Mesh();//le deconstructeur
        private:
            std::vector <Triangle> triangles;//un Mesh est un vecteurs de plusieurs triangles
            Material material;//un mesh contient également une structure de type Material
    };


#endif