// Offline comparison only. No game process access. Input from road-survey.mjs.
#include "RoadAccess.h"
#include <array>
#include <functional>
#include <iostream>
#include <map>
#include <queue>
#include <charconv>
#include <vector>

using Hub = std::array<double, 3>;
struct Edge { int id; Hub to; double metres; };
using Graph = std::map<Hub, std::vector<Edge>>;

void compare(const Graph& graph, Hub start, Hub goal, int marked, std::string_view model)
{
    using Step = std::pair<double, Hub>;
    std::priority_queue<Step, std::vector<Step>, std::greater<Step>> pending;
    std::map<Hub, double> best{{start, 0}};
    std::map<Hub, std::pair<Hub, int>> previous;
    pending.push({0, start});
    std::cout << model << " restricted=" << marked;
    while (!pending.empty()) {
        auto [cost, hub] = pending.top();
        pending.pop();
        if (cost > best.at(hub)) continue;
        if (hub == goal) {
            std::vector<int> path;
            while (hub != start) {
                auto [parent, id] = previous.at(hub);
                path.push_back(id);
                hub = parent;
            }
            std::cout << " metres=" << cost << " via";
            for (auto it = path.rbegin(); it != path.rend(); ++it) std::cout << ' ' << *it;
            std::cout << '\n';
            return;
        }
        for (auto& edge : graph.at(hub)) {
            if (!allowsRoad(model, edge.id == marked)) continue;
            const double next = cost + edge.metres;
            if (best.count(edge.to) && best.at(edge.to) <= next) continue;
            best[edge.to] = next;
            previous[edge.to] = {hub, edge.id};
            pending.push({next, edge.to});
        }
    }
    std::cout << " unreachable\n";
}

bool parseIndex(std::string_view input, int& value)
{
    const auto end = input.data() + input.size();
    const auto result = std::from_chars(input.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end && value >= 0;
}

int main(int argc, char** argv)
{
    int from, to, marked;
    if (argc != 4 || !parseIndex(argv[1], from) || !parseIndex(argv[2], to) ||
        !parseIndex(argv[3], marked) || from == to) {
        std::cerr << "Usage: RoadComparison FROM TO RESTRICTED_FRAGMENT < survey.txt\n";
        return 2;
    }
    Graph graph;
    std::map<int, std::vector<Hub>> doors;
    int id, direction, a, b;
    double length;
    Hub u, v;
    bool found = false;
    while (std::cin >> id) {
        if (!(std::cin >> direction >> a >> b >> length >> u[0] >> u[1] >> u[2]
                       >> v[0] >> v[1] >> v[2]) || !(length > 0)) return 2;
        // Inkershta control: nOneWay 2 permits hub 1 to hub 0 only.
        // Keep other unverified direction codes out of this comparison.
        if (direction != 0 && direction != 2) continue;
        if (id == marked) found = true;
        if (direction == 0) {
            if (a >= 0) doors[a].push_back(u);
            if (b >= 0) doors[b].push_back(v);
            graph[u].push_back({id, v, length});
        } else {
            graph.try_emplace(u); // The destination may have no outgoing roads.
        }
        graph[v].push_back({id, u, length});
    }
    if (!std::cin.eof() || !found || doors[from].size() != 1 || doors[to].size() != 1) {
        std::cerr << "Require a supported fragment and two unambiguous two-way entrances\n";
        return 2;
    }
    for (auto model : {"personal_f126", bicycle, speedBicycle, "unknown"}) {
        compare(graph, doors[from][0], doors[to][0], -1, model);
        compare(graph, doors[from][0], doors[to][0], marked, model);
        compare(graph, doors[to][0], doors[from][0], marked, model);
    }
}
