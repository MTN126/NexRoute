#include "RouteWise.h"
#include <iomanip>
#include <fstream>
#include <sstream>

RouteWise::RouteWise() : urgentHeap(higherPriority)
{
    arrivalCounter = 0;
}

void RouteWise::registerCustomer()
{
    string id;
    string name;
    string phone;
    string address;
    cout << "\n===== Register Customer =====\n";
    cout << "Enter Customer ID: ";
    cin >> id;

    if (id.empty())
    {
        cout << "Error: Customer ID cannot be empty.\n";
        return;
    }

    if (findCustomer(id) != nullptr)
    {
        cout << "Error: A customer with ID " << id << " already exists.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Phone Number: ";
    cin >> phone;
    cin.ignore();
    cout << "Enter Address: ";
    getline(cin, address);

    if (name.empty() || address.empty())
    {
        cout << "Error: Name and address cannot be empty.\n";
        return;
    }

    Customer *cus = new Customer();
    cus->CustomerID = id;
    cus->name = name;
    cus->phone = phone;
    cus->address = address;

    customers.push_back(cus);

    ofstream cf("data/customers.txt", ios::app);
    if (cf)
    {
        cf << id << "|" << name << "|" << phone << "|" << address << "\n";
        cout << "Customer saved to data/customers.txt.\n";
    }
    else
    {
        cout << "Warning: Could not save the customer to data/customers.txt.\n";
    }
    cout << "Customer " << name << " (ID: " << id << ") registered successfully.\n";
}

void RouteWise::registerParcel()
{
    string id;
    string Cid;
    string source;
    string destination;
    float weight = 0.0;
    cout << "\n===== Register Parcel =====\n";
    cout << "Enter Tracking ID: ";
    cin >> id;

    if (id.empty())
    {
        cout << "Error: Tracking ID cannot be empty.\n";
        return;
    }

    if (hashIndex.search(id) != nullptr)
    {
        cout << "Error: A parcel with Tracking ID " << id << " already exists.\n";
        return;
    }

    cout << "Enter Customer ID: ";
    cin >> Cid;

    if (findCustomer(Cid) == nullptr)
    {
        cout << "Error: No customer found with ID " << Cid << ". Please register the customer first.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Source Location: ";
    getline(cin, source);
    cout << "Enter Destination Location: ";
    getline(cin, destination);

    if (source.empty() || destination.empty())
    {
        cout << "Error: Source and destination cannot be empty.\n";
        return;
    }

    if (source == destination)
    {
        cout << "Error: Source and destination cannot be the same.\n";
        return;
    }

    cout << "Enter Weight (kg): ";
    cin >> weight;

    if (weight <= 0)
    {
        cout << "Error: Weight must be greater than zero.\n";
        return;
    }

    Parcel *par = new Parcel();
    par->CustomerID = Cid;
    par->TrackingID = id;
    par->source = source;
    par->destination = destination;
    par->weight = weight;

    bool inserted = avlIndex.insert(par);
    if (inserted == false)
    {
        delete par;
        return;
    }
    bstIndex.insert(par);
    parcels.push_back(par);
    hashIndex.insert(par);

    ofstream pf("data/parcels.txt", ios::app);
    if (pf)
    {
        pf << id << "|" << Cid << "|" << source << "|" << destination << "|" << weight << "\n";
        cout << "Parcel saved to data/parcels.txt.\n";
    }
    else
    {
        cout << "Warning: Could not save the parcel to data/parcels.txt.\n";
    }
    cout << "Parcel " << id << " registered successfully for customer " << Cid << ".\n";
    cout << "Status: " << toString(REGISTERED) << "\n";
}

Customer *RouteWise::findCustomer(const string &id) const
{
    for (int i = 0; i < customers.Size(); i++)
    {
        Customer *foundCustomer = customers.at(i);
        if (foundCustomer->CustomerID == id)
        {
            return foundCustomer;
        }
    }
    return nullptr;
}

void RouteWise::searchParcel()
{
    cout << "\n===== Search Parcel =====\n";
    string id;
    cout << "Enter Tracking ID: ";
    cin >> id;

    Parcel *p = hashIndex.search(id);
    if (p == nullptr)
    {
        cout << "Error: No parcel found with Tracking ID " << id << ".\n";
        return;
    }

    cout << "Parcel found:\n";
    cout << "Tracking ID : " << p->TrackingID << "\n";
    cout << "Customer ID : " << p->CustomerID << "\n";
    cout << "Source      : " << p->source << "\n";
    cout << "Destination : " << p->destination << "\n";
    cout << "Weight      : " << p->weight << " kg\n";
    cout << "Priority    : " << p->priority << "\n";
    cout << "Status      : " << toString(p->status) << "\n";

    Customer *c = findCustomer(p->CustomerID);
    if (c != nullptr)
    {
        cout << "Customer    : " << c->name << " (" << c->phone << ")\n";
    }
}

void RouteWise::addNormalRequest()
{
    cout << "\n===== Add Normal Delivery Request =====\n";
    string id;
    cout << "Enter Tracking ID: ";
    cin >> id;

    Parcel *p = hashIndex.search(id);
    if (p == nullptr)
    {
        cout << "Error: No parcel found with Tracking ID " << id << ".\n";
        return;
    }

    if (p->status != REGISTERED)
    {
        cout << "Error: Parcel " << id << " cannot be queued. Current status: " << toString(p->status) << ".\n";
        return;
    }

    p->priority = 0;
    arrivalCounter++;
    p->arrivalSeq = arrivalCounter;
    p->status = PENDING;

    normalQueue.enqueue(p);
    cout << "Parcel " << id << " added to the normal delivery queue.\n";
    cout << "Queue position: " << normalQueue.Size() << "\n";
}

void RouteWise::displayParcels()
{
    cout << "\n"
         << setfill('=') << setw(32) << "" << " PARCEL RECORDS " << setw(33) << "" << setfill(' ') << "\n";

    if (avlIndex.isEmpty())
    {
        cout << "No parcels have been registered yet.\n";
        return;
    }

    cout << setfill('-') << setw(81) << "" << setfill(' ') << "\n";
    cout << "| " << left << setw(12) << "TRACKING ID"
         << "| " << setw(12) << "CUSTOMER ID"
         << "| " << setw(36) << "ROUTE"
         << "| " << setw(12) << "STATUS"
         << "|\n";
    cout << setfill('-') << setw(81) << "" << setfill(' ') << "\n";
    avlIndex.inOrder();
    cout << setfill('-') << setw(81) << "" << setfill(' ') << "\n";
    cout << "Total parcels: " << avlIndex.Size() << "\n";
}

void RouteWise::compareTrees()
{
    cout << "\n===== BST vs AVL Comparison =====\n";

    if (avlIndex.isEmpty())
    {
        cout << "No parcels available to compare. Register some parcels first.\n";
        return;
    }

    int bstHeight = bstIndex.height();
    int avlHeight = avlIndex.height();
    cout << "Number of parcels : " << bstIndex.Size() << "\n";
    cout << "BST height        : " << bstHeight << "\n";
    cout << "AVL height        : " << avlHeight << "\n";

    int difference = bstHeight - avlHeight;

    if (avlHeight < bstHeight)
    {
        cout << "The AVL tree is shorter by " << difference << " level(s), so its searches need fewer steps.\n";
    }
    if (avlHeight == bstHeight)
    {
        cout << "Both trees have the same height for this data.\n";
    }
}

bool RouteWise::higherPriority(Parcel *a, Parcel *b)
{
    if (a->priority != b->priority)
        return a->priority > b->priority;
    return a->arrivalSeq < b->arrivalSeq;
}

void RouteWise::buildDemoGraph()
{
    cout << "\n===== Loading Network =====\n";

    if (!demoNetwork.loadFromFile("data/network.txt"))
    {
        cout << "Error: Could not load data/network.txt. The file is missing or contains no roads.\n";
        return;
    }

    cout << "Network loaded: " << demoNetwork.locationCount() << " location(s) and "
         << demoNetwork.edgeCount() << " road(s).\n";
}

static void printLine(Parcel *p)
{
    cout << p->TrackingID << " | " << p->CustomerID << " | "
         << p->source << " -> " << p->destination
         << " | Priority " << p->priority
         << " | " << toString(p->status) << endl;
}

void RouteWise::addUrgentRequest()
{
    string id;
    int priority;
    cout << "Tracking ID: ";
    cin >> id;

    Parcel *p = hashIndex.search(id);
    if (p == nullptr)
    {
        cout << "Parcel not found." << endl;
        return;
    }
    if (p->status != REGISTERED)
    {
        cout << "Parcel is already " << toString(p->status) << "." << endl;
        return;
    }

    cout << "Priority (1 to 10): ";
    cin >> priority;
    if (cin.fail() || priority < 1 || priority > 10)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid priority." << endl;
        return;
    }

    p->priority = priority;
    p->status = PENDING;
    p->arrivalSeq = ++arrivalCounter;
    urgentHeap.insert(p);
    cout << "Urgent request added." << endl;
}

void RouteWise::processNext()
{
    Operation op;
    Parcel *p;

    if (!urgentHeap.isEmpty())
    {
        p = urgentHeap.extract();
        op.type = OP_PROCESS_URGENT;
    }
    else if (!normalQueue.isEmpty())
    {
        p = normalQueue.dequeue();
        op.type = OP_PROCESS_NORMAL;
    }
    else
    {
        cout << "No pending deliveries." << endl;
        return;
    }

    op.parcel = p;
    op.prevStatus = p->status; // old status, for undo
    p->status = IN_TRANSIT;
    undoStack.push(op);

    cout << "Processing: ";
    printLine(p);
}

void RouteWise::markDelivered()
{
    string id;
    cout << "Tracking ID: ";
    cin >> id;

    Parcel *p = hashIndex.search(id);
    if (p == nullptr)
    {
        cout << "Parcel not found." << endl;
        return;
    }
    if (p->status != IN_TRANSIT)
    {
        cout << "Only an In Transit parcel can be delivered." << endl;
        return;
    }

    Operation op;
    op.type = OP_DELIVER;
    op.parcel = p;
    op.prevStatus = p->status;
    undoStack.push(op);

    p->status = DELIVERED;
    history.append(p);
    cout << "Marked as delivered." << endl;
}

void RouteWise::undoLast()
{
    if (undoStack.isEmpty())
    {
        cout << "Nothing to undo." << endl;
        return;
    }

    Operation op = undoStack.pop();
    Parcel *p = op.parcel;

    if (op.type == OP_PROCESS_NORMAL)
        normalQueue.enqueueFront(p);
    else if (op.type == OP_PROCESS_URGENT)
        urgentHeap.insert(p);
    else
        history.remove(p);

    p->status = op.prevStatus;
    cout << "Undone: " << p->TrackingID << " is now " << toString(p->status) << endl;
}

void RouteWise::displayPending()
{
    cout << "--- Urgent (most urgent first) ---" << endl;
    int n = urgentHeap.Size();
    if (n == 0)
        cout << "(none)" << endl;

    Parcel **temp = new Parcel *[n + 1];
    for (int i = 0; i < n; i++) // take all out, print in order
    {
        temp[i] = urgentHeap.extract();
        printLine(temp[i]);
    }
    for (int i = 0; i < n; i++) // put them back
        urgentHeap.insert(temp[i]);
    delete[] temp;

    cout << "--- Normal (first come, first served) ---" << endl;
    if (normalQueue.isEmpty())
        cout << "(none)" << endl;
    for (int i = 0; i < normalQueue.Size(); i++)
        printLine(normalQueue.at(i));
}

void RouteWise::showStats()
{
    int registered = 0, pending = 0, inTransit = 0, delivered = 0;
    for (int i = 0; i < parcels.Size(); i++)
    {
        Status s = parcels.at(i)->status;
        if (s == REGISTERED)
            registered++;
        else if (s == PENDING)
            pending++;
        else if (s == IN_TRANSIT)
            inTransit++;
        else
            delivered++;
    }

    cout << "Customers:          " << customers.Size() << endl;
    cout << "Parcels:            " << parcels.Size() << endl;
    cout << "  Registered:       " << registered << endl;
    cout << "  Pending:          " << pending << endl;
    cout << "  In Transit:       " << inTransit << endl;
    cout << "  Delivered:        " << delivered << endl;
    cout << "Urgent waiting:     " << urgentHeap.Size() << endl;
    cout << "Normal waiting:     " << normalQueue.Size() << endl;
    cout << "Undo records:       " << undoStack.Size() << endl;

    cout << "--- History (oldest to newest) ---" << endl;
    for (int i = 0; i < history.Size(); i++)
        printLine(history.at(i));

    cout << "--- History (newest to oldest) ---" << endl;
    for (int i = history.Size() - 1; i >= 0; i--)
        printLine(history.at(i));
}

void RouteWise::displayNetwork()
{
    demoNetwork.display();
}

void RouteWise::exploreBFS()
{
    string start;
    cout << "Start location: ";
    cin >> start;
    demoNetwork.bfs(start);
}

void RouteWise::exploreDFS()
{
    string start;
    cout << "Start location: ";
    cin >> start;
    demoNetwork.dfs(start);
}

void RouteWise::findShortestRoute()
{
    string from, to;
    cout << "Source location: ";
    cin >> from;
    cout << "Destination location: ";
    cin >> to;
    demoNetwork.dijkstra(from, to);
}

void RouteWise::planMST()
{
    demoNetwork.mst();
}

void RouteWise::showMenu()
{
    cout << "\n=========================================================================================\n";
    cout << "                         RouteWise - Smart Delivery System                              \n";
    cout << "=========================================================================================\n";
    cout << left;
    cout << setw(32) << " 1.  Register Customer" << setw(32) << " 2.  Register Parcel" << " 3.  Search Parcel\n";
    cout << setw(32) << " 4.  Normal Request" << setw(32) << " 5.  Urgent Request" << " 6.  Process Next\n";
    cout << setw(32) << " 7.  Mark Delivered" << setw(32) << " 8.  Undo Last" << " 9.  Pending Deliveries\n";
    cout << setw(32) << " 10. Parcel Records" << setw(32) << " 11. Delivery Network" << " 12. Explore (BFS)\n";
    cout << setw(32) << " 13. Explore (DFS)" << setw(32) << " 14. Shortest Route" << " 15. Min Spanning Network\n";
    cout << setw(32) << " 16. Compare BST and AVL" << setw(32) << " 17. System Statistics" << " 18. Display Hash Table\n"
         << " 0. Exit\n";
    cout << "-----------------------------------------------------------------------------------------\n";
}

void RouteWise::displayHash()
{
    hashIndex.display();
}

void RouteWise::loadData()
{
    cout << "\n===== Loading Data =====\n";

    int customerCount = 0;
    int parcelCount = 0;
    int lineNo = 0;
    string line;

    ifstream cf("data/customers.txt");
    if (!cf)
    {
        cout << "Error: Could not open data/customers.txt\n";
    }
    else
    {
        while (getline(cf, line))
        {
            lineNo++;
            if (!line.empty() && line[line.size() - 1] == '\r')
            {
                line.erase(line.size() - 1);
            }
            if (line.empty())
            {
                continue;
            }

            stringstream ss(line);
            string id, name, phone, address;
            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, phone, '|');
            getline(ss, address);

            if (id.empty() || name.empty() || phone.empty() || address.empty())
            {
                cout << "Skipped customer on line " << lineNo << ": incomplete record.\n";
                continue;
            }

            if (findCustomer(id) != nullptr)
            {
                cout << "Skipped customer " << id << " on line " << lineNo << ": ID already exists.\n";
                continue;
            }

            Customer *c = new Customer();
            c->CustomerID = id;
            c->name = name;
            c->phone = phone;
            c->address = address;
            customers.push_back(c);
            customerCount++;
        }
    }

    lineNo = 0;
    ifstream pf("data/parcels.txt");
    if (!pf)
    {
        cout << "Error: Could not open data/parcels.txt\n";
    }
    else
    {
        while (getline(pf, line))
        {
            lineNo++;
            if (!line.empty() && line[line.size() - 1] == '\r')
            {
                line.erase(line.size() - 1);
            }
            if (line.empty())
            {
                continue;
            }

            stringstream ss(line);
            string tid, cid, src, dst, weightText;
            float weight = 0.0;
            getline(ss, tid, '|');
            getline(ss, cid, '|');
            getline(ss, src, '|');
            getline(ss, dst, '|');
            getline(ss, weightText);

            stringstream ws(weightText);
            if (tid.empty() || cid.empty() || src.empty() || dst.empty() || !(ws >> weight))
            {
                cout << "Skipped parcel on line " << lineNo << ": incomplete record or invalid weight.\n";
                continue;
            }

            if (findCustomer(cid) == nullptr)
            {
                cout << "Skipped parcel " << tid << " on line " << lineNo << ": customer " << cid << " not found.\n";
                continue;
            }

            if (weight <= 0)
            {
                cout << "Skipped parcel " << tid << " on line " << lineNo << ": weight must be greater than zero.\n";
                continue;
            }

            if (src == dst)
            {
                cout << "Skipped parcel " << tid << " on line " << lineNo << ": source and destination are the same.\n";
                continue;
            }

            if (hashIndex.search(tid) != nullptr)
            {
                cout << "Skipped parcel " << tid << " on line " << lineNo << ": tracking ID already exists.\n";
                continue;
            }

            Parcel *p = new Parcel();
            p->TrackingID = tid;
            p->CustomerID = cid;
            p->source = src;
            p->destination = dst;
            p->weight = weight;

            if (avlIndex.insert(p) == false)
            {
                delete p;
                continue;
            }
            bstIndex.insert(p);
            parcels.push_back(p);
            hashIndex.insert(p);
            parcelCount++;
        }
    }

    cout << "Loaded " << customerCount << " customer(s) and " << parcelCount << " parcel(s).\n";
}

RouteWise::~RouteWise()
{
    for (int i = 0; i < customers.Size(); i++)
    {
        delete customers.at(i);
    }

    for (int i = 0; i < parcels.Size(); i++)
    {
        delete parcels.at(i);
    }
}