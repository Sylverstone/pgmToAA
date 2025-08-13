#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <string>

#ifdef _WIN32
#include <Windows.h>
#endif //_WIN32

#include "fonction.h"
#include "pgmToAA_cui.h"
#include <filesystem>

int main(int argc, char* argv[])
{

	// Affichage des caractères spéciaux sous Windows
	#ifdef _WIN32
	::SetConsoleCP(CP_UTF8);
	::SetConsoleOutputCP(CP_UTF8);
	#endif //_WIN32
	// Afficher les arguments du programme

	std::string ReadFluxFile, outputFile, paletteFile;
	std::string NewWidth, NewHeight;	
	std::vector<std::string> val = verifcationArg(argc, argv);
	ReadFluxFile = val[0];
	outputFile = val[1];
	paletteFile = val[2];
	NewWidth = val[3];
	NewHeight = val[4];
	
	// Choix du nom de fichier par l'utilisateur si pas rentrer en ligne de commande
	ReadFluxFile = LookIfFileIsPgm(AfficheFichierPWD(ReadFluxFile),argv, std::filesystem::current_path().string());
	
	// Ouverture des fichiers et tests	
    std::ifstream ReadFlux(ReadFluxFile, std::ios_base::binary);
	std::ifstream fluxPalette(paletteFile);
	std::ofstream OutputFileFlux;

	if (outputFile != " ") // Si le fichier d'output a été renseigné
	{
		OutputFileFlux = std::ofstream(outputFile);
		CheckIfOpen(OutputFileFlux,outputFile);
	}

	
	std::cout << "Vérification de l'ouverture du fichier " << ReadFluxFile << "\n";
	CheckIfOpen(ReadFlux, ReadFluxFile);
	std::cout << "Bon\n";
	std::cout << "Vérification de la palette " << paletteFile << "\n";
	CheckIfOpen(fluxPalette, paletteFile);
	std::cout << "Bon\n";

	// Création de tableaux pour la gestion des palettes
	std::vector<std::string> ElementsPalette;
	std::vector<int> borneElementsPalette;

	ElementsPalette = getElementsOfFile(fluxPalette);

	double intervalle = (double)256 / (double)ElementsPalette.size(); // Pour s'adapter à toutes les tailles de palette
	double AddValue = (intervalle - 1);

	for(size_t i = 0; i < ElementsPalette.size(); ++i)
	{
		borneElementsPalette.push_back((int)AddValue); //on ne veut que des valeurs entières
		AddValue += intervalle;
	}
	
	// Décodage de l'entête du fichier
	// Ajout des variables utiles
	std::cout << "Décodage de l'entête du fichier\n";
	std::string Ignore, CaractereMagique, CodagePixel;
	double OriginWidth, OriginHeight;
	ReadFlux >> CaractereMagique;	
	std::getline(ReadFlux >> std::ws, Ignore);
	ReadFlux >> OriginWidth >> OriginHeight;
	ReadFlux >> CodagePixel;
	std::cout << "Fin\n";

	if (NewWidth == " ")
	{
		NewWidth = std::to_string(OriginWidth);
		NewHeight = std::to_string(OriginHeight);
	}

	if (std::stoi(NewWidth) > OriginWidth)
	{
		NewWidth = std::to_string(OriginWidth);
	}
	if (std::stoi(NewHeight) > OriginHeight)
	{
		NewHeight = std::to_string(OriginHeight);
	}


	// Affichage de l'entête du fichier
	int pixel = afficheInfoPgm(OriginWidth, CodagePixel, CaractereMagique, OriginHeight);

	// Création et lecture de la mémoire
	std::vector<unsigned char> donnees(pixel);
	ReadFlux.read((char*)(donnees.data()), pixel);

	
	std::cout << "Début de la génération\n";
	afficheResult(outputFile, pixel, OutputFileFlux,
		donnees, ElementsPalette, borneElementsPalette,std::stod(NewWidth),std::stod(NewHeight),
		OriginWidth,OriginHeight);

	return 0;
}