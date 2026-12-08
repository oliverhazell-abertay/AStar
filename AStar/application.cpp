#include "application.h"
#include <iostream>
#include <algorithm>
#include <thread>
#include <chrono>

#define ORTH_COST 10
#define DIAG_COST 14

Application::Application()
{

}

void Application::Init(sf::RenderWindow* wind)
{
    window = wind;
    myFont.loadFromFile("C:\\Users\\olive\\Documents\\Portfolio\\AStar\\AStar\\Fonts\\OpenSans-Light.ttf");
    // Init grid
    InitGrid();
}

void Application::CleanUp()
{
    delete window;
    window = NULL;

    delete startNode;
    startNode = NULL;

    delete endNode;
    endNode = NULL;
}

int Application::Update()
{
    while (window->isOpen())
    {
        HandleInput();
        // Update nodes
        for (int i = 0; i < gridWidth; i++)
        {
            for (int j = 0; j < gridHeight; j++)
            {            
                grid[i][j].Update(startNode, endNode);
            }
        }
        // Render
        Render();
    }

    return 0;
}

void Application::HandleInput()
{
    // Input
    window->setKeyRepeatEnabled(false);
    sf::Event event;
    while (window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window->close();
        // ESC - Close window
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
            window->close();
        // Space bar - Find path between nodes
        if (event.type == sf::Event::KeyReleased)
        {
            if (event.key.code == sf::Keyboard::Space)
            {
                if (startNode && endNode)
                {
                    if (FindPath())
                    {
                        cout << "Path found!\n";
                    }
                    else
                    {
                        cout << "Returned false!\n";
                    }
                    ColourPath();
                }
            }
        }
        // R - Reset grid
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
        {
            InitGrid();
        }
        // Left Mouse button - Assign start node
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
        {
            startNode = FindGridSquareCollision(window);
        }
        // Right Mouse button - Assign end node
        if (sf::Mouse::isButtonPressed(sf::Mouse::Right))
        {
            endNode = FindGridSquareCollision(window);
        }
        // Middle Mouse button - Assign obstacle
        if (sf::Mouse::isButtonPressed(sf::Mouse::Middle))
        {
            FindGridSquareCollision(window)->obstacle = true;
        }
    }
}

void Application::Render()
{
    // Main render
    window->clear();
    // Draw grid
    for (int i = 0; i < gridWidth; i++)
    {
        for (int j = 0; j < gridHeight; j++)
        {
            grid[i][j].Render(window);
        }
    }
    window->display();
}

void Application::InitGrid()
{
    for (int i = 0; i < gridWidth; i++)
    {
        for (int j = 0; j < gridHeight; j++)
        {
            // Variables
            grid[i][j].Init(sf::Vector2f(shapeWidth * i, shapeHeight * j), sf::Vector2f(shapeWidth, shapeHeight), sf::Vector2i(i, j), &myFont);
            grid[i][j].shape.setFillColor(sf::Color::White);
            grid[i][j].shape.setOutlineColor(sf::Color::Black);
            grid[i][j].shape.setOutlineThickness(4.0f);
            // Neighbours
            // North
            if (j > 0)
                grid[i][j].neighboursOrth.push_back(sf::Vector2i(i, j - 1));
            // South
            if (j < gridHeight - 1)
                grid[i][j].neighboursOrth.push_back(sf::Vector2i(i, j + 1));
            // East
            if (i < gridWidth - 1)
                grid[i][j].neighboursOrth.push_back(sf::Vector2i(i + 1, j));
            // West
            if (i > 0)
                grid[i][j].neighboursOrth.push_back(sf::Vector2i(i - 1, j));
            // North west
            if(i > 0 && j > 0)
                grid[i][j].neighboursDiag.push_back(sf::Vector2i(i - 1, j - 1));
            // North east
            if (i < gridWidth - 1 && j > 0)
                grid[i][j].neighboursDiag.push_back(sf::Vector2i(i + 1, j - 1));
            // South west
            if (i > 0 && j < gridHeight - 1)
                grid[i][j].neighboursDiag.push_back(sf::Vector2i(i - 1, j + 1));
            // South east
            if (i < gridWidth - 1 && j < gridHeight - 1)
                grid[i][j].neighboursDiag.push_back(sf::Vector2i(i + 1, j + 1));
        }
    }
}

Node* Application::FindGridSquareCollision(sf::RenderWindow* window)
{
    auto mouse_pos = sf::Mouse::getPosition(*window); // Mouse position relative to the window
    auto translated_pos = window->mapPixelToCoords(mouse_pos); // Mouse position translated into world coordinates

    for (int i = 0; i < gridWidth; i++)
    {
        for (int j = 0; j < gridHeight; j++)
        {
            if (grid[i][j].shape.getGlobalBounds().contains(translated_pos))
            {
                return &grid[i][j];
            }
        }
    }
    return nullptr;
}

bool Application::FindPath()
{
    // Add start node to open
    startNode->CalculateF();
    openNodes.push(make_pair(startNode->GetFCost(), startNode->gridPos));
    Node* currentNode;
    bool pathFound = false;
    // Init closed list 
    for (int i = 0; i < gridWidth; i++)
    {
        for (int j = 0; j < gridHeight; j++)
        {
            closedNodes[gridWidth][gridHeight] = false;
        }
    }
    // Loop to find path
    while (!pathFound)
    {
        // If openNodes are empty, no path is possible
        if (openNodes.empty())
        {
            cout << "No path possible!\n";
            return pathFound;
        }
        // Take node with lowest f cost
        Pair currentNodePair = openNodes.top();
        currentNode = &grid[currentNodePair.second.x][currentNodePair.second.y];
        currentNode->shape.setFillColor(sf::Color::Yellow);
        // Remove from open, add to closed
        openNodes.pop();
        closedNodes[currentNodePair.second.x][currentNodePair.second.x] = true;
        // If current node is the target node, path found
        if (currentNode == endNode)
        {
            pathFound = true;
        }
        // If not, add neighbours of current node to open list
        else
        {
            // Calculate distance to each neighbour node
            // Orthogonal neighbours
            for (auto& neighbourOrth : currentNode->neighboursOrth)
            {
                CalculateNeighbourDistance(neighbourOrth, currentNode, ORTH_COST);
            }
            // Diagonal neighbours
            for (auto neighbourDiag : currentNode->neighboursDiag)
            {
               
            }
        }
    }
    // If it made it out the loop, path found
    return true;
}

void Application::ColourPath()
{
    // Colour path
    Node* currentNode = endNode;
    while (currentNode != startNode)
    {
        currentNode->shape.setFillColor(sf::Color::Blue);
        currentNode = &grid[currentNode->parentGridPos.x][currentNode->parentGridPos.y];
    }
}

void Application::CalculateNeighbourDistance(sf::Vector2i examGridPos, Node* currentNode, int moveCost)
{
    Node* examNode = &grid[examGridPos.x][examGridPos.y];
    // If neighbour isn't an obstacle or in closed list
    if (!examNode->obstacle && !closedNodes[examGridPos.x][examGridPos.y])
    {
        // If neighbour isn't in open, add to open and make parent
        if (examNode->GetFCost() == -1)
        {
            // Calculate values        
            examNode->SetFCost(CalculateFCost(examNode->gridPos));
            // Add parent to currentnode
            examNode->parentGridPos = currentNode->gridPos;
            // Add to open list
            Pair tempPair = make_pair(examNode->GetFCost(), examNode->gridPos);
            openNodes.push(tempPair);
        }
    }
}

int Application::CalculateFCost(sf::Vector2i currentGridPos)
{
    int gCost = CalculateManhattanDistance(currentGridPos, startNode->gridPos);
    int hCost = CalculateManhattanDistance(currentGridPos, endNode->gridPos);

    return gCost + hCost;
}

int Application::CalculateManhattanDistance(sf::Vector2i startGridPos, sf::Vector2i endGridPos)
{
    // x distance
    int xDistance = abs(startGridPos.x - endGridPos.x);
    // y distance
    int yDistance = abs(startGridPos.y - endGridPos.y);
    // Work out which distance is larger
    int greaterDistance;
    if (xDistance != yDistance)
        greaterDistance = xDistance > yDistance ? xDistance : yDistance;
    else
        greaterDistance = xDistance;
    // Work out number of diagonals
    int diagonalsNum = greaterDistance - abs(xDistance - yDistance);

    //// Set hCost
    //int hCost = (greaterDistance - diagonalsNum) * ORTH_COST + (diagonalsNum * DIAG_COST);
    int cost = (xDistance + yDistance) * ORTH_COST;
    return (cost);
}