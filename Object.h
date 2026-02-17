#ifndef OBJECT_H
#define OBJECT_H
#include "Mesh.h"

    class Object{
        public:
            Object(std::string filename);//le constrcuteur de la classe
            bool loadObjFile(std::string filename);//charge le fichier object au format obj ou blend
            bool loadMaterial(Material& material, std::string materialFile, std::string whichMaterial);//ce fichier permet de récupérer les informations relatifs à un material
            bool loadAllMeshTextures();//on charge toutes les textures nécessaires pour dessiner l'objet
            std::vector<Mesh>& getMesh();//retourne un vecteur de mesh
            ~Object();//le deconstructeur
            
        private:
            std::vector<Mesh> meshes;//on objet est vecteur de plusieurs mesh
    };

#endif