#include "stdafx.h"
#include "navmesh.h"
#include <assert.h>
#include <fstream>
#include <string>
#include <assert.h>
#include <unordered_map>
#include <queue>
#include <unordered_set>
#include <cmath>
#include <algorithm>
#include "GameShared.hpp"
#include "Palette.hpp"

Navmesh::Navmesh()
{
}
Navmesh::~Navmesh()
{
}

void Navmesh::Init(const char* aObjFile)
{
	myMesh = LoadMesh(aObjFile);
	CreateNodes();
	CalculateConnections();
}

void Navmesh::RenderNavmesh(Tga::DebugDrawer& debugDrawer)
{
	for (int nodeIndex = 0; nodeIndex < myMesh.myIndices.size(); nodeIndex += 3)
	{
		Tga::Vector2f nodeCenter(myNodes[nodeIndex / 3].myPosition.myX, myNodes[nodeIndex / 3].myPosition.myY);
		debugDrawer.DrawCircle(nodeCenter, 5.f, Palette::Brown);

		int index1 = myMesh.myIndices[nodeIndex + 0];
		int index2 = myMesh.myIndices[nodeIndex + 1];
		int index3 = myMesh.myIndices[nodeIndex + 2];

		Tga::Vector2f from = { myMesh.myVertices[index1].myX , myMesh.myVertices[index1].myY };
		Tga::Vector2f to = { myMesh.myVertices[index2].myX, myMesh.myVertices[index2].myY };
		debugDrawer.DrawLine(from, to, Palette::Brown);

		from = { myMesh.myVertices[index1].myX, myMesh.myVertices[index1].myY };
		to = { myMesh.myVertices[index3].myX, myMesh.myVertices[index3].myY };
		debugDrawer.DrawLine(from, to, Palette::Brown);

		from = { myMesh.myVertices[index2].myX, myMesh.myVertices[index2].myY };
		to = { myMesh.myVertices[index3].myX, myMesh.myVertices[index3].myY };
		debugDrawer.DrawLine(from, to, Palette::Brown);
	}
}

void Navmesh::RenderConnections(Tga::DebugDrawer& debugDrawer)
{
	for (const auto& node : myNodes) 
	{
		Tga::Vector2f from = node.myPosition;
		for (int connectionIndex : node.myConnections) 
		{
			if (connectionIndex >= 0 && connectionIndex < myNodes.size()) 
			{
				const Node& connectedNode = myNodes[connectionIndex];
				Tga::Vector2f to = connectedNode.myPosition;
				debugDrawer.DrawLine(from, to, Palette::Brown);
			}
		}
	}
}

const std::vector<Node>& Navmesh::GetNodes() const
{
	return myNodes;
}

int Navmesh::GetNodeIndex(const Tga::Vector2f aPosition) const
{
	int index = -1;

	for (int i = 0; i < myNodes.size(); ++i) 
	{
		if (PointInNode(aPosition, myNodes[i]))
		{
			index = static_cast<int>(i);
			return index;
		}
	}

	return index;
}

int Navmesh::GetNearestNodeIndex(const Tga::Vector2f aPosition) const
{
	float bestDist = D3D10_FLOAT32_MAX;
	int bestIndex = -1;

	for (int i = 0; i < myNodes.size(); ++i)
	{
		float dist = (myNodes[i].myPosition - aPosition).Length();
		if (dist < bestDist)
		{
			bestDist = dist;
			bestIndex = i;
		}
	}

	return bestIndex;
}

void Navmesh::CreateNodes()
{
	myNodes.clear();

	for (int nodeIndex = 0; nodeIndex < myMesh.myIndices.size(); nodeIndex += 3)
	{
		int index1 = myMesh.myIndices[nodeIndex + 0];
		int index2 = myMesh.myIndices[nodeIndex + 1];
		int index3 = myMesh.myIndices[nodeIndex + 2];

		Tga::Vector2f vertex1 = myMesh.myVertices[index1];
		Tga::Vector2f vertex2 = myMesh.myVertices[index2];
		Tga::Vector2f vertex3 = myMesh.myVertices[index3];

		Tga::Vector2f center = (vertex1 + vertex2 + vertex3) / 3.0f;

		Node newNode(center);
		newNode.myIndices[0] = index1;
		newNode.myIndices[1] = index2;
		newNode.myIndices[2] = index3;

		myNodes.push_back(newNode);
	}
}

void Navmesh::CalculateConnections()
{
    for (auto& node : myNodes)
    {
        node.myConnections.fill(-1);
    }

    for (int i = 0; i < myNodes.size(); ++i)
    {
        for (int j = i + 1; j < myNodes.size(); ++j)
        {
            if (NodesShareEdge(myNodes[i], myNodes[j]))
            {
                for (int k = 0; k < 3; ++k)
                {
                    if (myNodes[i].myConnections[k] == -1)
                    {
                        myNodes[i].myConnections[k] = j;
                        break;
                    }
                }

                for (int k = 0; k < 3; ++k)
                {
                    if (myNodes[j].myConnections[k] == -1)
                    {
                        myNodes[j].myConnections[k] = i;
                        break;
                    }
                }
            }
        }
    }
}

bool Navmesh::NodesShareEdge(const Node& nodeA, const Node& nodeB) const
{
	// In a navigation mesh,
	// each triangle shares a global list of vertices
	// rather than having its own independent list of indices starting from 0.
	// This allows different triangles to share vertices,

	int sharedVertices = 0;
	for (int i : nodeA.myIndices)
	{
		for (int j : nodeB.myIndices)
		{
			if (i == j)
			{
				sharedVertices++;
			}
		}
	}

	return sharedVertices == 2; 
}

bool Navmesh::PointInNode(Tga::Vector2f aPoint, const Node& aNode) const
{
	//using triangle point collision

	Tga::Vector2f vertex1 = myMesh.myVertices[aNode.myIndices[0]];
	Tga::Vector2f vertex2 = myMesh.myVertices[aNode.myIndices[1]];
	Tga::Vector2f vertex3 = myMesh.myVertices[aNode.myIndices[2]];

	float x1 = vertex1.x;
	float x2 = vertex2.x;
	float x3 = vertex3.x;

	float y1 = vertex1.y;
	float y2 = vertex2.y;
	float y3 = vertex3.y;

	float nodeArea = std::abs( (x2 -x1)*(y3-y1) - (x3-x1)*(y2-y1) );

	float area1 = abs((x1 - aPoint.x) * (y2 - aPoint.y) - (x2 - aPoint.x) * (y1 - aPoint.y));
	float area2 = abs((x2 - aPoint.x) * (y3 - aPoint.y) - (x3 - aPoint.x) * (y2 - aPoint.y));
	float area3 = abs((x3 - aPoint.x) * (y1 - aPoint.y) - (x1 - aPoint.x) * (y3 - aPoint.y));

	//if the sum of the three areas is equal to the node-area the poin is inside!
	// 
	//direct comparison creates round errors when comparing float-values
	//so instead we check if the difference is smaller than 1
	if ( ((area1 + area2 + area3) - nodeArea) < 1.0f )
	{
		return true;
	}
	return false;
}

Mesh LoadMesh(const char* aObjFile)
{
	Mesh mesh;
	std::fstream meshLoader;
	meshLoader.open(aObjFile, std::ios_base::in);
	assert(meshLoader.is_open() == true && "Error! Couldn't open file!");
	int sizeMultiplier = 700;

	while (meshLoader.eof() == false)
	{
		std::string reader;
		meshLoader >> reader;
		if (reader == "v")
		{
			float x, y, z;
			meshLoader >> x;
			meshLoader >> y;
			meshLoader >> z;
			x *= sizeMultiplier;
			y *= sizeMultiplier;
			z *= sizeMultiplier;
			mesh.myVertices.push_back({ x, z });
		}
		else if (reader == "f")
		{
			int index1, index2, index3;
			int unusedUVIndex;
			char divider;
			meshLoader >> index1;
			meshLoader >> divider;
			meshLoader >> unusedUVIndex;

			meshLoader >> index2;
			meshLoader >> divider;
			meshLoader >> unusedUVIndex;

			meshLoader >> index3;
			meshLoader >> divider;
			meshLoader >> unusedUVIndex;

			mesh.myIndices.push_back(index1 - 1);
			mesh.myIndices.push_back(index2 - 1);
			mesh.myIndices.push_back(index3 - 1);
		}
	}

	return mesh;
}

float Navmesh::GetManhattanDistance(const Tga::Vector2f& aStartPos, const Tga::Vector2f& aEndPos)
{
	float xDiff = std::abs(aEndPos.x - aStartPos.x);
	float yDiff = std::abs(aEndPos.y - aStartPos.y);
	float manhattanDistance = xDiff + yDiff;

	return manhattanDistance;
}

std::vector<int> Navmesh::CalculatePath(int aStartIndex, int aEndIndex)
{
	if (aStartIndex < 0 || aStartIndex >= myNodes.size() || aEndIndex < 0 || aEndIndex >= myNodes.size()) 
	{
		return {};
	}
	//-----------------------------------------------------------------------------------------------------

	for (auto& node : myNodes)
	{
		node.g = 0;
		node.h = 0;
		node.f = 0;
		node.myParent = nullptr;
	}

	std::priority_queue<Node*, std::vector<Node*>, Compare> fronteir;
	std::unordered_set<int> explored;

	Node* startNode = &myNodes[aStartIndex];
	Node* endNode = &myNodes[aEndIndex];
	startNode->g = 0;
	startNode->h = GetManhattanDistance(startNode->myPosition, endNode->myPosition);
	startNode->f = startNode->g + startNode->h;
	fronteir.push(startNode);

	while (!fronteir.empty())
	{
		Node* currentNode = fronteir.top();
		fronteir.pop();

		if (currentNode == endNode)
		{
			std::vector<int> path;
			while (currentNode != nullptr)
			{
				path.push_back(static_cast<int>(currentNode - &myNodes[0])); 
				currentNode = currentNode->myParent;
			}
			std::reverse(path.begin(), path.end());
			return path;
		}

		explored.insert(static_cast<int>(currentNode - &myNodes[0]));

		for (int i = 0; i <= 2; ++i)
		{
			int connection = currentNode->myConnections[i];
			if (connection < 0)
			{
				continue;
			}

			Node* neighbor = &myNodes[connection];

			int neigborNode = static_cast<int>(neighbor - &myNodes[0]);
			if (explored.count(neigborNode))
			{
				continue;
			}

			float accumulatedCost = currentNode->g + GetManhattanDistance(currentNode->myPosition, neighbor->myPosition);

			if (accumulatedCost < neighbor->g || neighbor->g == 0)
			{
				neighbor->g = accumulatedCost;
				neighbor->h = GetManhattanDistance(neighbor->myPosition, endNode->myPosition);
				neighbor->f = neighbor->g + neighbor->h;
				neighbor->myParent = currentNode;

				fronteir.push(neighbor);
			}
		}
	}

	return {}; 
}

std::vector<Portal> Navmesh::BuildPortals(const std::vector<int>& aPath, const Tga::Vector2f& aStart,const Tga::Vector2f& aGoal)
{
	std::vector<Portal> portals;

	// Add aStart as a "degenerate" portal
	portals.push_back({ aStart, aStart });

	for (int i = 0; i < aPath.size() - 1; ++i)
	{
		const Node& current = myNodes[aPath[i]];
		const Node& next = myNodes[aPath[i + 1]];

		// Find two shared vertices
		std::vector<int> sharedIndices;
		for (int iA : current.myIndices)
		{
			for (int iB : next.myIndices)
			{
				if (iA == iB)
				{
					sharedIndices.push_back(iA);
					if (sharedIndices.size() == 2) break;
				}
			}
			if (sharedIndices.size() == 2) break;
		}

		if (sharedIndices.size() == 2)
		{
			Tga::Vector2f v0 = myMesh.myVertices[sharedIndices[0]];
			Tga::Vector2f v1 = myMesh.myVertices[sharedIndices[1]];

			// Determine left and right relative to the direction of the path
			Tga::Vector2f forward = next.myPosition - current.myPosition;
			Tga::Vector2f edge = v1 - v0;

			if (forward.Cross(edge) > 0)
			{
				// v0 is right, v1 is left
				portals.push_back({ v1, v0 });
			}
			else
			{
				// v0 is left, v1 is right
				portals.push_back({ v0, v1 });
			}
		}
	}

	// Add aGoal as "degenerate" portal
	portals.push_back({ aGoal, aGoal });

	return portals;
}

// Simple Stupid Funnel Algorithm
std::vector<Tga::Vector2f> Navmesh::RunFunnel(const std::vector<Portal>& aPortals, Tga::Vector2f aGoal)
{
	if (aPortals.empty())
	{
		return {};
	}

	if (aPortals.size() == 1)
	{
		return { aPortals[0].left };
	}

	std::vector<Tga::Vector2f> path;

	// Initialize
	Tga::Vector2f portalApex = aPortals[0].left;
	Tga::Vector2f portalLeft = aPortals[0].left;
	Tga::Vector2f portalRight = aPortals[0].right;
	int apexIndex = 0;
	int leftIndex = 0;
	int rightIndex = 0;

	path.push_back(portalApex);

	for (int i = 1; i < aPortals.size(); ++i)
	{
		Tga::Vector2f left = aPortals[i].left;
		Tga::Vector2f right = aPortals[i].right;

		// Update right vertex
		if (Tga::Vector2f(portalRight - portalApex).Cross(right - portalApex) >= 0.0f)
		{
			if (portalApex == portalRight || Tga::Vector2f(portalLeft - portalApex).Cross( right - portalApex) <= 0.0f)
			{
				// Tighten the funnel
				portalRight = right;
				rightIndex = i;
			}
			else
			{
				// Right over left, insert left to path and restart scan from portal left point
				path.push_back(portalLeft);

				// Make current left the new apex
				portalApex = portalLeft;
				apexIndex = leftIndex;

				// Reset portal
				portalLeft = portalApex;
				portalRight = portalApex;
				leftIndex = apexIndex;
				rightIndex = apexIndex;

				// Restart from apex
				i = apexIndex;
				continue;
			}
		}

		// Update left vertex
		if (Tga::Vector2f(portalLeft - portalApex).Cross( left - portalApex) <= 0.0f)
		{
			if (portalApex == portalLeft || Tga::Vector2f(portalRight - portalApex).Cross(left - portalApex) >= 0.0f)
			{
				// Tighten the funnel
				portalLeft = left;
				leftIndex = i;
			}
			else
			{
				// Left over right, insert right to path and restart scan from portal right point
				path.push_back(portalRight);

				// Make current right the new apex
				portalApex = portalRight;
				apexIndex = rightIndex;

				// Reset portal
				portalLeft = portalApex;
				portalRight = portalApex;
				leftIndex = apexIndex;
				rightIndex = apexIndex;

				// Restart from apex
				i = apexIndex;
				continue;
			}
		}
	}


	path.push_back(aGoal);

	return path;
}