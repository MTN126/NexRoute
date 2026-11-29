#include "Graph.h"
#include <iomanip>
#include <fstream>

EdgeNode::EdgeNode()
{
    vertex = nullptr;
    weight = 0.0;
    next = nullptr;
}

EdgeNode::EdgeNode(VertexNode *v, float w)
{
    vertex = v;
    weight = w;
    next = nullptr;
}

VertexNode::VertexNode()
{
    data = "UNKNOWN";
    next = prev = nullptr;
    dist = 0.0;
    edges = nullptr;
    visited = false;
}

VertexNode::VertexNode(const string &d)
{
    data = d;
    next = prev = nullptr;
    dist = 0.0;
    visited = false;
    edges = nullptr;
}

NodeDist::NodeDist()
{
    vertex = nullptr;
    dist = 0.0;
}

NodeDist::NodeDist(VertexNode *v, float d)
{
    vertex = v;
    dist = d;
}

EdgeCand::EdgeCand(VertexNode *f, VertexNode *t, float w)
{
    from = f;
    to = t;
    weight = w;
}

Graph::Graph()
{
    head = tail = nullptr;
}

VertexNode *Graph::findVertex(const string &name) const
{
    if (head == nullptr)
    {
        return nullptr;
    }

    VertexNode *start = head;
    while (start != nullptr)
    {
        if (start->data == name)
        {
            break;
        }

        start = start->next;
    }

    return start;
}

void Graph::resetScratch() const
{
    VertexNode *start = head;
    while (start != nullptr)
    {
        start->visited = false;
        start->dist = 0.0;
        start->prev = nullptr;
        start = start->next;
    }
}

bool Graph::minDistCompare(NodeDist a, NodeDist b)
{
    return (a.dist < b.dist);
}

bool Graph::minWeightCompare(EdgeCand a, EdgeCand b)
{
    return (a.weight < b.weight);
}

void Graph::addVertex(const string &name)
{
    if (containsVertex(name))
    {
        cout << "Error: Location " << name << " already exists in the network.\n";
        return;
    }

    VertexNode *newVertex = new VertexNode(name);
    if (head == nullptr)
    {
        head = tail = newVertex;
        cout << "Location " << name << " added to the network.\n";
        return;
    }

    tail->next = newVertex;
    tail = newVertex;

    cout << "Location " << name << " added to the network.\n";
}

bool Graph::containsVertex(const string &name) const
{
    VertexNode *found = findVertex(name);
    if (!found)
    {
        return false;
    }

    return true;
}

void Graph::addEdge(const string &a, const string &b, float weight)
{
    if (head == nullptr)
    {
        cout << "Error: Cannot add a road. The network has no locations yet.\n";
        return;
    }

    if (!containsVertex(a) || !containsVertex(b))
    {
        cout << "Error: Cannot add a road. Both " << a << " and " << b << " must exist in the network.\n";
        return;
    }

    if (isAdjacent(a, b))
    {
        cout << "Error: A road between " << a << " and " << b << " already exists.\n";
        return;
    }

    VertexNode *Source = findVertex(a);
    VertexNode *Destination = findVertex(b);

    EdgeNode *newEdge = new EdgeNode(Destination, weight);

    if (Source->edges == nullptr)
    {
        Source->edges = newEdge;
    }
    else
    {
        EdgeNode *temp = Source->edges;

        while (temp->next != nullptr)
        {
            temp = temp->next;
        }

        temp->next = newEdge;
    }

    EdgeNode *revEdge = new EdgeNode(Source, weight);
    if (Destination->edges == nullptr)
    {
        Destination->edges = revEdge;
    }
    else
    {
        EdgeNode *temp = Destination->edges;

        while (temp->next != nullptr)
        {
            temp = temp->next;
        }

        temp->next = revEdge;
    }

    cout << "Road added between " << a << " and " << b << " (distance: " << weight << " km).\n";
}

bool Graph::isAdjacent(const string &a, const string &b) const
{
    if (head == nullptr)
    {
        return false;
    }

    if (!containsVertex(a) || !containsVertex(b))
    {
        return false;
    }

    VertexNode *Source = findVertex(a);

    EdgeNode *temp = Source->edges;
    while (temp != nullptr)
    {
        if (temp->vertex->data == b)
        {
            return true;
        }
        temp = temp->next;
    }

    return false;
}

int Graph::locationCount() const
{
    if (head == nullptr)
    {
        return 0;
    }

    int countVertex = 0;
    VertexNode *start = head;
    while (start != nullptr)
    {
        countVertex++;
        start = start->next;
    }

    return countVertex;
}

int Graph::edgeCount() const
{
    if (head == nullptr)
    {
        return 0;
    }

    int EdgeCount = 0;
    VertexNode *start = head;
    while (start != nullptr)
    {
        EdgeNode *edge = start->edges;
        while (edge != nullptr)
        {
            EdgeCount++;
            edge = edge->next;
        }
        start = start->next;
    }

    return EdgeCount / 2;
}

void Graph::display() const
{
    cout << "\n===== Delivery Network =====\n";

    if (head == nullptr)
    {
        cout << "The delivery network is empty. Add some locations first.\n";
        return;
    }

    cout << "Location | Connected locations (distance in km)\n";
    cout << "---------------------------------------------\n";

    VertexNode *start = head;
    while (start != nullptr)
    {
        cout << start->data << " | ";
        EdgeNode *edge = start->edges;
        while (edge != nullptr)
        {
            cout << edge->vertex->data << "(" << edge->weight << ") -> ";
            edge = edge->next;
        }
        cout << "NULL\n";
        start = start->next;
    }

    cout << "Total locations: " << locationCount() << "\n";
    cout << "Total roads    : " << edgeCount() << "\n";

    int n = locationCount();
    string *names = new string[n];
    int idx = 0;
    start = head;
    while (start != nullptr)
    {
        names[idx] = start->data;
        idx++;
        start = start->next;
    }

    float **matrix = new float *[n];
    for (int i = 0; i < n; i++)
    {
        matrix[i] = new float[n];
        for (int j = 0; j < n; j++)
        {
            matrix[i][j] = 0.0f;
        }
    }

    start = head;
    int row = 0;
    while (start != nullptr)
    {
        EdgeNode *edge = start->edges;
        while (edge != nullptr)
        {
            int col = -1;
            for (int k = 0; k < n; k++)
            {
                if (names[k] == edge->vertex->data)
                {
                    col = k;
                    break;
                }
            }
            if (col != -1)
            {
                matrix[row][col] = edge->weight;
            }
            edge = edge->next;
        }
        row++;
        start = start->next;
    }

    cout << "\n===== Adjacency Matrix =====\n";
    cout << left << setw(12) << " ";
    for (int j = 0; j < n; j++)
    {
        cout << setw(12) << names[j];
    }
    cout << "\n";

    for (int i = 0; i < n; i++)
    {
        cout << left << setw(12) << names[i];
        for (int j = 0; j < n; j++)
        {
            cout << setw(12) << matrix[i][j];
        }
        cout << "\n";
    }

    for (int i = 0; i < n; i++)
    {
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] names;
}

void Graph::bfs(const string &start) const
{
    cout << "\n===== Explore Network (BFS) =====\n";

    if (head == nullptr)
    {
        cout << "Error: The network is empty. Add some locations first.\n";
        return;
    }

    resetScratch();

    VertexNode *vertex = findVertex(start);
    if (!vertex)
    {
        cout << "Error: Location " << start << " does not exist in the network.\n";
        return;
    }

    cout << "Locations reachable from " << start << " (in visiting order):\n";

    Queue<string> queue;
    vertex->visited = true;
    queue.enqueue(vertex->data);

    while (!queue.isEmpty())
    {
        string current = queue.dequeue();
        cout << current << " ";
        VertexNode *ver = findVertex(current);
        EdgeNode *edge = ver->edges;
        while (edge != nullptr)
        {
            VertexNode *neighbour = edge->vertex;
            if (!neighbour->visited)
            {
                neighbour->visited = true;
                queue.enqueue(neighbour->data);
            }
            edge = edge->next;
        }
    }
    cout << "\n";
}

void Graph::dfs(const string &start) const
{
    cout << "\n===== Explore Network (DFS) =====\n";

    if (head == nullptr)
    {
        cout << "Error: The network is empty. Add some locations first.\n";
        return;
    }

    resetScratch();

    VertexNode *vertex = findVertex(start);
    if (!vertex)
    {
        cout << "Error: Location " << start << " does not exist in the network.\n";
        return;
    }

    cout << "Locations reachable from " << start << " (in visiting order):\n";

    Stack<string> stack;
    vertex->visited = true;
    stack.push(vertex->data);

    while (!stack.isEmpty())
    {
        string current = stack.pop();
        cout << current << " ";
        VertexNode *ver = findVertex(current);
        EdgeNode *edge = ver->edges;
        while (edge != nullptr)
        {
            VertexNode *neighbour = edge->vertex;
            if (!neighbour->visited)
            {
                neighbour->visited = true;
                stack.push(neighbour->data);
            }
            edge = edge->next;
        }
    }
    cout << "\n";
}

void Graph::dijkstra(const string &src, const string &dst) const
{
    cout << "\n===== Shortest Route =====\n";

    if (head == nullptr)
    {
        cout << "Error: The network is empty. Add some locations first.\n";
        return;
    }

    resetScratch();

    VertexNode *Source = findVertex(src);
    if (!Source)
    {
        cout << "Error: Source location " << src << " does not exist in the network.\n";
        return;
    }

    VertexNode *Destination = findVertex(dst);
    if (!Destination)
    {
        cout << "Error: Destination location " << dst << " does not exist in the network.\n";
        return;
    }

    VertexNode *start = head;
    const float INF = 1e9f;
    while (start != nullptr)
    {
        start->dist = INF;
        start = start->next;
    }

    Source->dist = 0;
    NodeDist node(Source, Source->dist);
    Heap<NodeDist> heap(minDistCompare);
    heap.insert(node);

    while (!heap.isEmpty())
    {
        NodeDist current = heap.extract();
        if (current.vertex->visited)
        {
            continue;
        }
        current.vertex->visited = true;
        if (current.vertex == Destination)
        {
            break;
        }
        EdgeNode *edge = current.vertex->edges;
        while (edge != nullptr)
        {
            VertexNode *neighbour = edge->vertex;
            float newDist = current.dist + edge->weight;
            if (newDist < neighbour->dist)
            {
                neighbour->dist = newDist;
                neighbour->prev = current.vertex;
                heap.insert(NodeDist(neighbour, newDist));
            }
            edge = edge->next;
        }
    }

    if (Destination->dist == INF)
    {
        cout << "No route exists between " << src << " and " << dst << ".\n";
        return;
    }

    Stack<string> path;
    VertexNode *step = Destination;
    while (step != nullptr)
    {
        path.push(step->data);
        step = step->prev;
    }

    cout << "Shortest route: ";
    while (!path.isEmpty())
    {
        cout << path.pop();
        if (!path.isEmpty())
        {
            cout << " -> ";
        }
    }
    cout << "\n";
    cout << "Total distance: " << Destination->dist << " km\n";
}

void Graph::mst() const
{
    cout << "\n===== Minimum Spanning Network =====\n";

    if (head == nullptr)
    {
        cout << "Error: The network is empty. Add some locations first.\n";
        return;
    }

    resetScratch();

    VertexNode *start = head;
    string startName = start->data;
    start->visited = true;

    Heap<EdgeCand> heap(minWeightCompare);

    EdgeNode *ed = start->edges;
    while (ed != nullptr)
    {
        heap.insert(EdgeCand(start, ed->vertex, ed->weight));
        ed = ed->next;
    }

    int edgesAdded = 0;
    float cost = 0.0f;

    cout << "Roads in the minimum spanning network:\n";

    while (!heap.isEmpty() && edgesAdded < locationCount() - 1)
    {
        EdgeCand edge = heap.extract();
        if (edge.to->visited)
        {
            continue;
        }
        cout << edge.from->data << " <-> " << edge.to->data << " (" << edge.weight << " km)\n";
        cost += edge.weight;
        edgesAdded++;
        edge.to->visited = true;

        EdgeNode *newEdge = edge.to->edges;
        while (newEdge != nullptr)
        {
            if (!newEdge->vertex->visited)
            {
                heap.insert(EdgeCand(edge.to, newEdge->vertex, newEdge->weight));
            }
            newEdge = newEdge->next;
        }
    }

    cout << "Total cost: " << cost << " km\n";

    if (edgesAdded < locationCount() - 1)
    {
        cout << "Note: The network is not fully connected, so only the part reachable from " << startName << " is covered.\n";
    }
}

Graph::~Graph()
{
    VertexNode *freed = head;
    while (freed != nullptr)
    {
        EdgeNode *edge = freed->edges;
        while (edge != nullptr)
        {
            EdgeNode *tempE = edge->next;
            delete edge;
            edge = tempE;
        }

        VertexNode *tempV = freed->next;
        delete freed;
        freed = tempV;
    }
    head = tail = nullptr;
}

bool Graph::loadFromFile(const string &filename)
{
    ifstream file(filename);
    if (!file)
    {
        return false;
    }

    string a, b;
    float weight = 0.0;
    int roads = 0;

    while (file >> a >> b >> weight)
    {
        if (weight <= 0)
        {
            cout << "Skipped road " << a << " - " << b << ": distance must be greater than zero.\n";
            continue;
        }

        if (a == b)
        {
            cout << "Skipped road " << a << " - " << b << ": a road cannot connect a location to itself.\n";
            continue;
        }

        if (!containsVertex(a))
        {
            addVertex(a);
        }
        if (!containsVertex(b))
        {
            addVertex(b);
        }

        if (isAdjacent(a, b))
        {
            cout << "Skipped road " << a << " - " << b << ": this road already exists.\n";
            continue;
        }

        addEdge(a, b, weight);
        roads++;
    }

    return roads > 0;
}