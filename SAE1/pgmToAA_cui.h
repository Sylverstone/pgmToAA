#pragma once
#include <string>
#include <vector>
#include <fstream>

void afficheResult(std::string outputFile, int pixel,
	std::ofstream& OutputFileFlux, std::vector<unsigned char>& donnees,
	std::vector<std::string>& ElementsPalette, std::vector<int>& borneElementsPalette,
	double width, double height, double OriginWidth, double OriginHeight);

int afficheInfoPgm(double largeur, std::string& CodagePixel, std::string& CaractereMagique, double hauteur);

std::string AfficheFichierPWD(std::string& FileName);