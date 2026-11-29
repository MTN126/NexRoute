#include <iostream>
#include "RouteWise.h"
using namespace std;

int main()
{
    RouteWise app;
    int choice = -1;

    app.loadData();
    app.buildDemoGraph();
    while (choice != 0)
    {
        app.showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            app.registerCustomer();
            break;
        case 2:
            app.registerParcel();
            break;
        case 3:
            app.searchParcel();
            break;
        case 4:
            app.addNormalRequest();
            break;
        case 5:
            app.addUrgentRequest();
            break;
        case 6:
            app.processNext();
            break;
        case 7:
            app.markDelivered();
            break;
        case 8:
            app.undoLast();
            break;
        case 9:
            app.displayPending();
            break;
        case 10:
            app.displayParcels();
            break;
        case 11:
            app.displayNetwork();
            break;
        case 12:
            app.exploreBFS();
            break;
        case 13:
            app.exploreDFS();
            break;
        case 14:
            app.findShortestRoute();
            break;
        case 15:
            app.planMST();
            break;
        case 16:
            app.compareTrees();
            break;
        case 17:
            app.showStats();
            break;
        case 18:
            app.displayHash();
            break;
        case 0:
            cout << "\nExiting RouteWise. Goodbye!\n";
            break;
        default:
            cout << "Error: Invalid choice. Please select an option from the menu.\n";
        }
    }

    return 0;
}