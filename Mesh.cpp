#include "Mesh.h"

Mesh::Mesh(Material material){//le constructeur de la class mesh
    this->material.ImageFilename = material.ImageFilename;//on recupère le repertoire pour le fichier image
}

std::vector<Triangle>& Mesh :: getTriangles(){
	return triangles;//retourne le pointeur vers l
}

void Mesh :: addTriangle(Triangle triangle){
    triangles.push_back(triangle);//et le tour est joué
}

SDL_Surface* Mesh :: getSurface(){
	return material.surface;//on retorune le pointeur vers la surface de l'image pour la texture
}

bool Mesh :: loadTexture(){
    material.surface = IMG_Load(material.ImageFilename.c_str());//on charge la texture
    // Il est fortement conseillé de convertir la surface au format du moteur (ex: ARGB8888)
	material.surface = SDL_ConvertSurfaceFormat(material.surface, SDL_PIXELFORMAT_ARGB8888, 0);
    if(material.surface == nullptr){
        return false;//on n'a pas réussi à charger la texture
    }
    return true;//si on a réussi à charger la texture
}

std::string Mesh :: getImageFileName(){
    return material.ImageFilename;
}

Mesh::~Mesh(){//on libère la mémoire lorsque l'on détruit l'objet
    SDL_FreeSurface(material.surface);
}