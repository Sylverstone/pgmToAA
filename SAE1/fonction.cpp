#include <string>
#include <vector>
#include <iostream>
#include <fstream>

#include "fonction.h"

std::string convertirEnPalette(int chiffre, std::vector<int> BorneElements,
	std::vector<std::string> Palette)
{

	for (size_t i = 0; i < BorneElements.size(); ++i)
	{
		if (chiffre <= BorneElements[i]) //si le chiffre est inférieur à l'élement de la palette, ça veut dire qu'il doit être converti en cette element
		{
			return Palette[i];
		}
	}
	return "Chiffre suspect de ouf !"; //cas d'un bug avec un chiffre supérieur à 255 ce qui est très suspect sur 1 octet
}

std::vector<std::string> verifcationArg(int argc, char* argv[])
{
	// Les valeurs des arguments par défaut

	std::string FileName = " ";
	std::string outputFile = " ";
	std::string paletteFile = GetLocationExe(argv[0]) + '\\' + "palette.txt";
	std::string width = " ";
	std::string height = " ";
	std::vector<std::string> listData;

	if (argc > 1)
	{
		std::string arg1 = argv[1];
		if (arg1 == "--help")
		{
			std::cout << "\nUsage : \n"
					   "pgmToAA [options]\n\n"
					   "Options :\n"
					   "--input fichier          Spécifie le fichier image à convertir\n"
					   "                         Si ce paramètre n'est pas spécifié, le fichier est demandé via la\n"
					   "                         console.\n\n"
					   "--output fichier         Spécifie le nom du fichier texte qui contiendra l'Ascii Art.\n"
					   "                         Si ce paramètre n'est pas spécifié, l'Ascii Art est sortie dans la\n"
					   "                         console.\n\n"
					   "--palette fichier        Spécifie un fichier texte contenant la palette de couleur Ascii.\n"
					   "                         Chaque ligne du fichier contient un charactère en UTF - 8, du plus\n"
					   "                         sombre au plus clair.\n\n"
					   "                         Si ce paramètre n'est pas spécifié, la palette par défaut est\n"
					   "                         \"W\", \"w\", \"l\", \"i\", \":\", \",\", \".\", \" \"\n\n"
					   "--width nombre           Spécifie la largeur max de l'Ascii Art.\n"
					   "                         Si ce paramètre n'est pas spécifié, aucune limite n'est fixée.\n"
					   "                         Voir Remarques.\n\n"
					   "--height nombre          Spécifie la hauteur max de l'Ascii Art.\n"
					   "                         Si ce paramètre n'est pas spécifié, aucune limite n'est fixée.\n"
					   "                         Voir Remarques.\n\n"
					   "Remarques :\n"
					   "Quelles que soient les valeurs des options --width et --height, la taille de l'Ascii Art\n"
					   "est bornée par la taille de l'image en entrée. La taille de l'ascii art conserve\n"
					   "toujours le même ratio que l'image d'entrée, les valeurs des options --width et --height\n"
					   "ne sont que des maximums.\n\n"
					   "--help                   Affiche cette aide\n\n"
					   "Astuce                   Afin d'utiliser ce programme au mieu, il vous est conseillé de\n"
					   "                         mettre son chemin d'accès dans vos variables d'environnement\n"
					   "                         sans inclure le .exe . Grace a cela vous serez en mesure d'utiliser\n"
					   "                         le programme depuis n'importe où :)";
			exit(EXIT_SUCCESS);
		}
		else
		{
			for (size_t i = 0; i <= argc - 1; ++i)
			{
				std::string arg = argv[i];

				if (arg == "--input")
				{
					FileName = argv[i + 1];
				}
				else if (arg == "--output")
				{
					outputFile = argv[i + 1];

				}
				else if (arg == "--palette")
				{
					paletteFile = argv[i + 1];
				}
				else if (arg == "--width")
				{
					width = argv[i + 1];
				}
				else if (arg == "--height")
				{
					height = argv[i + 1];
				}
			}
		}
	}

	if (width != " " && height == " ")
	{
		height = width;
	}
	if (height != " " && width == " ")
	{
		width = height;
	}

	// MAJ des arguments dans la liste de données

	listData.push_back(FileName);
	listData.push_back(outputFile);
	listData.push_back(paletteFile);
	listData.push_back(width);
	listData.push_back(height);

	return listData;
}

void CheckIfOpen(std::ifstream& Flux, std::string& FluxName) // Check pour les flux d'entrée
{
	if (!Flux.is_open())
	{
		std::cerr << "Le fichier " << FluxName << " n'a pas pu être ouvert en lecture :( ";
		exit(EXIT_FAILURE);
	}
}

void CheckIfOpen(std::ofstream& Flux,std::string& FluxName) // Check pour les flux de sortie
{
	if (!Flux.is_open())
	{
		std::cerr << "Le fichier " << FluxName << " n'a pas pu être ouvert en écriture :( ";
		exit(EXIT_FAILURE);
	}
}

/*Si l'on ne met pas le flux en référence ça ne fonctionne PAS.
Ce qui est logique car si flux n'était pas une référence, alors le programme aurait
essayé de copier ce flux, et il n'aurait pas pu car un flux existe déjà sur le fichier*/
std::vector<std::string> getElementsOfFile(std::ifstream& flux) 
{
	std::vector<std::string> PaletteElements;
	while (!flux.eof())
	{
		std::string pattern; // On prend chaque motif de la palette
		std::getline(flux, pattern);
		PaletteElements.push_back(pattern);
	}
	return PaletteElements;
}

std::vector<std::string> splitStr(const char *str, char delimiter)
{
	std::vector<std::string> ParsedStr = {};
	std::string s = "";
	for (int i = 0; str[i] != '\0'; i++)
	{
		char c = str[i];
		if (c != delimiter)
			s += c;
		else
		{
			ParsedStr.push_back(s);
			s = "";
		}
	}
	if (s != "")
		ParsedStr.push_back(s);
	return ParsedStr;
}

std::string joinStr(std::vector<std::string>& str, char joineur)
{
	std::string joinedStr = "";
	size_t i = 0;
	for (i; i < str.size() - 1; i++)
	{
		joinedStr += str[i];
		joinedStr += joineur;
	}
	joinedStr += str[i];
	return joinedStr;
}

//Si le fichier n'est pas un .pgm, il est automatiquement transformer en .pgm
std::string LookIfFileIsPgm(std::string ReadFluxFile, char* argv[], const std::string pwd)
{
	std::vector<std::string> ParsedStr = splitStr(ReadFluxFile.c_str(), '.');

	if (ParsedStr.back() != "pgm")
	{
		std::string exeLocation = GetLocationExe(argv[0]) + '\\';
		//l'utilisateur n'a pas rentré un .pgm
		std::cout << ReadFluxFile << " n'est pas un .pgm. Il va donc être transformé\n"
			"Pour ce faire nous utiliserons l'utilitaire 'img2pgm' qui est fourni avec cette application\n";
		const std::string cmd = "\"" + exeLocation + "img2pgm.exe" + "\" " + pwd + "\\" + ReadFluxFile;
		std::cout << "commande : " << cmd << "\n";
		int returnCode = system(cmd.c_str());
		if (returnCode != 0)
			exit(EXIT_FAILURE);
		std::cout << "\n";
		ParsedStr[ParsedStr.size() - 1] = "pgm";
		ReadFluxFile = joinStr(ParsedStr, '.');
	}
	return ReadFluxFile;
}

std::string GetLocationExe(const char* const location)
{
	std::vector<std::string> p = splitStr(location, '\\');
	//On retire la fin du chemin qui le nom de l'exe
	p.pop_back();
	return joinStr(p, '\\');
}