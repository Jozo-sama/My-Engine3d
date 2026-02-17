#ifndef ENGINE_H
#define ENGINE_H
#include "Object.h"
#include "Constantes.h"

    class Engine{
        public:
            Engine(SDL_Renderer* renderer);//le constructeur de la classe
            void drawEngine(SDL_Renderer *renderer);//pour dessiner les objets 3D du moteur
            void rotateY(float value);//rotation de l'objet selon l'axe Y
            void moveX(float value);// tranlation selon l'axe X
            void rotateX(float value);// tranlation selon l'axe X
            void moveZ(float value);// tranlation selon l'axe X
            void moveY(float value);//translation selon Y
            void setColor(SDL_Renderer *renderer, float lightlevel, float redlevel, float greenlevel, float bluelevel, float alevel);
            void update();

            Uint32 sample_texture(SDL_Surface* surface, float u, float v);//permet de recupérer l'uint32 qui correspond à un à la couleur d'un pixel situé à la position u et v dans la surface
            glm::vec4 intersectPlan(glm::vec3 n, glm::vec3 p ,glm::vec3 u, glm::vec3 insideVertice, float &t);//retourne un vec4 qui est le point d'intersection entre un plan et un droite
            void clippingFunction(std::vector<Triangle>& clippedTriangle, glm::vec3 normal, glm::vec3 plan_point, Triangle triangle);//assure la fonction de clipping du moteur
            void drawTexturedTriangle(SDL_Renderer *renderer, SDL_Surface* surface, glm::ivec4 v1, glm::ivec4 v2, glm::ivec4 v3,glm::vec3 u1, glm::vec3 u2, glm::vec3 u3);//fonction qui réalise la rastérisation en dessinant les triangles du jeu
            ~Engine();
        private:
            Object* objet = nullptr;
            glm::mat4 projectionMatrix = glm::mat4(0.0f);//la matrice de projection mat[colonne][ligne]
            float angleY = 0, angleX = 0;
            glm::vec3 camera = glm::vec3(0.0f, 0.0f, -3.0f);

            SDL_Texture* screenTexture; // La texture qui servira d'écran
            Uint32* frameBuffer;        // Le tableau de pixels (RAM)
            float* dephBuffer;         // Pour gérer la profondeur (Z-Buffer)

            SDL_PixelFormat* pixelFormat = nullptr;//on en a besoin pour créer les uint32 et créer les pixels
            std::vector <glm::vec3> clippingPlanNormales;//ce vector va contenir 6 vec3 qui vont contenir les informations necessaires à la formation des équations de plans
            std::vector <glm::vec3> clippingPlanPoints;//les points qui font partis des plans de coupure
            
    };

#endif