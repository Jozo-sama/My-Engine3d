#include "Engine.h"


Engine :: Engine(SDL_Renderer* renderer){//le constructeur de la classe
    //creation de la matrice de projection m[colonne][ligne]
    float ratio = float(WIDTH)/float(HEIGHT);
    float fov = 1.0f / tanf(ANGLEDEVISION * 0.5f / 180.0f * 3.14159f);//Initialisation de la valeur du ratio
    projectionMatrix = glm::perspectiveLH(fov, ratio, ZNEAR, ZFAR);//pour la perspective left hand donc les z positifs sont devant moi
    //pour le moment laissons tomber la normalisation pour znear et zfar 
    //on va maintenant créer les objets du jeu
    objet = new Object("Assets/test/untitled.obj");	
	
	//les différentes initialisations pour le le framebuffer
	frameBuffer = new Uint32[WIDTH * HEIGHT];//je viens de créer un tableau de width * height de une dimension
    dephBuffer = new float[WIDTH * HEIGHT];//le tableau pour gérer le zbuffer
    pixelFormat = SDL_AllocFormat(SDL_PIXELFORMAT_ARGB8888);//on convertir en SDL_PixelFormat*
	screenTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);//je crée donc la texture

    //les normales et les points pour les plans de clipping
	float halfRad = (ANGLEDEVISION * 0.5f) * (3.14159265f / 180.0f);
	float cosF = cosf(halfRad);
	float sinF = sinf(halfRad);
	clippingPlanNormales.push_back({0, 0, 1});//znear
	clippingPlanNormales.push_back({0, 0, -1});//zfar
	clippingPlanNormales.push_back({cosF,0,sinF});//left
	clippingPlanNormales.push_back({-cosF,0,sinF});//right
	clippingPlanNormales.push_back({0,-cosF,sinF});//top
	clippingPlanNormales.push_back({0,cosF,sinF});//bottom

	clippingPlanPoints.push_back({0, 0, ZNEAR});//point faisant partie du plan le plus proche
	clippingPlanPoints.push_back({0, 0, ZFAR});//point faisant partie du plan le plus loin
	clippingPlanPoints.push_back({0, 0, 0});//0,0, 0 pour les autres
	clippingPlanPoints.push_back({0, 0, 0});//0,0, 0 pour les autres
	clippingPlanPoints.push_back({0, 0, 0});//0,0, 0 pour les autres
	clippingPlanPoints.push_back({0, 0, 0});//0,0, 0 pour les autres
}

glm::vec4 Engine :: intersectPlan(glm::vec3 n, glm::vec3 p ,glm::vec3 u, glm::vec3 insideVertice, float &t){
	//n pour le vecteur normale du plan, p point appartenant au plan, u le vecteur directeur et inside pour le point à l'intérieur du plan
	float d = - glm::dot(n, p);//on détermine d de l'équation du plan ax+by+cz+ d car d = dot(n,p)
	t = -(glm::dot(n, insideVertice) + d) / (glm::dot(n, u));
	glm::vec3 intersect = insideVertice + t * u;//ça le 
	return glm::vec4(intersect, 1.0f);
}

void Engine :: clippingFunction(std::vector<Triangle>& clippedTriangle, glm::vec3 normal, glm::vec3 plan_point, Triangle triangle){
	
	//on doit d'abord déterminer le nombre de points en déhors et en l'intérieur d'un plan
	int numberOfInsideVertices = 0;//le nombre de vertices à l'intérieur du plan
	int numberOfOutsideVertices = 0;//le nombre de vertices à l'extérieur du plan

	//on va maintenant parcourir chaque vertices du triangle
	for(int i = 0; i < 3; i++){

		float distance = glm::dot(normal, glm::vec3(triangle.vertices[i])) - glm::dot(normal, plan_point);//le produit scalaire permet de faire de calculer et de déterminer si on est à l'intérieur ou à l'extérieur du plan
		if(distance >= 0.0f){//distance positif alors point à l'intérieur
			numberOfInsideVertices++;
		}
		else {//distance négative donc point à l'extérieur par rapport au plan
			numberOfOutsideVertices++;
		}
	}
	if(numberOfOutsideVertices == 0){//pas de vertices à l'extérieur du plan donc pas de clipping 
		clippedTriangle.push_back(triangle);//le triangle ne subit aucune modification on l'ajoute seulement il repart donc avec sa texture
	}
	else if(numberOfOutsideVertices == 3){//tout le triangle est à l'extérieur il faut donc jeter
		//on perd tout simplement ce triangle
		return;
	}
	else if(numberOfOutsideVertices == 2){//un seul vertice est à l'intérieur je cherche donc l'intersection 2 vertices avec le plan

		glm::vec4 IN, OUT1, OUT2;
		glm::vec3 IN_tex, OUT1_tex, OUT2_tex;

		float d0 = glm::dot(normal, glm::vec3(triangle.vertices[0])) - glm::dot(normal, plan_point);
		float d1 = glm::dot(normal, glm::vec3(triangle.vertices[1])) - glm::dot(normal, plan_point);
		float d2 = glm::dot(normal, glm::vec3(triangle.vertices[2])) - glm::dot(normal, plan_point);

		// On réorganise pour garder le sens de rotation original
		if (d0 >= 0) { 
			IN = triangle.vertices[0];
			IN_tex = triangle.textureVertices[0];
			OUT1 = triangle.vertices[1]; 
			OUT1_tex = triangle.textureVertices[1];
			OUT2 = triangle.vertices[2]; 
			OUT2_tex = triangle.textureVertices[2];
		}
		else if (d1 >= 0) { 
			IN = triangle.vertices[1]; 
			IN_tex = triangle.textureVertices[1];
			OUT1 = triangle.vertices[2]; 
			OUT1_tex = triangle.textureVertices[2];
			OUT2 = triangle.vertices[0]; 
			OUT2_tex = triangle.textureVertices[0];
		}
		else { 
			IN = triangle.vertices[2]; 
			IN_tex = triangle.textureVertices[2];
			OUT1 = triangle.vertices[0]; 
			OUT1_tex = triangle.textureVertices[0];
			OUT2 = triangle.vertices[1]; 
			OUT2_tex = triangle.textureVertices[1];
		}

		// On crée les deux nouveaux points d'intersection
		// v1 est l'intersection sur le segment [IN, OUT1]
		// v2 est l'intersection sur le segment [IN, OUT2]
		float t1 = 0, t2 = 0;
		glm::vec4 v1 = intersectPlan(normal, plan_point, glm::vec3(OUT1 - IN), glm::vec3(IN), t1);
		glm::vec3 u1 = (OUT1_tex - IN_tex) * t1 + IN_tex;
		glm::vec4 v2 = intersectPlan(normal, plan_point, glm::vec3(OUT2 - IN), glm::vec3(IN), t2);
		glm::vec3 u2 = (OUT2_tex - IN_tex) * t2 + IN_tex;

		// Le nouveau triangle est formé du point intérieur et des deux intersections
		// L'ordre IN -> v1 -> v2 respecte le sens original
		Triangle newT = {IN, v1, v2, IN_tex, u1, u2};

		clippedTriangle.push_back(newT);
	}
	else if(numberOfOutsideVertices == 1){//un seul vertice est à l'extérieur donc on a un quanion
		
		glm::vec4 IN1, IN2, OUT;
		glm::vec3 IN1_tex, IN2_tex, OUT_tex;

		// Calcul des distances pour identifier le point fautif
		float d0 = glm::dot(normal, glm::vec3(triangle.vertices[0])) - glm::dot(normal, plan_point);
		float d1 = glm::dot(normal, glm::vec3(triangle.vertices[1])) - glm::dot(normal, plan_point);
		float d2 = glm::dot(normal, glm::vec3(triangle.vertices[2])) - glm::dot(normal, plan_point);

		if (d0 < 0) { 
			// Sommet 0 est dehors -> l'ordre cyclique est 1, 2, 0
			OUT = triangle.vertices[0];
			OUT_tex = triangle.textureVertices[0];
			IN1 = triangle.vertices[1];
			IN1_tex = triangle.textureVertices[1];
			IN2 = triangle.vertices[2]; 
			IN2_tex = triangle.textureVertices[2];
		}
		else if (d1 < 0) { 
			// Sommet 1 est dehors -> l'ordre cyclique est 2, 0, 1
			OUT = triangle.vertices[1];
			OUT_tex = triangle.textureVertices[1];
			IN1 = triangle.vertices[2];
			IN1_tex = triangle.textureVertices[2];
			IN2 = triangle.vertices[0]; 
			IN2_tex = triangle.textureVertices[0];
		}
		else { 
			// Sommet 2 est dehors -> l'ordre cyclique est 0, 1, 2
			OUT = triangle.vertices[2];
			OUT_tex = triangle.textureVertices[2];
			IN1 = triangle.vertices[0]; 
			IN1_tex = triangle.textureVertices[0];
			IN2 = triangle.vertices[1]; 
			IN2_tex = triangle.textureVertices[1];
		}

		// Calcul des deux points d'intersection sur les arrêtes coupées par le plan
		// v1 est l'intersection entre le segment [IN1 - OUT]
		// v2 est l'intersection entre le segment [IN2 - OUT]
		float t1 = 0, t2 = 0;
		glm::vec4 v1 = intersectPlan(normal, plan_point, glm::vec3(OUT - IN1), glm::vec3(IN1), t1);
		glm::vec3 u1 = (OUT_tex - IN1_tex) * t1 + IN1_tex;
		glm::vec4 v2 = intersectPlan(normal, plan_point, glm::vec3(OUT - IN2), glm::vec3(IN2), t2);
		glm::vec3 u2 = (OUT_tex - IN2_tex) * t2 + IN2_tex;

		// Le triangle original est devenu un quadrilatère (trapèze).
		// On le sépare en deux nouveaux triangles en respectant l'ordre des sommets.
		
		// Premier triangle : Formé par les deux points intérieurs et une intersection
		Triangle newT1;
		newT1.vertices[0] = IN1;
		newT1.vertices[1] = IN2;
		newT1.vertices[2] = v2;
		newT1.textureVertices[0] = IN1_tex;
		newT1.textureVertices[1] = IN2_tex;
		newT1.textureVertices[2] = u2;

		// Deuxième triangle : Formé par le premier point intérieur et les deux intersections
		Triangle newT2;
		newT2.vertices[0] = IN1;
		newT2.vertices[1] = v2;
		newT2.vertices[2] = v1;
		newT2.textureVertices[0] = IN1_tex;
		newT2.textureVertices[1] = u2;
		newT2.textureVertices[2] = u1;

		clippedTriangle.push_back(newT1);
		clippedTriangle.push_back(newT2);
	}
}

Uint32 Engine:: sample_texture(SDL_Surface* surface, float u, float v) {
    if (!surface) return 0;

    // Conversion en coordonnées pixels
    int x = (int)(u * (surface->w - 1));
    int y = (int)(v * (surface->h - 1));

    // PROTECTION CRITIQUE : Empêcher de sortir du tableau pixels
    if (x < 0) x = 0; if (x >= surface->w) x = surface->w - 1;
    if (y < 0) y = 0; if (y >= surface->h) y = surface->h - 1;

    Uint32* pixels = (Uint32*)surface->pixels;
    return pixels[(y * surface->w) + x];
}

void Engine :: drawTexturedTriangle(SDL_Renderer *renderer, SDL_Surface* surface, glm::ivec4 v1, glm::ivec4 v2, glm::ivec4 v3,glm::vec3 u1, glm::vec3 u2, glm::vec3 u3){
	//on va d'abord commencer par classer les vecteurs avec le y le plus bas au y le plus haut
	if(v1.y > v2.y ){//si le vecteur v2 a un y plus petit que celui de v1
		std::swap(v1, v2);//on échange leur valeur
		std::swap(u1,u2);//on echange pour les textures aussi
	}
	if(v1.y > v3.y ){//si le vecteur v3 a un y plus petit que celui de v1
		std::swap(v1, v3);//on échange leur valeur
		std::swap(u1,u3);//on echange pour les textures aussi
	}
	if(v2.y > v3.y ){//si le vecteur v2 a un y plus petit que celui de v3
		std::swap(v2, v3);//on échange leur valeur
		std::swap(u2,u3);//on echange pour les textures aussi
	}
	//on a maintenant fini d'interchanger tous les vecteurs et ils sont classés du plus petit au plus grand v1.y < v2.y < v3.y

	//on commence par calculer le gradient pour le demi triangle du haut
	if(v2.y != v1.y){//pour protéger et eviter les divisions par 0
		
		float invGradientA = (v2.x - v1.x) / (float)(v2.y - v1.y);//on calcule l'inverse de la pente de la ligne A allant de v1 à v2
		float invGradientB = (v3.x - v1.x) / (float)(v3.y - v1.y);//on calcule l'inverse de la pente de la ligne B allant de v1 à v3

		float p_u1x = (u2.x - u1.x) / (float)(v2.y - v1.y);//on calcule la pente pour le x  de la texture pour la première droite v1 v2
		float p_u1y = (u2.y - u1.y) / (float)(v2.y - v1.y);//on calcule la pente pour le y de la texture pour la première droite v1 v2
		float p_u1w = (u2.z - u1.z) / (float)(v2.y - v1.y);//on calcule la pente pour le z de la texture pour la première droite v1 v2

		float p_u2x = (u3.x - u1.x) / (float)(v3.y - v1.y);//on calcule la pente pour le x  de la texture pour la troisième droite v1 v3
		float p_u2y = (u3.y - u1.y) / (float)(v3.y - v1.y);//on calcule la pente pour le y de la texture pour la troisième droite v1 v3
		float p_u2w = (u3.z - u1.z) / (float)(v3.y - v1.y);//on calcule la pente pour le z de la texture pour la trosième droite droite v1 v2

		// 1. On protège l'axe Y (les lignes)
		int start_j = std::max(0, (int)std::round(v1.y));
		int end_j   = std::min(HEIGHT - 1, (int)std::round(v2.y));

		for(int j = start_j; j < end_j; j++){//la logique est simple en fait pour chaque chaque y allant de v1.y à v2.y on va déterminer x1 et x2 ou il y a intersection entre la droite y et les 2 droites de pente gradient_A et gradient_B
			float start_x = v2.x - invGradientA *  (v2.y - j);
			float dest_x  = v3.x - invGradientB * (v3.y - j);

			float start_tex_x = u2.x - p_u1x *  (v2.y - j);//le x pour la texture sur la première droite
			float dest_tex_x = u3.x - p_u2x *  (v3.y - j);// le x de la texture sur la troisième droite

			float start_tex_y = u2.y - p_u1y *  (v2.y - j);//le y pour la texture sur la première droite
			float dest_tex_y = u3.y - p_u2y *  (v3.y - j);// le y de la texture sur la troisième droite

			float start_tex_w = u2.z - p_u1w *  (v2.y - j);//le w pour la texture sur la première droite
			float dest_tex_w = u3.z - p_u2w *  (v3.y - j);// le w de la texture sur la troisième droite

			if(start_x > dest_x){
				std::swap(start_x, dest_x);
				std::swap(start_tex_x, dest_tex_x);
				std::swap(start_tex_y, dest_tex_y);
				std::swap(start_tex_w, dest_tex_w);
			}
			
			float px = (dest_tex_x - start_tex_x) / (dest_x - start_x);//la pente pour les x des textures
			float py = (dest_tex_y - start_tex_y) / (dest_x - start_x);//la pente pour les y des textures
			float pw = (dest_tex_w - start_tex_w) / (dest_x - start_x);//la pente pour les y des textures

			//on doit maintenant parcourir pixel par pixel pour trouver la couleur de chaque pixel
			//on doit maintenant parcourir pixel par pixel pour trouver la couleur de chaque pixel
			// 2. On protège l'axe X (les colonnes)
			// On calcule les entiers, puis on les "clamped" dans les limites de l'écran
			int start_i = std::max(0, (int)std::round(start_x));
			int end_i   = std::min(WIDTH - 1, (int)std::round(dest_x));
			for(int i = start_i; i <= end_i; i++){
				float tex_x = dest_tex_x - px * (dest_x - i);
				float tex_y = dest_tex_y - py * (dest_x - i);
				float tex_w = dest_tex_w - pw * (dest_x - i);

				if(tex_w > dephBuffer[j * WIDTH + i]){//plus le z est éloigné plus le tex_w est petit et plus il proche de la caméra plus tex_w est grand donc e symbole supérieur
					Uint32 color = sample_texture(surface, tex_x/tex_w, tex_y/tex_w);

					Uint8 r, g, b, a;//pour le rouge
					SDL_GetRGBA(color, pixelFormat, &r, &g, &b, &a);//maintenant que j'ai récupéré la couleur correspondante à un pixel

					//maintenant je vais récréer un uint32 qui représente un pixel et le mettre dans le tableau de framebuffer
					Uint32 pixel = SDL_MapRGBA(pixelFormat, r, g, b, a);//on crée le pixel
					// Ici, plus besoin de vérifier ! On sait que i et j sont valides.
					frameBuffer[j * WIDTH + i] = pixel;//on enregistre le pixel à la bonne position dans le framebuffer
					dephBuffer[j * WIDTH + i] = tex_w;//mise à jour de la valeur du z buffer
				}
			}
            //SDL_RenderDrawLine(renderer, start_x, j, dest_x, j);
		}
		
	}
	
	//maintenant on passe pour la partie du demi plan bas
	if(v3.y != v2.y){//pour protéger et eviter les divisions par 0
		
		float invGradientA = (v3.x - v2.x) / (float)(v3.y - v2.y);//on calcule l'inverse de la pente de la ligne A allant de v1 à v2
		float invGradientB = (v3.x - v1.x) / (float)(v3.y - v1.y);//on calcule l'inverse de la pente de la ligne B allant de v1 à v3

		float p_u1x = (u3.x - u2.x) / (float)(v3.y - v2.y);//on calcule la pente pour le x  de la texture pour la seconde droite v2 v3
		float p_u1y = (u3.y - u2.y) / (float)(v3.y - v2.y);//on calcule la pente pour le y de la texture pour la seconde droite v2 v3
		float p_u1w = (u3.z - u2.z) / (float)(v3.y - v2.y);//on calcule la pente pour le z de la texture pour la première droite v1 v2

		float p_u2x = (u3.x - u1.x) / (float)(v3.y - v1.y);//on calcule la pente pour le x  de la texture pour la troisième droite v1 v3
		float p_u2y = (u3.y - u1.y) / (float)(v3.y - v1.y);//on calcule la pente pour le y de la texture pour la troisième droite v1 v3
		float p_u2w = (u3.z - u1.z) / (float)(v3.y - v1.y);//on calcule la pente pour le z de la texture pour la trosième droite droite v1 v2
		
		// 1. On protège l'axe Y (les lignes)
		int start_j = std::max(0, (int)std::round(v2.y));
		int end_j   = std::min(HEIGHT - 1, (int)std::round(v3.y));
		for(int j = start_j; j <= end_j; j++){//la logique est simple en fait pour chaque chaque y allant de v2.y à v3.y on va déterminer x2 et x3 ou il y a intersection entre la droite y et les 2 droites de pente gradient_A et gradient_B
			//puiqu'on sait que y2 - y1 = gradient_A * (x2 - x1) => x1 = x2 - 1/a (y2 - y)
			float start_x = v3.x - invGradientA * (v3.y - j);//point de départ 
			float dest_x = v3.x - invGradientB * (v3.y - j);//le point d'arrivée

			float start_tex_x = u3.x - p_u1x * (v3.y - j);//le x pour la texture sur la seconde droite
			float dest_tex_x = u3.x - p_u2x * (v3.y - j);// le x de la texture sur la seconde droite

			float start_tex_y = u3.y - p_u1y * (v3.y - j);//le y pour la texture sur la première droite
			float dest_tex_y = u3.y - p_u2y * (v3.y - j);// le y de la texture sur la troisième droite

			float start_tex_w = u3.z - p_u1w * (v3.y - j);//le w pour la texture sur la première droite
			float dest_tex_w = u3.z - p_u2w * (v3.y - j);// le w de la texture sur la troisième droite

			if(start_x > dest_x){
				std::swap(start_x, dest_x);
				std::swap(start_tex_x, dest_tex_x);
				std::swap(start_tex_y, dest_tex_y);
				std::swap(start_tex_w, dest_tex_w);
			}

			float px = (dest_tex_x - start_tex_x) / (dest_x - start_x);//la pente pour les x des textures
			float py = (dest_tex_y - start_tex_y) / (dest_x - start_x);//la pente pour les y des textures
			float pw = (dest_tex_w - start_tex_w) / (dest_x - start_x);//la pente pour les y des textures
			
			//on doit maintenant parcourir pixel par pixel pour trouver la couleur de chaque pixel
			// 2. On protège l'axe X (les colonnes)
			// On calcule les entiers, puis on les "clamped" dans les limites de l'écran
			int start_i = std::max(0, (int)std::round(start_x));
			int end_i   = std::min(WIDTH - 1, (int)std::round(dest_x));
			for(int i = start_i; i <= end_i; i++){
				float tex_x = dest_tex_x - px * (dest_x - i);
				float tex_y = dest_tex_y - py * (dest_x - i);
				float tex_w = dest_tex_w - pw * (dest_x - i);

				if(tex_w > dephBuffer[j * WIDTH + i]){
					Uint32 color = sample_texture(surface, tex_x/tex_w, tex_y/tex_w);

					Uint8 r, g, b, a;//pour le rouge
					SDL_GetRGBA(color, pixelFormat, &r, &g, &b, &a);//maintenant que j'ai récupéré la couleur correspondante à un pixel

					//maintenant je vais récréer un uint32 qui représente un pixel et le mettre dans le tableau de framebuffer
					Uint32 pixel = SDL_MapRGBA(pixelFormat, r, g, b, a);//on crée le pixel
					// Ici, plus besoin de vérifier ! On sait que i et j sont valides.
					frameBuffer[j * WIDTH + i] = pixel;//on enregistre le pixel à la bonne position dans le framebuffer
					dephBuffer[j * WIDTH + i] = tex_w;//mise à jour de la valeur du z buffer
				}
			}
            //SDL_RenderDrawLine(renderer, start_x, j, dest_x, j);
		}
	}
}

void Engine :: drawEngine(SDL_Renderer *renderer){
    //reintialise le framebuffer avant tout dessin et le zbuffer aussi
	std::fill(frameBuffer, frameBuffer + WIDTH * HEIGHT, 0xFF000000); // ARGB = noir opaque
    std::fill(dephBuffer, dephBuffer + (WIDTH * HEIGHT), 0.0f);

    // Translation de la caméra (ou scène) sur Z
    glm::mat4 view = glm::translate(glm::mat4(1.0f), -camera) * glm::rotate(glm::mat4(1.0f), glm::radians(angleY), glm::vec3(0.0f, 1.0f, 0.0f)) * glm::rotate(glm::mat4(1.0f), glm::radians(angleX), glm::vec3(1.0f, 0.0f, 0.0f));//la matrice vu qui sera appliqué à l'objet

    for(Mesh& mesh : objet->getMesh()){
        std::vector<Triangle> unorderedTriangles;
	    std::vector<Triangle> trianglesToProcess;
        SDL_Surface* surf = mesh.getSurface();//on retourne le pointeur surface pour le mesh
        if(surf == nullptr){
            //std::cout<<"on n'a pas reussi a charger la texture pour ce mesh donc on saute\n";
            continue;
        }
    
        for(Triangle& triangle : mesh.getTriangles()){
            std::vector<Triangle> currentStage;
            Triangle beforeProjectionTriangle;//les triangles projetés
            for(int i = 0; i < 3; i++){
                beforeProjectionTriangle.vertices[i] = view * triangle.vertices[i];//on multiplie notre vertice par la matrice view
                beforeProjectionTriangle.textureVertices[i] = triangle.textureVertices[i];//on copie les informations des 3 textures
            }
        
            currentStage.push_back(beforeProjectionTriangle);//on ajoute le triangle auquel on vient juste d'appliquer la matrice vu et il part avec les informations de textures
            for(int i = 0; i < 6; i++){//limitons le clipping pour le moment à celui du plan le proche pour le moment
                std::vector<Triangle> nextStepTriangles;
                for(Triangle& t : currentStage){
                    clippingFunction(nextStepTriangles, {0, 0, 1}, {0,0,1}, t);//on applique le clipping à ce point
                }
                currentStage = nextStepTriangles;
            }
            for(Triangle& clipped : currentStage){
                trianglesToProcess.push_back(clipped);
            }
        }
        // après avoir fini le clipping place à la projection
        for(Triangle& t : trianglesToProcess){
            Triangle projectedTriangle;
            glm::vec3 normal = glm::normalize(glm::cross(glm::vec3(t.vertices[1] - t.vertices[0]), glm::vec3(t.vertices[2] - t.vertices[0])));//je calcule la normale de chaque triangle
            glm::vec3 cameraRay = glm::vec3(t.vertices[0]);//le calcul du cameray
            glm::vec3 light_direction = {0.0f, 0.0f, 1.0f};
            light_direction = glm::normalize(light_direction);//on normalise la direction de la lumière
            float light_leve = - glm::dot(light_direction,normal);//on cherche le niveau de lumière, il faut prendre l'inverse car -1 signifie que les objets se font face car sans le - on va obtenir des valeurs négatives

            if(glm::dot(normal, cameraRay) < 0.0f){
                for(int i=0; i<3; i++){

                    projectedTriangle.vertices[i] = projectionMatrix * t.vertices[i];

                    //transfère des données de texture
                    projectedTriangle.textureVertices[i] = t.textureVertices[i];//on copie les information sur la texture

                    // Division par w (coordonnées homogènes)
                    projectedTriangle.vertices[i] /= projectedTriangle.vertices[i].w;//on divise toutes les composantes de vertices par w pour la perspective
                    projectedTriangle.textureVertices[i] /= projectedTriangle.vertices[i].w;//on divise toutes les composantes de la textures par w

                    // Transforme en coordonnées écran
                    projectedTriangle.vertices[i].x = (projectedTriangle.vertices[i].x + 1.0f) * 0.5f * WIDTH;
                    projectedTriangle.vertices[i].y = (1.0f - projectedTriangle.vertices[i].y) * 0.5f * HEIGHT; // SDL Y inversé
                }
                unorderedTriangles.push_back(projectedTriangle);//on ajoute les triangles au vecteur ou les triangles non pas encore été classés par profondeur
                unorderedTriangles.back().light_level = light_leve;//on enregistre le niveau de lumière auquel est exposé le triangle
                //drawTriangle(renderer ,projectedTriangle.vertices[0].x, projectedTriangle.vertices[0].y, projectedTriangle.vertices[1].x, projectedTriangle.vertices[1].y, projectedTriangle.vertices[2].x, projectedTriangle.vertices[2].y);
            }   
        }
        /*std::sort(unorderedTriangles.begin(), unorderedTriangles.end(), [](Triangle &t1, Triangle &t2){
            float z1 = (t1.vertices[0].z + t1.vertices[1].z + t1.vertices[2].z) / 3.0f;
            float z2 = (t2.vertices[0].z + t2.vertices[1].z + t2.vertices[2].z) / 3.0f;
            return z1 > z2;
        });*///peut être utilisé plus tard pour les calculs de transparences comme les verres ou les fenêtres mais attendant tchiao

        for(Triangle& projectedTriangle : unorderedTriangles){
            setColor(renderer, projectedTriangle.light_level, projectedTriangle.color.r, projectedTriangle.color.g, projectedTriangle.color.b, projectedTriangle.color.a);
            drawTexturedTriangle(renderer, surf, projectedTriangle.vertices[0], projectedTriangle.vertices[1], projectedTriangle.vertices[2], projectedTriangle.textureVertices[0], projectedTriangle.textureVertices[1], projectedTriangle.textureVertices[2]);
        }
    }
	//maintenant qu'on fini de faire tous les calculs de clipping et de projection il est temps de dessiner la screenTexture
	//on commence par créer la texture
	
	void* texPixels;
	int pitch;
	SDL_LockTexture(screenTexture, nullptr, &texPixels, &pitch);
	memcpy(texPixels, frameBuffer, HEIGHT * pitch);
	SDL_UnlockTexture(screenTexture);
	SDL_RenderCopy(renderer, screenTexture, nullptr, nullptr);
}

void Engine :: rotateY(float value){
    angleY += value;
}

void Engine :: moveX(float value){
    camera.x += value;
}

void Engine :: rotateX(float value){
    angleX += value;
}

void Engine :: moveZ(float value){
    camera.z += value;
}

void Engine :: moveY(float value){
	camera.y += value;
}

void Engine :: setColor(SDL_Renderer *renderer, float lightlevel, float redlevel, float greenlevel, float bluelevel, float alevel){
    int value = lightlevel * 13;
	if(value >= 0){
		SDL_SetRenderDrawColor(renderer, redlevel * value, greenlevel * value, bluelevel * value, alevel * value);
	}
	
}

Engine :: ~Engine(){
    delete objet;
	delete[] frameBuffer;//on libère la mémoire de frameBuffer
    delete[] dephBuffer;
    SDL_FreeFormat(pixelFormat);//libère la mémoire alloué pour le pixel format
    SDL_DestroyTexture(screenTexture);//libère la texture utilisée pour dessiner l'écran
}

void Engine::update() {
    
}



