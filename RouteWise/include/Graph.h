#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include "Queue.h"
#include "Stack.h"
#include "Heap.h"
using namespace std;

struct VertexNode;

struct EdgeNode
{
    VertexNode *vertex;
    float weight;
    EdgeNode *next;

    EdgeNode();
    EdgeNode(VertexNode *v, float w);
};

struct VertexNode
{
    string data;
    VertexNode *next;
    EdgeNode *edges;
    bool visited;
    float dist;
    VertexNode *prev;

    VertexNode();
    VertexNode(const string &d);
};

struct NodeDist
{
    VertexNode *vertex;
    float dist;

    NodeDist();
    NodeDist(VertexNode *v, float d);
};

struct EdgeCand
{
    VertexNode *from;
    VertexNode *to;
    float weight;

    EdgeCand(VertexNode *f = nullptr, VertexNode *t = nullptr, float w = 0.0f);
};

class Graph
{
private:
    VertexNode *head;
    VertexNode *tail;

    VertexNode *findVertex(const string &name) const;
    void resetScratch() const;
    static bool minDistCompare(NodeDist a, NodeDist b);
    static bool minWeightCompare(EdgeCand a, EdgeCand b);

public:
    Graph();
    ~Graph();

    void addVertex(const string &name);
    bool containsVertex(const string &name) const;
    void addEdge(const string &a, const string &b, float weight);
    bool isAdjacent(const string &a, const string &b) const;
    int locationCount() const;
    int edgeCount() const;
    bool loadFromFile(const string &filename);

        void display() const;
    void bfs(const string &start) const;
    void dfs(const string &start) const;
    void dijkstra(const string &src, const string &dst) const;
    void mst() const;
};