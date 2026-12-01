#include "node.h"

Node::Node()
{
}

void Node::Init(sf::Vector2f initWorldPos, sf::Vector2f initSize, sf::Vector2i gridPosition, sf::Font* myFont, TileType initType)
{
	// Init values
	worldPos = initWorldPos;
	size = initSize;
	gridPos = gridPosition;
	font = myFont;
	// Init fCost to max to flag node hasn't been examined
	fCost = -1;
	// Init h and g to max
	gCost = 0;
	hCost = 0;
	// Init gCost text
	gCostText.setFont(*font);
	gCostText.setString("");
	gCostText.setFillColor(sf::Color::Black);
	sf::Vector2f tempPos = worldPos;
	tempPos.x += 1.0f;
	tempPos.y += 1.0f;
	gCostText.setPosition(sf::Vector2f(tempPos));
	// Init hCost text
	hCostText.setFont(*font);
	hCostText.setString("");
	hCostText.setFillColor(sf::Color::Black);
	tempPos.x += size.x * 0.5f;
	hCostText.setPosition(sf::Vector2f(tempPos));
	// Init fCost text
	fCostText.setFont(*font);
	fCostText.setString("");
	fCostText.setFillColor(sf::Color::Black);
	tempPos.x = worldPos.x + (size.x * 0.3f);
	tempPos.y = worldPos.y + (size.y * 0.5f);
	fCostText.setPosition(sf::Vector2f(tempPos));
	// Init type
	SetType(initType);
}

void Node::Update(Node* startNode, Node* endNode)
{
	shape.setSize(size);
	shape.setPosition(worldPos);
	// Clear colour
	//shape.setFillColor(sf::Color::White);

	// If this is the start node, colour green
	if (startNode)
	{
		if (startNode->gridPos == gridPos)
		{
			shape.setFillColor(sf::Color::Green);
			gCostText.setString("");
			hCostText.setString("");
			fCostText.setString("A");
		}
	}

	// If this is the end node, colour red
	if (endNode)
	{
		if (endNode->gridPos == gridPos)
		{
			shape.setFillColor(sf::Color::Red);
			gCostText.setString("");
			hCostText.setString("");
			fCostText.setString("B");
		}
	}

	// If this is an obstacle, colour black
	if (obstacle)
	{
		shape.setFillColor(sf::Color::Black);
		gCostText.setString("");
		hCostText.setString("");
		fCostText.setString("");
	}
}

void Node::Render(sf::RenderWindow* window)
{
	window->draw(shape);
	window->draw(gCostText);
	window->draw(hCostText);
	window->draw(fCostText);
}

void Node::CalculateFGH(Node* startNode, Node* endNode)
{
	// If not start or end node work out distances
	if (startNode->gridPos != gridPos || endNode->gridPos != gridPos)
	{
		//gCost = CalculateG(startNode);
		//hCost = CalculateH(endNode);
		//fCost = CalculateF();

		// Update text for render
		fCostText.setString(std::to_string(fCost));
		gCostText.setString(std::to_string(gCost));
		hCostText.setString(std::to_string(hCost));
	}
}

int Node::CalculateG(Node* startNode)
{
	int startNodeX, startNodeY;
	startNodeX = startNode->gridPos.x;
	startNodeY = startNode->gridPos.y;
	// x distance
	int xDistance = abs(gridPos.x - startNodeX);
	// y distance
	int yDistance = abs(gridPos.y - startNodeY);
	// Work out which distance is larger
	int greaterDistance;
	if (xDistance != yDistance)
		greaterDistance = xDistance > yDistance ? xDistance : yDistance;
	else
		greaterDistance = xDistance;
	// Work out number of diagonals
	int diagonalsNum = greaterDistance - abs(xDistance - yDistance);

	// Update text for render
	gCostText.setString(std::to_string(gCost));

	return ((greaterDistance - diagonalsNum) * 10) + (diagonalsNum * 14);
}

int Node::CalculateH(Node* endNode)
{
	int endNodeX, endNodeY;
	endNodeX = endNode->gridPos.x;
	endNodeY = endNode->gridPos.y;
	// x distance
	int xDistance = abs(gridPos.x - endNodeX);
	// y distance
	int yDistance = abs(gridPos.y - endNodeY);
	// Work out which distance is larger
	int greaterDistance;
	if (xDistance != yDistance)
		greaterDistance = xDistance > yDistance ? xDistance : yDistance;
	else
		greaterDistance = xDistance;
	// Work out number of diagonals
	int diagonalsNum = greaterDistance - abs(xDistance - yDistance);

	// Set hCost
	hCost = (greaterDistance - diagonalsNum) * 10 + (diagonalsNum * 14);
	// Update text for render
	hCostText.setString(std::to_string(gCost));

	return (greaterDistance - diagonalsNum) * 10 + (diagonalsNum * 14);
}

int Node::CalculateF()
{
	// Calculate cost
	fCost = gCost + hCost;
	// Update text for render
	gCostText.setString(std::to_string(gCost));
	fCostText.setString(std::to_string(fCost));
	return gCost + hCost;
}

void Node::SetType(TileType nextType)
{
	// Change tile visual based on next type
	switch (nextType)
	{
	case TileType::blank:
		fCostText.setString("B");
		break;
	case TileType::pellet:
		fCostText.setString("p");
		break;
	case TileType::power:
		fCostText.setString("P");
		break;
	case TileType::obstacle:
		fCostText.setString("O");
		break;
	default:
		fCostText.setString("E");
		break;
	}
	// Set type to new type
	type = nextType;
}
