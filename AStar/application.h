#pragma once
#include <SFML/Graphics.hpp>
#include "node.h"
#include <list>
#include <set>
#include <queue>
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 900

using namespace std;

typedef pair<int, sf::Vector2i> Pair;

struct comparePairs
{
	bool operator()(Pair a, Pair b)
	{
		return a.first > b.first;
	}
};

class Application
{
public:
	Application();
	void Init(sf::RenderWindow*);
	void CleanUp();
	int Update();
	void HandleInput();
	void Render();
	void InitGrid();
	Node* FindGridSquareCollision(sf::RenderWindow*);
	bool FindPath();
	void ColourPath();
	void CalculateNeighbourDistance(sf::Vector2i, Node*, int);
	int CalculateFCost(sf::Vector2i);
	int CalculateManhattanDistance(sf::Vector2i, sf::Vector2i);
	int CalculateHCost(sf::Vector2i, sf::Vector2i);
	// Grid consts
	const static int gridWidth = 19;
	const static int gridHeight = 11;
	const float shapeWidth = WINDOW_WIDTH / gridWidth;
	const float shapeHeight = WINDOW_HEIGHT / gridHeight;
	// Path
	bool findingPath = false;
	vector<Node*> path;
	Node* startNode;
	Node* endNode;
	// Open and closed lists
	priority_queue<Pair, vector<Pair>, comparePairs> openNodes;
	bool closedNodes[gridWidth][gridHeight];
	// Grid array
	Node grid[gridWidth][gridHeight];
	// SFML
	sf::RenderWindow* window;
	sf::Font myFont;
};
