#include <string>
#include <iostream>
#include <vector>
#include <cmath>
#include <filesystem>

#include "pgmToAA_cui.h"
#include "fonction.h"

using std::filesystem::directory_iterator;


std::string AfficheFichierPWD(std::string& FileName)
{
	if (FileName == " ")
	{
		int i = 0;
		std::vector<std::string> NomFichiers;
		int choixUser;
		std::cout << "Voici une liste de fichier .pgm présent dans votre PWD, veuillez selectionnez un INDICE parmis les suivants\n\n";
		
		for (auto& file : directory_iterator("./")) //directory_iterator récupère les fichiers du repertoire ./, soit du repertoire courant
		{
			std::string stringFile = file.path().filename().string();
			std::string extension = " ";
			if (file.path().has_extension())
			{
				extension = file.path().extension().string(); //si y'a une extension on la transforme en string
			}
			if (extension == ".pgm") //On veut que les .pgm
			{
				NomFichiers.push_back(stringFile);
				std::cout << i << " - " + NomFichiers[i] << "\n";
				++i;
			}
		}

		if (i == 0)
		{
			std::cout << "---- Il n'y a aucun fichier .pgm là où vous vous situez :( ----\n";
			exit(EXIT_FAILURE);
		}
		std::cout << "\n: ";
		std::cin >> choixUser;
		while (std::cin.fail() || (choixUser > i || choixUser < 0))
		{
			std::cin.clear(); // Retirer le mode échec
			std::cin.ignore(255,'\n'); // Ignorer les mauvais caractères
			std::cout << "L'indice que vous avez entré n'est PAS dans la liste des indices dispos\nRecommencez : ";
			std::cin >> choixUser;
		}
		return NomFichiers[choixUser];
	}
	return FileName;
}


void afficheResult(std::string outputFile, int pixel,
	std::ofstream& OutputFileFlux, std::vector<unsigned char>& donnees,
	std::vector<std::string>& ElementsPalette, std::vector<int>& borneElementsPalette,
	double width, double height, double OriginWidth, double OriginHeight)
{
	// calcul et vérification des retios
	double ratioOrigin = OriginHeight / OriginWidth;
	double NewRatio = height / width;
	double ratio;
	if (ratioOrigin != NewRatio)
	{
		//les entrées width et height sont des max, alors il faut adapter le plus grand pour le faire retrecir.
		if (height < width)
		{
			
			width = OriginWidth * height / OriginHeight;
		}
		else
		{
			height = width * OriginHeight / OriginWidth;
		}

	}
	if (OriginWidth > OriginHeight)
	{
		ratio = OriginWidth / OriginHeight;
	}
	else
	{
		ratio = OriginHeight / OriginWidth;
	}
	
	//pour eviter les dimensions flottante
	height = (int)height;
	width = (int)width;

	std::vector<std::vector<unsigned char>> Img2D; //pour mettre donnees dans une forme de tableau a 2D
	std::vector<std::vector<unsigned int>> Img2DResize;
	int n = (int)OriginWidth;
	std::vector<unsigned char> DataValue; 

	for (size_t j = 0; j < donnees.size(); j++)
	{
		DataValue.push_back(donnees[j]);
		if (j % n == 0 && j != 0)
		{
			Img2D.push_back(DataValue);
			DataValue = {};
		}	
	}

	// Parcours pour créer la nouvelle image réduite
	if (height != OriginHeight) //verifie si les dimensions sont les meme qu'avant
	{
		int moyenne = 0;
		std::vector<unsigned int> DataChar = {};
		for (size_t i = 0; i < Img2D.size() - ratio - 1; i += (int)OriginHeight / (int)height)
		{
			for (size_t j = 0; j < Img2D[i].size() - ratio - 1; j += (int)OriginWidth / (int)width)
			{
				//on fait la moyenne de 4 pixels
				moyenne = (Img2D[i][j] + Img2D[i][j + 1]
					+ Img2D[i + 1][j] + Img2D[i + 1][j + 1]) / 4;

				DataChar.push_back(moyenne); //moyenne qu'on ajoute a un vecteur
			}

			Img2DResize.push_back(DataChar); //qui lui même sera ajouter à l'image redimenssionner
			DataChar = {};
			moyenne = 0;
		}


		for (size_t i = 0; i < Img2DResize.size(); ++i)
		{
			for (size_t j = 0; j < Img2DResize[i].size(); ++j)
			{
				if(outputFile != " ")
					OutputFileFlux << convertirEnPalette(Img2DResize[i][j], borneElementsPalette, ElementsPalette);
				else
					std::cout << convertirEnPalette(Img2DResize[i][j], borneElementsPalette, ElementsPalette);
			}
			if (outputFile != " ")
				OutputFileFlux << "\n";
			else
				std::cout << "\n";
		}
	}
	else
	{

		for (size_t i = 0; i < Img2D.size(); ++i)
		{
			for (size_t j = 0; j < Img2D[i].size(); ++j)
			{
				if(outputFile != " ")
					OutputFileFlux << convertirEnPalette(Img2D[i][j], borneElementsPalette, ElementsPalette);
				else
					std::cout << convertirEnPalette(Img2D[i][j], borneElementsPalette, ElementsPalette);
			}
			if (outputFile != " ")
				OutputFileFlux << "\n";
			else
				std::cout << "\n";
		}
	}
}

int afficheInfoPgm(double largeur, std::string& CodagePixel, std::string& CaractereMagique, double hauteur)
{
	std::cout << "Le caractère magique : " << CaractereMagique << "\n"
		         "La largeur : " << largeur << ", la hauteur : " << hauteur << "\n\n"
		         "Le codage des pixels : " << CodagePixel << "\n";

	int pixel = (int)largeur * (int)hauteur;
	std::cout << "Le nombre de pixels total de l'image : " << pixel << "\n\n";
	return pixel;
}