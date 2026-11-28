#include "common/Input.h"
#include "common/SampleData.h"
#include "delivery/DeliveryManager.h"
#include "network/Traversal.h"
#include "network/Dijkstra.h"
#include "network/Prim.h"

void menu() {
    cout << "\n===============================================================\n";
    cout << "          ROUTEWISE | SMART DELIVERY & ROUTE OPTIMIZATION\n";
    cout << "===============================================================\n";
    cout << " CUSTOMER & PARCEL              DELIVERY OPERATIONS\n";
    cout << "  1 Register customer            4 Add normal request\n";
    cout << "  2 Register parcel              5 Add urgent request\n";
    cout << "  3 Track parcel                 6 Process next delivery\n";
    cout << " 10 Display parcel records       7 Mark delivered\n";
    cout << " 16 Compare BST / AVL            8 Undo last status operation\n";
    cout << "                                 9 Pending deliveries\n";
    cout << "                                19 Delivery history\n";
    cout << "\n NETWORK                        SYSTEM\n";
    cout << " 11 Display city network        17 Statistics\n";
    cout << " 12 BFS traversal               22 Load sample dataset\n";
    cout << " 13 DFS traversal               18 Exit\n";
    cout << " 14 Shortest route\n";
    cout << " 15 Minimum delivery network\n";
    cout << " 20 Add location\n";
    cout << " 21 Add / update road\n";
    cout << "---------------------------------------------------------------\n";
}

bool registerCustomer(RecordManager& records) {
    Customer c;
    if (!readInt("Customer ID: ", c.id)) return false;
    if (!readText("Name: ", c.name)) return false;
    if (!readText("Phone: ", c.phone)) return false;
    if (!readText("Address: ", c.address)) return false;
    result(records.addCustomer(c));
    return true;
}

bool registerParcel(RecordManager& records, Graph& graph) {
    if (graph.size() < 2) {
        cout << "Add at least two locations before registering parcels.\n";
        return true;
    }
    Parcel p;
    int source, destination;
    if (!readInt("Tracking ID: ", p.id)) return false;
    if (!readInt("Customer ID: ", p.customer)) return false;
    graph.locations();
    if (!readInt("Source index: ", source)) return false;
    if (!readInt("Destination index: ", destination)) return false;
    if (!readWeight("Weight (kg): ", p.weight)) return false;
    if (!readInt("Priority (1-5): ", p.priority)) return false;
    if (!graph.valid(source) || !graph.valid(destination)) {
        cout << "Invalid location.\n";
        return true;
    }
    p.source = graph.name(source);
    p.destination = graph.name(destination);
    bool added = records.addParcel(p);
    result(added);
    if (added) printParcel(records.find(p.id));
    return true;
}

bool networkQuery(Graph& graph, int option) {
    if (graph.size() == 0) {
        cout << "Network empty.\n";
        return true;
    }
    graph.locations();
    int source, destination;
    if (!readInt("Source index: ", source)) return false;
    if (!readInt("Destination index: ", destination)) return false;
    if (!graph.valid(source) || !graph.valid(destination)) {
        cout << "Invalid location.\n";
        return true;
    }
    if (option == 12) bfs(graph, source, destination);
    else if (option == 13) dfs(graph, source, destination);
    else shortestRoute(graph, source, destination);
    return true;
}

void processNext(DeliveryManager& delivery, Graph& graph) {
    Parcel* p = delivery.nextParcel();
    if (p == NULL) {
        cout << "No pending deliveries.\n";
        return;
    }
    int source = graph.findLocation(p->source);
    int destination = graph.findLocation(p->destination);
    // Do not remove the request until a valid route has been calculated.
    if (shortestRoute(graph, source, destination) < 0) {
        cout << "Dispatch blocked: parcel remains pending. Add a road and retry.\n";
        return;
    }
    delivery.dispatch();
}

int main() {
    // Delivery references parcel records, so destroy delivery before records.
    RecordManager records;
    Graph graph;
    DeliveryManager delivery;
    cout << "Welcome to RouteWise. Choose 22 for the sample dataset, or add your own data.\n";
    while (true) {
        menu();
        int option, id;
        if (!readInt("Select option: ", option)) break;
        switch (option) {
        case 1:
            if (!registerCustomer(records)) return 0;
            break;
        case 2:
            if (!registerParcel(records, graph)) return 0;
            break;
        case 3:
            if (!readInt("Tracking ID: ", id)) return 0;
            printParcel(records.find(id));
            break;
        case 4:
        case 5:
            if (!readInt("Tracking ID: ", id)) return 0;
            result(delivery.schedule(records.find(id), option == 5));
            break;
        case 6:
            processNext(delivery, graph);
            break;
        case 7:
            if (!readInt("Tracking ID: ", id)) return 0;
            result(delivery.deliver(records.find(id)));
            break;
        case 8:
            result(delivery.undo());
            break;
        case 9:
            delivery.pending();
            break;
        case 10:
            records.display();
            break;
        case 11:
            graph.display();
            break;
        case 12:
        case 13:
        case 14:
            if (!networkQuery(graph, option)) return 0;
            break;
        case 15:
            minimumNetwork(graph);
            break;
        case 16:
            if (!readInt("Tracking ID to compare: ", id)) return 0;
            records.compare(id);
            break;
        case 17:
            records.statistics(graph.size());
            break;
        case 18:
            cout << "Thank you for using RouteWise.\n";
            return 0;
        case 19:
            delivery.showHistory();
            break;
        case 20: {
            string name;
            if (!readText("Location name: ", name)) return 0;
            result(graph.addLocation(name));
            break;
        }
        case 21: {
            graph.locations();
            int a, b, weight;
            if (!readInt("First index: ", a)) return 0;
            if (!readInt("Second index: ", b)) return 0;
            if (!readInt("Distance (km): ", weight)) return 0;
            result(graph.addRoad(a, b, weight));
            break;
        }
        case 22:
            if (!loadSample(graph, records))
                cout << "Dataset not loaded completely. Check file and restart if needed.\n";
            break;
        default:
            cout << "Invalid option. Select 1 to 22.\n";
        }
    }
    return 0;
}
