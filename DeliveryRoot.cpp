#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <string>

using namespace std;

void dijkstra(map<string, vector<pair<string, int>>> &graph,
              string start,
              string end)
{
    map<string, int> distance;
    map<string, string> previous;

    for (auto node : graph)
    {
        distance[node.first] = INT_MAX;
    }

    if (graph.find(start) == graph.end() || graph.find(end) == graph.end())
    {
        cout << "\nInvalid City Name!" << endl;
        return;
    }

    distance[start] = 0;

    priority_queue<
        pair<int, string>,
        vector<pair<int, string>>,
        greater<pair<int, string>>> pq;

    pq.push({0, start});

    while (!pq.empty())
    {
        int currentDistance = pq.top().first;
        string currentNode = pq.top().second;
        pq.pop();

        for (auto neighbor : graph[currentNode])
        {
            string nextNode = neighbor.first;
            int weight = neighbor.second;

            int newDistance = currentDistance + weight;

            if (newDistance < distance[nextNode])
            {
                distance[nextNode] = newDistance;
                previous[nextNode] = currentNode;
                pq.push({newDistance, nextNode});
            }
        }
    }

    if (distance[end] == INT_MAX)
    {
        cout << "\nNo Route Found!" << endl;
        return;
    }

    vector<string> path;
    string current = end;

    while (current != start)
    {
        path.push_back(current);
        current = previous[current];
    }

    path.push_back(start);

    cout << "\nShortest Route: ";

    for (int i = path.size() - 1; i >= 0; i--)
    {
        cout << path[i];

        if (i != 0)
        {
            cout << " -> ";
        }
    }

    cout << "\nTotal Distance: " << distance[end] << " KM" << endl;
    cout << "Delivery Successful!" << endl;
}

int main()
{
    map<string, vector<pair<string, int>>> graph;

    graph["shaheb bazar"] = {
        {"newmarket", 2},
        {"talaimari", 1},
        {"railget", 1},
        {"amchottor",1}
    };

    graph["newmarket"] = {
        {"shaheb bazar", 2},
        {"talaimari", 2}
    };

    graph["talaimari"] = {
        {"shaheb bazar", 1},
        {"newmarket", 2}
    };

    graph["railget"] = {
        {"shaheb bazar", 1},
        {"amchottor", 1}
    };

    graph["meherchondi"] = {
        {"amchottor", 2}
    };

    graph["amchottor"] = {
        {"meherchondi", 2},
        {"khorkhori", 1},
        {"railget", 1},
        {"shaheb bazar", 1}
    };

    graph["khorkhori"] = {
        {"amchottor", 1}
    };

    string source, destination;

    cout << "Available Cities:" << endl;
    cout << "shaheb bazar, newmarket, talaimari, railget, meherchondi, amchottor, khorkhori" << endl;

    cout << "\nEnter Source City: ";
    getline(cin, source);

    cout << "Enter Destination City: ";
    getline(cin, destination);

    dijkstra(graph, source, destination);

    return 0;
}