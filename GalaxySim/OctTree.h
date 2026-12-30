#pragma once
//#include <vector>
#include <array>
#include "ParticleSystem.h"
//#include <SFML/Graphics.hpp>
#include "SFML functions.h"

//#include "Node.h"
class OctTree
{
public:
	class Point {
	public:
		Vector3 pos;

		Vector3 force;

		float mass = 1;

		int index;
		int nearestIndex = -1;
		float nearestDist = 1;
		Point(Vector3 pos, float mass=1, int index=0);
	};
	class Node {
	public:
		Vector3 pos1 = Vector3();
		Vector3 pos2 = Vector3();
		/*
		float x1;
		float y1;
		float z1;
		float x2;
		float y2;
		float z2;*/

		bool leaf = true;
		int childrenIndex[8] = { 0 };
		int myIndex;
		int depth = -1;

		float mass = 0;
		Vector3 centerOfMass;
		float meanAbsoluteDeviation = 0;
		Vector3 force;

		OctTree* tree;

		int pStartIndex = 0;
		int pEndIndex = 0;

		//std::vector<int> points;

		Node(OctTree* itree, int imyIndex);
		void setData(int idepth, Vector3 pos1, Vector3 pos2);
		void Draw(Engine* engine) const;
		int FindNodeOfPoint(Point* p);
		void SortPoints();
		void CalcCenterOfMass();
		void RecursiveCenterOfMass();

		bool Contains(Point* p);
		bool ErrorFunction(Node* node, float dist);

		void Grav(std::vector<int> nodeIndexes);
		void SelfGrav();
		void NodeToNodeGrav(Node* node, Vector3 delta = Vector3(), float dist = 0);
		void NodeToNodeGravSubDiv(Node* node);
		void NodeToNodeGravAllPoints(Node* node);
		void NodeToNodeGravHalfPoints(Node* node);
		void PropagateForce();
		void ApplyForce();
		void Debug(Engine* engine, float offsetX, float offsetY, float offsetZ, float a);
	};
	const int poolSize = 20000;
	int firstBlankNodeIndex = 1;

	const int maxPointsPerNode = 24;
	float theta = 1;
	double G = 0;
	float expo = 2;
	float smoothing = 0.001;

	int operations = 0;

	std::vector<Node> nodeList;
	std::vector<Point> pointList;
	//ParticleSystem* system;
	OctTree(float x1, float y1, float z1, float x2, float y2, float z2);
	void GravParms(float t, double g, float e, float smoothing);
	void Clear();
	void AddPoint(Point p);
	void Draw(Engine* engine);
	void Build();
	void Split(int index);
	void Grav();
	void PointGrav(Point* p, Node* node);
	void Print();

	
};
