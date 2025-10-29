#include "stdafx.h"
#include "Maze.h"
#include <stdexcept>
#include <cctype>
#include <string>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <limits>
#include "LibProfTP2.h"
const char Maze::WALL;
const char Maze::PATH;
const char Maze::START;
const char Maze::END;
const int Maze::CELL_WIDTH;

#pragma region Code fourni
Maze::Maze()
	: width(-1), height(-1), startColumn(-1), startRow(-1), endColumn(-1), endRow(-1), numberOfDisplacements(nullptr), maze(nullptr)
{
}

Maze::~Maze()
{
	for (int i = 0; i < height; ++i)
	{
		delete[] maze[i];
	}
	delete[] maze;

	for (int i = 0; i < height; ++i)
	{
		delete[] numberOfDisplacements[i];
	}
	delete[] numberOfDisplacements;
}

int Maze::getWidth() const
{
	return width;
}

int Maze::getHeight() const
{
	return height;
}

void Maze::parseFromMemory(std::string mazeContent)
{
	std::istringstream is(mazeContent);
	char c;
	is >> width >> height;
	// Espace après la hauteur
	is.get(c);
	initMaze();

	for (int i = 0; i < height; ++i)
	{
		for (int j = 0; j < width; ++j)
		{
			is.get(c);
			if (!(is))
			{
				throw std::runtime_error("Failed to read maze data.");
			}
			else if (c != '\n')
			{
				maze[i][j] = c;
				if (c == START)
				{
					startRow = i;
					startColumn = j;
				}
				if (c == END)
				{
					endRow = i;
					endColumn = j;
				}
			}
			else
				j--;
		}
	}
}

char Maze::getAt(int row, int col) const
{
	if (row < 0 || row >= height || col < 0 || col >= width)
	{
		throw std::out_of_range("Index out of bounds");
	}
	return maze[row][col];
}

int Maze::getNumberOfDisplacementToReachCoordinates(int row, int col) const
{
	int maxSteps = 0;
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (numberOfDisplacements[i][j] > maxSteps)
			{
				maxSteps = numberOfDisplacements[i][j];
			}
		}
	}

	if (nullptr == numberOfDisplacements)
	{
		throw std::runtime_error("Costs not initialized. Call computeCosts() first.");
	}
	return numberOfDisplacements[row][col];
}

bool Maze::isValid() const
{
	return width > 2 && height > 2 && startColumn != -1 && startRow != -1 && endColumn != -1 && endRow != -1;
}

void Maze::computeNumberOfDispacementsWithParamaters(int row, int col, int steps)
{
	if (row < 0 || row >= height || col < 0 || col >= width) // Le départ peux commencer à 0,0 donc si nous avons un coordonnées negative alors nous sommes a gauche ou a droit du labyrinth
	{														 // ensuite grace à la collonne plus tard dans le code on vérifie si c'est un mur.
		return;
	}

	if (maze[row][col] == WALL)
	{
		return;
	}
	if (numberOfDisplacements[row][col] != -1 && numberOfDisplacements[row][col] <= steps) // Ici on vérifie si on est pas déja passé par cette coordonnée. Si la case est égale a -1 et que le nombre dans la case est plus petite
	{																					   // que le nombre pas fait en ce moment ce la veux dire qu'on est déja passé par là.
		return;
	}

	numberOfDisplacements[row][col] = steps;
	computeNumberOfDispacementsWithParamaters(row - 1, col, steps + 1); // haut
	computeNumberOfDispacementsWithParamaters(row + 1, col, steps + 1); // bas
	computeNumberOfDispacementsWithParamaters(row, col - 1, steps + 1); // gauche
	computeNumberOfDispacementsWithParamaters(row, col + 1, steps + 1); // droite
}
// prof
// Attention aux noms de méthodes dans les deux langues. Choisis-en une et garde-la partout.
// SP-1
void Maze::calculerNombrePoints(int row, int col, Queue &pointsQueue, bool **visitedBox) const // Cette méthode récurssirf parcour le labyrinth, et marque les case passé a true dans le tableau
{																							   // de booléen

	if (row < 0 || row >= height || col < 0 || col >= width)
	{
		return;
	}
	if (maze[row][col] == WALL || visitedBox[row][col])
	{
		return;
	}
	visitedBox[row][col] = true;

	if (isdigit(maze[row][col]))
	{
		Block pointsBlock(row, col, maze[row][col]); // Ici on créer directement le block en le rajoutant dans la queue directement.
		pointsQueue.push_back(pointsBlock);
	}

	calculerNombrePoints(row - 1, col, pointsQueue, visitedBox);
	calculerNombrePoints(row + 1, col, pointsQueue, visitedBox);
	calculerNombrePoints(row, col - 1, pointsQueue, visitedBox);
	calculerNombrePoints(row, col + 1, pointsQueue, visitedBox);
}

void Maze::initMaze()
{
	if (maze != nullptr)
	{
		for (int i = 0; i < height; ++i)
		{
			delete[] maze[i];
		}
		delete[] maze;
	}
	maze = new char *[height];
	for (int i = 0; i < height; ++i)
	{
		maze[i] = new char[width];
	}

	numberOfDisplacements = new int *[height];
	for (int i = 0; i < height; ++i)
	{
		numberOfDisplacements[i] = new int[width];
	}
}
#pragma endregion
#pragma region Code à produire
void Maze::display() const
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			char charactar = maze[i][j]; // Ici on récupère le character dans la cellule

			// prof
			// Il fallait utiliser setw ici
			// SP-1
			for (int k = 0; k < CELL_WIDTH; k++) // On ajoute 1 espace avant chaque charactère à afficher
			{
				std::cout << ' ';
			}
			std::cout << charactar; // On affiche le charactère

			// prof
			// Il fallait utiliser setw ici
			for (int l = 0; l < CELL_WIDTH; l++) // On ajoute 1 espace après chaque charactère à afficher
			{
				std::cout << ' ';
			}
		}
		std::cout << std::endl;
	}
}

void Maze::displayNumberOfDisplacements() const
{

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (numberOfDisplacements[i][j] == -1)
			{
				std::cout << " ---";
			}
			else
			{
				std::cout << std::setw(4) << numberOfDisplacements[i][j]; // Setw veux dire set width et permet de définir la largeur que chaque charactère doit occuper à l'affichage.
			}
		}
		std::cout << std::endl;
	}

	// PROF
	// A METTRE EN COMMENTAIRES ET REMPLACER PAR LE CODE ADEQUAT
	// LibProfTP2::displayNumberOfDisplacements(numberOfDisplacements, width, height, CELL_WIDTH);
}

void Maze::computeNumberOfDisplacements()
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			numberOfDisplacements[i][j] = -1; // Ici on initialise le tableau au complet a moins -1 avec les dimensions du labyrinth;
		}
	}
	computeNumberOfDispacementsWithParamaters(startRow, startColumn, 0); // La fonction qui va calculer les chemins possible pour sortir du labyrinth et le marqueras directement dans le tableau numberOfDisplacements.
																		 // Elle retourne toutes les cases ateignables pour atteindre la sortie.
																		 //// PROF
																		 //// A METTRE EN COMMENTAIRES ET REMPLACER PAR LE CODE ADEQUAT
																		 // LibProfTP2::computeNumberOfDisplacements(numberOfDisplacements, maze, width, height, startRow, startColumn, endRow, endColumn);
}

std::vector<std::pair<int, int>> Maze::getPathCoordinates() const // Cette fonction permet de parcourrir le tableau numberOfDisplacements et filtrer les coordonnées valides pour atteindre la sortie.
{
	if (numberOfDisplacements[endRow][endColumn] == -1) // Au cas ou aucun chemin n'a été trouvé pour sortir d'un quelquoncque labyrinth alors la case de la sortie seras à -1. La dernière case du numberOfDisplacements devrait contenir
	{													// contenir le nombre de pas maximum pour sortir du labyrinth.
		throw std::runtime_error("Aucun chemin trouvé");
	}

	// prof
	// Tu ne devais pas utiliser vector ici! C'était un travail sur les piles et files
	// Tu as utilisé des types de données non vus en classe sans en citer la source.
	std::vector<std::pair<int, int>> pathCoordinates;
	int row = endRow;
	int col = endColumn;

	while (!(row == startRow && col == startColumn)) // À chaque iteration on vérifie si nous ne somme pas au départ du labyrinth, car cela signifie que nous avons finis de parcourir le numberOfDisplacements
	{
		pathCoordinates.push_back({row, col});								   // Ici on rajoute directement les coordonnées de la case finale.
		int currentStep = numberOfDisplacements[row][col];					   // Ici nous somme à la fin du numberOfDisplacements qui contient le nombre maximum de pas pour sortir du labyrinth.Donc la prochaine case valide devrait plus petit que le nombre
																			   // de pas maximum pour sortir du labyrinth
		if (row > 0 && numberOfDisplacements[row - 1][col] == currentStep - 1) // Ici on vérifie dans chaque direction quelle case qui a le currentStep -1 commençant par le haut.
		{
			row--; // haut
		}
		else if (row < height - 1 && numberOfDisplacements[row + 1][col] == currentStep - 1)
		{
			row++; // bas
		}
		else if (col > 0 && numberOfDisplacements[row][col - 1] == currentStep - 1)
		{
			col--; // gauche
		}
		else if (col < width - 1 && numberOfDisplacements[row][col + 1] == currentStep - 1)
		{
			col++; // droite
		}
		else
		{
			throw std::runtime_error("Impossible de reconstruire le chemin !");
		}
	}
// prof
// Tu devais utiliser une pile ici, pas un vector
	pathCoordinates.push_back({startRow, startColumn}); // Ici on rajoute les coordonnées de la case de départ.

	return pathCoordinates;
}

void Maze::getPathToExit(Stack &path) const
{

	std::vector<std::pair<int, int>> pathCoordinates = getPathCoordinates(); // Un vector est un tableau qui peut grandir ou rétrécir pendant l’exécution et std::pair est une petite structure qui contient exactement deux valeurs parfait pour stocker des coordonnées.
																			 // En utilisant ce tableau numberOfDisplacements on récupère tous les coordonnés qui mènent vers la sortie.
	for (int i = 0; i < pathCoordinates.size(); i++)
	{
		int row = pathCoordinates[i].first;
		int col = pathCoordinates[i].second; // On parcour le tableau de coordonnées de la sortie en faisant des  blocks avec les charactére sur lesquelles on passe dans le vrai maze 2D pour sortir.
		Block pathBlock(row, col, maze[row][col]);
		path.push(pathBlock);
	}
	/* PROF
	 A METTRE EN COMMENTAIRES ET REMPLACER PAR LE CODE ADEQUAT
	LibProfTP2::getPathToExit(numberOfDisplacements, maze, width, height, startRow, startColumn, endRow, endColumn, path);*/
}

void Maze::findAllPoints(Queue &points) const
{
	bool **visitedBox = new bool *[height];
	for (int i = 0; i < height; i++)
	{
		visitedBox[i] = new bool[width]; // allocation des colonnes
		for (int j = 0; j < width; j++)
		{
			visitedBox[i][j] = false; // initialisation à false de chaque caseé
		}
	}

	calculerNombrePoints(startRow, startColumn, points, visitedBox); // Cette methode initialise la queue avec tous les points présents dans le labyrinth.
	for (int i = 0; i < height; i++)
	{
		delete[] visitedBox[i];
	}
	delete[] visitedBox;

	// PROF
	// A METTRE EN COMMENTAIRES ET REMPLACER PAR LE CODE ADEQUAT
	// LibProfTP2::findAllPoints(maze, width, height, startRow, startColumn, points);
}

#pragma endregion