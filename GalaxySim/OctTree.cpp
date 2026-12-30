#pragma once
#include <vector>
#include <array>
#include <iostream>
#include <algorithm>
#include <SFML/Graphics.hpp>

#include <omp.h>

#include "OctTree.h"
#include "ParticleSystem.h"
#include "SFML functions.h"


//#include "Node.h"
OctTree::OctTree(float x1, float y1, float z1, float x2, float y2, float z2) {
	//nodeList.push_back(new Node(this, 0, 0, x1, y1, z1, x2, y2, z2));
	for (int i = 0; i < poolSize; i++) {
		nodeList.push_back(Node(this, i));
	}
	nodeList[0].setData(0, Vector3(x1, y1, z1), Vector3(x2, y2, z2)); // set root info
}
void OctTree::GravParms(float t, double g, float e, float s) {
	theta = t;
	G = g;
	expo = e + 1;
	smoothing = s;
}
void OctTree::Clear() {
	for (int i = 0; i < firstBlankNodeIndex; i++) {
		// nott needed
	}
}
void OctTree::Draw(Engine* engine) {
	for (int i = 0; i < firstBlankNodeIndex; i++) {
		if (nodeList[i].leaf)
			nodeList[i].Draw(engine);
	}
}
void OctTree::Build() {
	nodeList[0].pStartIndex = 0;
	nodeList[0].pEndIndex = pointList.size(); //initialise so calcCener of mass works right

	//nodeList[0].CalcCenterOfMass();
	Split(0); // split all nodes starting at root recusivly
}
void OctTree::Split(int index) {
	Node* node = &nodeList[index];
	if (node->pStartIndex == node->pEndIndex)
		return;

	if (node->depth > 14) { std::cout << "depth 15 reached" << std::endl; return; }
	if (firstBlankNodeIndex >= poolSize) { std::cout << "Node Pool out of mem" << std::endl; return; }

	node->leaf = false;
	//*
	Vector3 midpoint = (node->pos1 + node->pos2) / 2;//node->centerOfMass;

	for (int i = 0; i < 8; i++)
		node->childrenIndex[i] = firstBlankNodeIndex + i;

	nodeList[firstBlankNodeIndex + 0].setData(node->depth + 1, Vector3(node->pos1.x, node->pos1.y, node->pos1.z), Vector3(midpoint.x, midpoint.y, midpoint.z));
	nodeList[firstBlankNodeIndex + 1].setData(node->depth + 1, Vector3(midpoint.x, node->pos1.y, node->pos1.z), Vector3(node->pos2.x, midpoint.y, midpoint.z));

	nodeList[firstBlankNodeIndex + 2].setData(node->depth + 1, Vector3(node->pos1.x, midpoint.y, node->pos1.z), Vector3(midpoint.x, node->pos2.y, midpoint.z));
	nodeList[firstBlankNodeIndex + 3].setData(node->depth + 1, Vector3(midpoint.x, midpoint.y, node->pos1.z), Vector3(node->pos2.x, node->pos2.y, midpoint.z));


	nodeList[firstBlankNodeIndex + 4].setData(node->depth + 1, Vector3(node->pos1.x, node->pos1.y, midpoint.z), Vector3(midpoint.x, midpoint.y, node->pos2.z));
	nodeList[firstBlankNodeIndex + 5].setData(node->depth + 1, Vector3(midpoint.x, node->pos1.y, midpoint.z), Vector3(node->pos2.x, midpoint.y, node->pos2.z));

	nodeList[firstBlankNodeIndex + 6].setData(node->depth + 1, Vector3(node->pos1.x, midpoint.y, midpoint.z), Vector3(midpoint.x, node->pos2.y, node->pos2.z));
	nodeList[firstBlankNodeIndex + 7].setData(node->depth + 1, Vector3(midpoint.x, midpoint.y, midpoint.z), Vector3(node->pos2.x, node->pos2.y, node->pos2.z));
	firstBlankNodeIndex += 8;

	node->SortPoints();
}
void OctTree::Grav() {
	operations = 0;
	//std::vector<int> nodeIndexesLower = std::vector<int>();
	//nodeIndexesLower.push_back(0);
	//*
	for (int i = 0; i < firstBlankNodeIndex; i++) {
		nodeList[i].CalcCenterOfMass();
	}
	//*/
	//nodeList[0].RecursiveCenterOfMass(); // not working
	nodeList[0].Grav({0});

	nodeList[0].PropagateForce();
	for (int i = 0; i < firstBlankNodeIndex; i++) {
		if (nodeList[i].leaf) {
			nodeList[i].ApplyForce();
		}
	}
}
void OctTree::Print() {
	std::cout << "NodePoolSize: " << poolSize << " ActiveNodes: " << firstBlankNodeIndex << std::endl;
	for (int i = 0; i < firstBlankNodeIndex; i++) {
		std::cout << "Index: " << i;
		std::cout << " Leaf: " << nodeList[i].leaf;
		std::cout << " Points: " << nodeList[i].pEndIndex - nodeList[i].pStartIndex;
		std::cout << " PointsIndexs: " << nodeList[i].pStartIndex << "-" << nodeList[i].pEndIndex;
		//std::cout << " X1: " << nodeList[i].x1;
		//std::cout << " Y1: " << nodeList[i].y1;
		//std::cout << " Z1: " << nodeList[i].z1;
		//std::cout << " X2: " << nodeList[i].x2;
		//std::cout << " Y2: " << nodeList[i].y2;
		//std::cout << " Z2: " << nodeList[i].z2;
		std::cout << std::endl;
	}
}
OctTree::Point::Point(Vector3 ipos, float imass, int iindex) {
	pos = ipos;

	mass = imass;

	index = iindex;
}
OctTree::Node::Node(OctTree* itree, int imyIndex) {
	tree = itree;
	myIndex = imyIndex;
}
void OctTree::Node::setData(int idepth, Vector3 ipos1, Vector3 ipos2) {
	depth = idepth;
	pos1 = ipos1;
	pos2 = ipos2;
}
void OctTree::Node::Draw(Engine* engine) const {
	engine->drawCube(pos1.x, pos1.y, pos1.z, pos2.x, pos2.y, pos2.z);
}
void OctTree::AddPoint(Point p) {
	pointList.push_back(p);
	nodeList[0].pEndIndex++;
}
int OctTree::Node::FindNodeOfPoint(Point* p) {
	if (leaf) { return -1; }
	for (int i = 0; i < 8; i++) {
		if (tree->nodeList[childrenIndex[i]].Contains(p)) {
			return i;
		}
	}
	return 1;
}
void OctTree::Node::SortPoints() {
	if (leaf)
		return;
	std::vector<int> workingLists[8];
	std::vector<Point> copyList;
	for (int i = pStartIndex; i < pEndIndex; i++) {
		workingLists[FindNodeOfPoint(&tree->pointList[i])].push_back(i);
	}
	for (int i = 0; i < 8; i++) {
		for (int i2 = 0; i2 < workingLists[i].size(); i2++) {
			copyList.push_back(tree->pointList[workingLists[i][i2]]);
		}
	}
	std::copy(copyList.begin(), copyList.end(), tree->pointList.begin() + pStartIndex);

	int s = pStartIndex;
	for (int i = 0; i < 8; i++) {
		tree->nodeList[childrenIndex[i]].pStartIndex = s;
		s += workingLists[i].size();
		tree->nodeList[childrenIndex[i]].pEndIndex = s;
		//std::cout << "sorting ... list size:" << workingLists[i].size() << std::endl;
	}
	for (int i = 0; i < 8; i++) {
		//tree->nodeList[childrenIndex[i]].CalcCenterOfMass();
		if (tree->nodeList[childrenIndex[i]].pEndIndex - tree->nodeList[childrenIndex[i]].pStartIndex > tree->maxPointsPerNode) {
			tree->Split(childrenIndex[i]);
		}
	}
}
void OctTree::Node::CalcCenterOfMass() {
	mass = 0;
	centerOfMass = Vector3();
	meanAbsoluteDeviation = 0;

	if (pStartIndex == pEndIndex)
		return;

	for (int i = pStartIndex; i < pEndIndex; i++) {
		Point* p = &tree->pointList[i];
		mass += p->mass;
		centerOfMass += p->pos * p->mass;
	}
	centerOfMass /= mass;
	
	for (int i = pStartIndex; i < pEndIndex; i++) {
		Point* p = &tree->pointList[i];
		float d = (centerOfMass - p->pos).getLength();
		meanAbsoluteDeviation += d * p->mass;
	}
	meanAbsoluteDeviation /= mass;
}
void OctTree::Node::RecursiveCenterOfMass() {
	if (leaf) {
		CalcCenterOfMass();
	}
	else {
		for (int i = 0; i < 8; i++) {
			tree->nodeList[childrenIndex[i]].RecursiveCenterOfMass();
		}

		mass = 0;
		centerOfMass = Vector3();
		for (int i = 0; i < 8; i++) {
			Node* node = &tree->nodeList[childrenIndex[i]];
			mass += node->mass;
			centerOfMass += node->centerOfMass * node->mass;
		}
		centerOfMass /= mass; // divide by total mass to get weighted avg

		meanAbsoluteDeviation = 0;
		for (int i = 0; i < 8; i++) {
			Node* node = &tree->nodeList[childrenIndex[i]];
			float d = (node->centerOfMass - centerOfMass).getLength() + node->meanAbsoluteDeviation;
			meanAbsoluteDeviation += d * node->mass;
		}
		meanAbsoluteDeviation /= mass;
	}
}
bool OctTree::Node::Contains(Point* p) {
	if (p->pos.x <= pos2.x && p->pos.x > pos1.x &&
		p->pos.y <= pos2.y && p->pos.y > pos1.y &&
		p->pos.z <= pos2.z && p->pos.z > pos1.z)
		return true;
	else
		return false;
}
bool OctTree::Node::ErrorFunction(Node* node, float dist) {
	return (dist > (std::hypot(meanAbsoluteDeviation, node->meanAbsoluteDeviation)) * tree->theta);
}
void OctTree::Node::Grav(std::vector<int> nodeIndexes) {
	std::vector<int> nodeIndexesLower = std::vector<int>();
	for (int i = 0; i < nodeIndexes.size(); i++) {
		int ind = nodeIndexes[i];
		Node* other = &tree->nodeList[ind];

		Vector3 delta = other->centerOfMass - centerOfMass;

		float dist = delta.getLength();

		if (!leaf) {
			if (ErrorFunction(other, dist)) {
				NodeToNodeGrav(other, delta, dist);
			}
			else {
				if (!other->leaf) {
					for (int i2 = 0; i2 < 8; i2++) {
						nodeIndexesLower.push_back(other->childrenIndex[i2]);
					}
				}
				else {
					nodeIndexesLower.push_back(ind);
				}
			}
		}
		else {
			if (other == this)
				continue;
			if (ErrorFunction(other, dist)) {
				NodeToNodeGrav(other, delta, dist);
			}
			else if (dist > other->meanAbsoluteDeviation * tree->theta) {
				NodeToNodeGravHalfPoints(other);
			}
			else if (dist > meanAbsoluteDeviation * tree->theta) {
				other->NodeToNodeGravHalfPoints(this);
			}
			else {
				NodeToNodeGravAllPoints(other);
			}
		}
	}
	if (!leaf) {
		for (int i = 0; i < 8; i++) {
			tree->nodeList[childrenIndex[i]].Grav(nodeIndexesLower);
		}
	}
	/*
	for (int i = 0; i < nodeIndexes.size(); i++) {
		int ind = nodeIndexes[i];
		Node* node = &tree->nodeList[ind];
		//std::cout << myIndex << " " << nodeIndexes[i] << std::endl;
		Vector3 dif = node->centerOfMass - centerOfMass;

		float dist = dif.getLength();
		if ((ErrorFunction(node, dist) || leaf) && !(node == this)) {
			NodeToNodeGrav(node);
		}
		else if (!node->leaf) {
			for (int i2 = 0; i2 < 8; i2++) {
				if (tree->nodeList[node->childrenIndex[i2]].leaf && leaf) {
					NodeToNodeGravAllPoints(node);
				}
				else {
					nodeIndexesLower.push_back(node->childrenIndex[i2]); // add unprossed node's children
				}
			}
		}
		else {
			if (!leaf) {
				nodeIndexesLower.push_back(ind);
			}
			else {
				NodeToNodeGravAllPoints(node); // if both are leaf do node to node grav all particles
			}
		}
	}
	if (!leaf) {
		for (int i = 0; i < 8; i++) {
			tree->nodeList[childrenIndex[i]].Grav(nodeIndexesLower);
		}
	}
	else {
		SelfGrav();
		//*
		for (int i = 0; i < nodeIndexesLower.size(); i++) {
			Node* node = &tree->nodeList[i];
			NodeToNodeGrav(node);
			//NodeToNodeGravSubDiv(node);
		}
		
	}
	*/
}
void OctTree::Node::SelfGrav() {
	//std::cout << "depth " << depth << " node index " << myIndex << " indexes " << pStartIndex << " " << pEndIndex << std::endl;
	for (int i = pStartIndex; i < pEndIndex; i++) {
		Point* p1 = &tree->pointList[i];
		for (int i2 = i + 1; i2 < pEndIndex; i2++) {
			tree->operations++;
			//std::cout << i << " " << i2 << std::endl;
			
			Point* p2 = &tree->pointList[i2];

			Vector3 dif = p2->pos - p1->pos;

			const float dist = dif.getLength();

			const float force = 2 * p1->mass * p2->mass * tree->G / powf(dist + tree->smoothing, tree->expo);

			p1->force += dif * force;

			p2->force -= dif * force;
		}
	}
}
void OctTree::Node::NodeToNodeGrav(Node* node, Vector3 delta, float dist) { // recusive function
	if (this == node)
		return;
	if (delta.x == 0 && delta.y == 0 && delta.z == 0)
		delta = node->centerOfMass - centerOfMass;
	if (dist == 0)
		float dist = delta.getLength();

	float f = mass * node->mass * tree->G / powf(dist + tree->smoothing, tree->expo);

	force += delta * f;

	node->force -= delta * f;
}
void OctTree::Node::NodeToNodeGravSubDiv(Node* node) { // recusive function
	if ((node == this)) // handeled in self grav
		return;
	Vector3 dif = node->centerOfMass - centerOfMass;

	const float dist = dif.getLength();

	if (ErrorFunction(node, dist) || node->leaf) {
		float f = mass * node->mass * tree->G / powf(dist, tree->expo); // prevent same name

		force += dif * f;

		node->force -= dif * f;
	}
	else if (node->leaf) {
		NodeToNodeGravAllPoints(node);
	}
	else {
		for (int i = 0; i < 8; i++) {
			NodeToNodeGravSubDiv(&tree->nodeList[node->childrenIndex[i]]);
		}
	}
}
void OctTree::Node::NodeToNodeGravAllPoints(Node* node) { // recusive function
	for (int i = pStartIndex; i < pEndIndex; i++) {
		Point* p1 = &tree->pointList[i];
		for (int i2 = node->pStartIndex; i2 < node->pEndIndex; i2++) {
			Point* p2 = &tree->pointList[i2];

			Vector3 dif = p2->pos - p1->pos;

			const float dist = dif.getLength();


			const float force = p1->mass * p2->mass * tree->G / powf(dist + tree->smoothing, tree->expo);

			p1->force += dif * force;

			p2->force -= dif * force;
		}
	}
}
void OctTree::Node::NodeToNodeGravHalfPoints(Node* node) { // recusive function
	for (int i = pStartIndex; i < pEndIndex; i++) {
		Point* p = &tree->pointList[i];
		
		Vector3 dif = node->centerOfMass - p->pos;

		float dist = dif.getLength();

		float force = p->mass * node->mass * tree->G / powf(dist + tree->smoothing, tree->expo);

		p->force += dif * force;

		node->force -= dif * force;
	}
}
void OctTree::Node::PropagateForce() {
	if (leaf)
		return;
	for (int i = 0; i < 8; i++) {
		Node* node = &tree->nodeList[childrenIndex[i]];
		node->force += force * node->mass / mass;
	}
	for (int i = 0; i < 8; i++) {
		tree->nodeList[childrenIndex[i]].PropagateForce();
	}
}
void OctTree::Node::ApplyForce() {
	for (int i = pStartIndex; i < pEndIndex; i++) {
		Point* p = &tree->pointList[i];
		p->force += force / mass * p->mass;
	}
}
/*
void OctTree::Node::Debug(Engine* engine, float offsetX, float offsetY, float offsetZ, float a) {
	for (int i = 0; i < tree->nodeList.size(); i++) {
		Node* node = &tree->nodeList[i];
		if (node == this) { Draw(engine); continue; }
		float dist = sqrt(powf(centerOfMassX - node->centerOfMassX, 2) + powf(centerOfMassY - node->centerOfMassY, 2) + powf(centerOfMassZ - node->centerOfMassZ, 2));
		if ((dist / (node->meanAbsoluteDeviation + meanAbsoluteDeviation)) > a) {
			node->Draw(engine);
		}
		else {
			node->Draw(engine);
		}
	}
}
*/