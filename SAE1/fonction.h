#pragma once

#include <string>
#include <vector>
#include <array>
#include <fstream>

std::string convertirEnPalette(int chiffre, std::vector<int> BorneElements, std::vector<std::string> Palette);
std::vector<std::string> verifcationArg(int argc, char* argv[]);

std::vector<std::string> getElementsOfFile(std::ifstream& flux);

void CheckIfOpen(std::ifstream& Flux, std::string& FluxName);
void CheckIfOpen(std::ofstream& Flux, std::string& FluxName);
std::vector<std::string> splitStr(const char* str, char delimiter);
std::string joinStr(std::vector<std::string>& str, char joineur);

std::string LookIfFileIsPgm(std::string ReadFluxFile, char* argv[], const std::string pwd);
std::string GetLocationExe(const char* const location);