#pragma once
#include <vector>
#include <array>
#include <tge/drawers/DebugDrawer.h>

struct Node
{
	Tga::Vector2f myPosition;
	std::array<int, 3> myConnections;
	std::array<int, 3> myIndices;
	float g; //exact cost to travel
	float h; //estimated cost to travel
	float f; //composed travel cost

	Node* myParent;

	Node(Tga::Vector2f aPosition)
		: myPosition(aPosition), g(0), h(0), f(0), myParent(nullptr)
	{
		myConnections.fill(-1); 
		myIndices.fill(-1);
	}
};

struct Mesh
{
	std::vector<Tga::Vector2f> myVertices;
	std::vector<int> myIndices;
};

struct Compare
{
	bool operator()(Node* a, Node* b)
	{
		return a->f > b->f;
	}
};

struct Portal
{
	Tga::Vector2f left;
	Tga::Vector2f right;
};

Mesh LoadMesh(const char* aObjFile);

class Navmesh
{
public:

	Navmesh();
	~Navmesh();

	void Init(const char* aObjFile);
	void RenderNavmesh(Tga::DebugDrawer& debugDrawer);
	void RenderConnections(Tga::DebugDrawer& debugDrawer);
	const std::vector<Node>& GetNodes() const;
	int	GetNodeIndex(const Tga::Vector2f aPosition) const;
	int GetNearestNodeIndex(const Tga::Vector2f aPosition) const;

	std::vector<int> CalculatePath(int aStartIndex, int anEndIndex);

	//Funneling
	std::vector<Portal> BuildPortals(const std::vector<int>& aPath, const Tga::Vector2f& aStart, const Tga::Vector2f& aGoal);
	std::vector<Tga::Vector2f> RunFunnel(const std::vector<Portal>& aPortals, Tga::Vector2f aGoal);


private:

	std::vector<Node> myNodes;
	Mesh myMesh;
	std::vector<Tga::Vector2f> myPath;
	std::vector<Tga::Vector2f> mySmoothPath;

	void CreateNodes();
	void CalculateConnections();
	float GetManhattanDistance(const Tga::Vector2f& aStartPos, const Tga::Vector2f& aEndPos);
	bool NodesShareEdge(const Node& nodeA, const Node& nodeB) const;

	bool PointInNode(Tga::Vector2f aPoint, const Node& aNode) const;
};
