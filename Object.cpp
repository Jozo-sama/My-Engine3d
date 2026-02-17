#include "Object.h"

Object :: Object(std::string filename){
	
    loadObjFile(filename);//on charge le fichier objet
	loadAllMeshTextures();//on charge maintenant toutes les textures vu qu'on a recupéré les informations
}

bool Object :: loadMaterial(Material& material, std::string materialFile, std::string whichMaterial){
	std::ifstream file(materialFile);
	if(!file){
		std::cout<<"On n'a pas reussi à charger le material\n";
		return false;
	}
	else{
		std::string line;//un string line pour représenter chaque ligne du fichier qui sera lu
		bool canGetInformation = false;
		while(std::getline(file,line)){//tant qu'on n'atteint pas la fin du fichier
			std::stringstream token(line);
			std::string libelle;
			token >> libelle;
			if(libelle == "newmtl"){
				std::string value;
				token >> value;//on recupère le nom du matériel actuel à utiliser
				if(value == whichMaterial){//c'est le même matériel que celui qui a été specifié
					canGetInformation = true;// à partir de maintenant je peux récupérer les informations car c'est sûre que les informations que je vais recupérer seront adéquates
				}
			}
			if(canGetInformation){//tant qu'on n'a pas le droit de recupérer les informations on ne le fait, mais si on le droit alors on le fait
				if(libelle == "map_Kd"){//il s'agit du repertoire vers l'image
					std::string value;
					token >> value;
					value = TEXTURE_PATH + value;//on recupère donc le nom du fichier de l'image on oublie d'ajouter le chemin vers les textures
					material.ImageFilename = value;//
					return true; //c'est la dernière information à recupéré et c'est fait on peu donc quitter
				}

			}

		}
	}
	return true;
}

bool Object :: loadObjFile(std::string filename){//ici on charge le fichier obj ou blend
	std::ifstream objectFile(filename);//on charge le fichier obj
	
	if(!objectFile){
		std::cout<<"on n'a pas reussi a charger le fichier obj\n";
		return false;
	}
	else{
		std::string mtlFile;//le nom du fichier mtl
		std::string line;//un string line pour représenter chaque ligne du fichier qui sera lu
		std::vector<glm::vec4> vertices;//le vecteur de vertices : vecteurs globales
		std::vector<glm::vec3> textures;//le vecteur pour les textures : vecteurs globales
		std::vector<glm::vec3> normales;//le vecteur pour les normales : vecteurs globales
		while(std::getline(objectFile, line)){//tant qu'il y a des lignes dans le fichier qu'on peut lire

			std::stringstream token(line);//on transforme line en stringstream pour faciliter les manipulations
			std::string libelle;//precise si c'est un v ou vt ou vn

			token >>libelle;
			if(libelle == "mtllib"){//si le libelle commence par 
				token >> mtlFile;//on recupère le nom du fichier mtl
				mtlFile = OBJECT_PATH + mtlFile;
			}
			else if(libelle == "v"){//si la ligne commence par v il s'agit d'un vertex
				glm::vec4 v = {0.0f, 0.0f, 0.0f, 1.0f};//on crée le vecteur qui va recuperer les informations provenant de chaque ligne
				token >> v.x >> v.y >> v.z;//on recupère les informations dans le vecteur
				vertices.push_back(v);//on ajoute le sommet au vecteur
			}
			else if(libelle == "vt"){//si la ligne commence par vt il s'agit d'un sommet pour une texture
				glm::vec3 tex = {0.0f, 0.0f, 1.0f};
				token >> tex.x >> tex.y;//on recupere le u et le v pour les textures
				textures.push_back(tex);//on ajoute la texture au vector
			}
			else if(libelle == "vn"){//il s'agit de la ligne pour les normales
				glm::vec3 norm = {0.0f, 0.0f, 0.0f};
				token >> norm.x >> norm.y >> norm.z;//on recupere les informations
				normales.push_back(norm);//ajoute une normale aux normales
			}
			else if(libelle == "usemtl"){//si on voit ça on va créer un nouveau Mesh

				Material material;//on crée un nouveau matérial
				std::string whichMaterial;
				token >> whichMaterial;
				loadMaterial(material, mtlFile, whichMaterial);// on a recupéré les informations relatifs à un mesh 
				//et on crée un nouveau Mesh en même temps
				Mesh mesh(material);//on crée le nouveau mesh
				meshes.push_back(mesh);//et l'on ajoute immédiatement à notre vecteur de meshses qui est notre objet
			}
			else if(libelle == "f"){//il s'agit de la partie pour préciser les positions correspondantes au sommets
				std::string values[3];//on va crée un tableau de 3 string pour les 3 parties des informations à recupérer
				token >> values[0] >> values[1] >> values[2];//on recupere les trois valeurs
				int verticestab[3], texturesTab[3], normalesTab[3];
				char unslash;
				for(int i = 0; i < 3; i++){
					std::stringstream caract(values[i]);
					caract >> verticestab[i] >> unslash >> texturesTab[i] >> unslash >> normalesTab[i];//on recupère donc les informations
				}
				//on va maintenant crée le triangle adéquat
				meshes.back().addTriangle({{vertices[verticestab[0] - 1], vertices[verticestab[1] - 1], vertices[verticestab[2] - 1]},
					{textures[texturesTab[0] - 1], textures[texturesTab[1] - 1], textures[texturesTab[2] - 1]}, {normales[normalesTab[0] - 1]}});//on ajoute le triangle au dernier mesh de la liste ce qui est logique
			}
		}
	}
	return true;
}

bool Object :: loadAllMeshTextures(){
	for(int i = 0; i < meshes.size(); i++){
		if(!meshes[i].loadTexture()){//si ça retourne false, la texture n'a pas pu être chargé
			return false;
		}
	}
	return true;//on retourne vrai si on a pu charger tous les fichiers
}

std::vector<Mesh>& Object :: getMesh(){//permet de recupérer le vecteur de mesh
	return meshes;
} 

Object :: ~Object(){
	
}