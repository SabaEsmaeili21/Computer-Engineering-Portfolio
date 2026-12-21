#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <map>
#include <algorithm>
#include <iterator>

// its better if each functions returns a string and you keep a print function that prints that strings
// instead of using strings in command handling use enum

using namespace std;

enum OrderStatus
{
    WAREHOUSE,
    TRANSIT,
    DELIVERED
};

enum TruckStatus
{
    TRUCK_IDLE,
    TRUCK_IN_TRANSIT
};
struct Order
{
    string origin;
    string destination;
    int weight;
    int id;
    OrderStatus status = WAREHOUSE;
};

struct Truck
{
    int id;
    int capacity;
    string city = "Tehran";
    TruckStatus status = TRUCK_IDLE;
    vector<Order *> orders;
};

vector<Truck> Read_truck_from_file(ifstream &file);
map<string, int> Read_city_from_file(ifstream &file);
void Read_command(vector<Truck> &trucks, const map<string, int> &cityDistance);
void Add_order(vector<Order *> &orders, Order *orderptr);
void Track(const vector<Order *> &orders, int order_id);
void Print_status(const Order &order);
Order *Search_order_by_id(const vector<Order *> &orders, int id);
void Load_truck(vector<Truck> &trucks, vector<Order *> &orders, int truck_id, string destination);
vector<Order *> Get_loadable_orders(const vector<Order *> &orders, string destination, string origin);
vector<Order *> Select_orders(const vector<Order *> &loadableOrders, int capacity);
Truck *Search_truck_by_id(vector<Truck> &trucks, int truck_id);
void Print_loaded_orders(const Truck &truck, const vector<Order *> &loadedOrders);
vector<Order *> Find_order_by_status(const vector<Order *> &orders, OrderStatus status);
int Get_total_income(const vector<Order *> &orders, const map<string, int> &cityDistance);
void Financial_report(const vector<Order *> &orders, const map<string, int> &cityDistance);
float Compute_order_score(const Order *order, int largestOrderId);
void Print_orderId_ascending(vector<Order *> orders);
void Change_status(vector<Order *> &orders, OrderStatus status);
vector<Order *> compute_incomingOrders(const vector<Order *> &orders, string destination);
float Compute_sum_of_scores(const vector<Order *> &orders, int largestId);
vector<Order *> compute_outgoingOrders(const vector<Order *> &orders, string origin);
int Recommend_truck(const vector<Truck> &trucks, const vector<Order *> &orders, string destination);
string Recommend_city(const map<string, int> &cityDistance, const vector<Order *> &orders);
int Get_total_order_weight(const vector<Order *> &orders);
vector<const Truck *> Get_valid_trucks(const vector<Truck> &trucks, int weight_of_orders);
void Recommend(const vector<Truck> &trucks, const map<string, int> &cityDistance, const vector<Order *> &orders);
void Deliver(vector<Truck> &trucks, int truck_id);
bool Loading_failed(bool condition);
void Sort_orders_by_score(vector<Order *> &loadableOrders, int largestOrderId);
void Add_orders_to_truck(Truck &truck, const vector<Order *> &orders);
float Compute_city_score(const vector<Order *> &orders, string cityName, int distance);
int Calculate_cost(const Order &order, const map<string, int> &cityDistance);

int main(int arg_count, char *file_address[])
{
    if (arg_count < 3)
    {
        cerr << "Usage: ./a.exe <trucks.csv> <cities.csv>\n";
        return 1;
    }
    ifstream file1(file_address[1]);
    ifstream file2(file_address[2]);
    if (!file1.is_open() || !file2.is_open())
    {
        cerr << "Error opening one of the files.\n";
        return 1;
    }
    vector<Truck> trucks = Read_truck_from_file(file1);
    map<string, int> cityDistance = Read_city_from_file(file2);
    Read_command(trucks, cityDistance);
}

vector<Truck> Read_truck_from_file(ifstream &file)
{
    string header;
    getline(file, header);
    vector<Truck> trucks;
    string line;
    while (getline(file, line))
    {
        stringstream oss(line);

        char comma;
        Truck truck;
        oss >> truck.id >> comma >> truck.capacity;
        trucks.push_back(truck);
    }
    return trucks;
}
map<string, int> Read_city_from_file(ifstream &file)
{
    string header;
    getline(file, header);
    map<string, int> cityDistance;
    string line;
    while (getline(file, line))
    {
        stringstream oss(line);

        string city_name;
        int distance;

        getline(oss, city_name, ',');
        oss >> distance;

        cityDistance[city_name] = distance;
    }
    return cityDistance;
}
void Read_command(vector<Truck> &trucks, const map<string, int> &cityDistance)
{
    string command;
    vector<Order *> orders;
    while (cin >> command)
    {
        if (command == "add_order")
        {
            Order *orderptr = new Order;
            cin >> orderptr->origin >> orderptr->destination >> orderptr->weight;
            Add_order(orders, orderptr);
        }
        else if (command == "track")
        {
            int order_id;
            cin >> order_id;
            Track(orders, order_id);
        }
        else if (command == "load")
        {
            int truck_id;
            string destination;
            cin >> truck_id >> destination;
            Load_truck(trucks, orders, truck_id, destination);
        }
        else if (command == "deliver")
        {
            int truck_id;
            cin >> truck_id;
            Deliver(trucks, truck_id);
        }
        else if (command == "recommend")
        {
            Recommend(trucks, cityDistance, orders);
        }
        else if (command == "financial_report")
        {
            Financial_report(orders, cityDistance);
        }
    }
    for (auto order : orders)
    {
        delete order;
    }
}
void Add_order(vector<Order *> &orders, Order *orderptr)
{
    orderptr->id = orders.size() + 1;
    orders.push_back(orderptr);
    cout << "Order " << orderptr->id << " added" << endl;
}
void Track(const vector<Order *> &orders, int order_id)
{
    Order *orderptr = Search_order_by_id(orders, order_id);
    if (orderptr != nullptr)
        Print_status(*orderptr);
    else
        cout << "Order not found" << endl;
}
void Print_status(const Order &order)
{
    if (order.status == WAREHOUSE)
        cout << "Order " << order.id << " is currently in warehouse in " << order.origin << endl;
    else if (order.status == TRANSIT)
        cout << "Order " << order.id << " is in transit to " << order.destination << endl;
    else if (order.status == DELIVERED)
        cout << "Order " << order.id << " is delivered to " << order.destination << endl;
}
Order *Search_order_by_id(const vector<Order *> &orders, int id)
{
    for (auto order : orders)
        if (order->id == id)
            return order;
    return nullptr;
}
void Load_truck(vector<Truck> &trucks, vector<Order *> &orders, int truck_id, string destination)
{
    Truck *truckPtr = Search_truck_by_id(trucks, truck_id);

    if (Loading_failed(truckPtr == nullptr || truckPtr->city == destination || truckPtr->status == TRUCK_IN_TRANSIT))
        return;

    vector<Order *> loadableOrders = Get_loadable_orders(orders, destination, truckPtr->city);

    if (Loading_failed(loadableOrders.empty()))
        return;

    Sort_orders_by_score(loadableOrders, orders.size());

    vector<Order *> loadedOrders = Select_orders(loadableOrders, truckPtr->capacity);

    if (Loading_failed(loadedOrders.empty()))
        return;

    Change_status(loadedOrders, TRANSIT);
    Add_orders_to_truck(*truckPtr, loadedOrders);
    Print_loaded_orders(*truckPtr, loadedOrders);
}

void Deliver(vector<Truck> &trucks, int truck_id)
{
    Truck *truckPtr = Search_truck_by_id(trucks, truck_id);
    if (truckPtr == nullptr || truckPtr->orders.empty())
    {
        cout << "No orders to deliver in truck " << truck_id << endl;
        return;
    }
    Change_status(truckPtr->orders, DELIVERED);
    truckPtr->status = TRUCK_IDLE;
    truckPtr->city = truckPtr->orders[0]->destination;
    cout << "Truck " << truckPtr->id << " delivered orders: ";
    Print_orderId_ascending(truckPtr->orders);
    truckPtr->orders.clear();
}

void Recommend(const vector<Truck> &trucks, const map<string, int> &cityDistance, const vector<Order *> &orders)
{
    string destination = Recommend_city(cityDistance, orders);
    cout << "Recommended city: " << destination << endl;
    int truck_id = Recommend_truck(trucks, orders, destination);
    cout << "Recommended truck: " << truck_id << endl;
}
vector<const Truck *> Get_valid_trucks(const vector<Truck> &trucks, int weight_of_orders)
{
    vector<const Truck *> valid_trucks;
    for (const auto &truck : trucks)
    {
        int remaining_capacity = truck.capacity - weight_of_orders;
        if (remaining_capacity >= 0 && truck.city == "Tehran" && truck.status == TRUCK_IDLE)
            valid_trucks.push_back(&truck);
    }
    return valid_trucks;
}
int Get_total_order_weight(const vector<Order *> &orders)
{
    int weightSum = 0;
    for (auto &order : orders)
        weightSum += order->weight;
    return weightSum;
}

string Recommend_city(const map<string, int> &cityDistance, const vector<Order *> &orders)
{
    map<string, float> cityScore;
    for (const auto &city : cityDistance)
    {
        cityScore[city.first] = Compute_city_score(orders, city.first, city.second);
    }
    map<string, float>::iterator bestCity = max_element(cityScore.begin(), cityScore.end(), [](const auto &city1, const auto &city2)
                                                        {   if(city1.second == city2.second)
                                                                return city1.first > city2.first;
                                                            return city1.second < city2.second; }); 
    return bestCity->first;
}
float Compute_city_score(const vector<Order *> &orders, string cityName, int distance)
{
    int largestOrderId = orders.size();
    vector<Order *> outgoingOrders = compute_outgoingOrders(orders, cityName);
    vector<Order *> incomingOrders = compute_incomingOrders(orders, cityName);

    float sum_of_outgoing_scores = Compute_sum_of_scores(outgoingOrders, largestOrderId);
    float sum_of_incoming_scores = Compute_sum_of_scores(incomingOrders, largestOrderId);

    return (sum_of_outgoing_scores + sum_of_incoming_scores) / distance;
}

int Recommend_truck(const vector<Truck> &trucks, const vector<Order *> &orders, string destination)
{
    vector<Order *> loadingOrders = Get_loadable_orders(orders, destination, "Tehran");
    int weight_of_orders = Get_total_order_weight(loadingOrders);
    vector<const Truck *> valid_trucks = Get_valid_trucks(trucks, weight_of_orders);
    if (valid_trucks.empty())
        return -1;
    auto bestTruck = max_element(valid_trucks.begin(), valid_trucks.end(), [weight_of_orders](const auto &truck1, const auto &truck2)
                                 {
                                     int remaining_capacity1 = truck1->capacity - weight_of_orders;
                                     int remaining_capacity2 = truck2->capacity - weight_of_orders;
                                     if (remaining_capacity1 == remaining_capacity2)
                                         return truck1->id > truck2->id;
                                     return remaining_capacity1 > remaining_capacity2; });
    return (*bestTruck)->id;
}

float Compute_sum_of_scores(const vector<Order *> &orders, int largestId)
{
    float sumOfScores = 0;
    for (const auto &order : orders)
        sumOfScores += Compute_order_score(order, largestId);
    return sumOfScores;
}
vector<Order *> compute_outgoingOrders(const vector<Order *> &orders, string origin)
{
    vector<Order *> outgoingOrders;
    for (const auto &order : orders)
        if (order->origin == origin && order->status == WAREHOUSE)
            outgoingOrders.push_back(order);
    return outgoingOrders;
}

vector<Order *> compute_incomingOrders(const vector<Order *> &orders, string destination)
{
    vector<Order *> incomingOrders;
    for (const auto &order : orders)
        if (order->destination == destination && order->status == WAREHOUSE)
            incomingOrders.push_back(order);
    return incomingOrders;
}
vector<Order *> Get_loadable_orders(const vector<Order *> &orders, string destination, string origin)
{
    vector<Order *> loadableOrders;
    for (Order *order : orders)
    {
        if (order->destination == destination && order->origin == origin && order->status == WAREHOUSE)
            loadableOrders.push_back(order);
    }

    return loadableOrders;
}

vector<Order *> Select_orders(const vector<Order *> &loadableOrders, int capacity)
{
    int weight_sum = 0;
    vector<Order *> loadedOrders;
    for (auto order : loadableOrders)
    {
        if (weight_sum + order->weight <= capacity)
        {
            weight_sum += order->weight;
            loadedOrders.push_back(order);
        }
    }
    return loadedOrders;
}
Truck *Search_truck_by_id(vector<Truck> &trucks, int truck_id)
{
    for (auto &truck : trucks)
    {
        if (truck.id == truck_id)
            return &truck;
    }
    return nullptr;
}
void Print_loaded_orders(const Truck &truck, const vector<Order *> &loadedOrders)
{
    cout << "Truck " << truck.id << " loaded with orders: ";
    Print_orderId_ascending(loadedOrders);
}
void Add_orders_to_truck(Truck &truck, const vector<Order *> &orders)
{
    for (auto order : orders)
        truck.orders.push_back(order);
    truck.status = TRUCK_IN_TRANSIT;
}
void Change_status(vector<Order *> &orders, OrderStatus status)
{
    for (Order *order : orders)
    {
        order->status = status;
    }
}
void Print_orderId_ascending(vector<Order *> orders) 
{
    sort(orders.begin(), orders.end(), [](const auto &order1, const auto &order2)
         { return order1->id < order2->id; });
    for (auto order : orders)
        cout << order->id << " ";
    cout << endl;
}

float Compute_order_score(const Order *order, int largestOrderId)
{
    float score = order->weight + (largestOrderId - order->id) * 5;
    return score;
}

void Financial_report(const vector<Order *> &orders, const map<string, int> &cityDistance)
{
    vector<Order *> deliveredOrders = Find_order_by_status(orders, DELIVERED);

    int total_income = Get_total_income(deliveredOrders, cityDistance);
    cout << "Total income: " << total_income << endl;

    sort(deliveredOrders.begin(), deliveredOrders.end(), [](const auto &order1, const auto &order2)
         { return order1->id < order2->id; });

    for (auto order : deliveredOrders)
    {
        int cost = Calculate_cost(*order, cityDistance);
        cout << order->id << " " << cost << endl;
    }
}
int Get_total_income(const vector<Order *> &orders, const map<string, int> &cityDistance)
{
    int total_income = 0;
    for (auto order : orders)
    {
        int cost = Calculate_cost(*order, cityDistance);
        total_income += cost;
    }
    return total_income;
}
int Calculate_cost(const Order &order, const map<string, int> &cityDistance)
{
    int cost;
    if (order.destination == "Tehran")
        cost = cityDistance.at(order.origin) * order.weight;
    else
        cost = cityDistance.at(order.destination) * order.weight;
    return cost;
}

vector<Order *> Find_order_by_status(const vector<Order *> &orders, OrderStatus status)
{
    vector<Order *> targetOrders;
    for (const auto &order : orders)
        if (order->status == status)
            targetOrders.push_back(order);
    return targetOrders;
}
bool Loading_failed(bool condition)
{
    if (condition)
        cout << "No order could be loaded" << endl;

    return condition;
}
void Sort_orders_by_score(vector<Order *> &loadableOrders, int largestOrderId)
{

    sort(loadableOrders.begin(), loadableOrders.end(), [largestOrderId](const auto &order1, const auto &order2)
         {
        float score1 = Compute_order_score(order1, largestOrderId);
        float score2 = Compute_order_score(order2, largestOrderId);
        if(score1 == score2)
            return order1->id < order2->id;
        return score1 > score2; });
}
