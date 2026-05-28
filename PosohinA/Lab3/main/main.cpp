#include "../lib_interface/interfase.h"
#include "../lib_graph/graph_list.h"
#include "../lib_graph/graph_matrix.h"
#include "../lib_heap/d_heap.h"
#include "../lib_heap/binomial_heap.h"
#include "../lib_heap/priority_queue.h"
#include "../lib_dijkstra/graph_generator.h"
#include "../lib_dijkstra/connectivity.h"
#include <iostream>
#include<locale.h>



void printGraph(const Graph& graph) {
    int V = graph.getVertexCount();
    std::cout << "\n=== ГРАФ (" << V << " вершин) ===\n";
    for (int i = 0; i < V; i++) {
        std::cout << "Вершина " << i << " -> ";
        auto neighbors = graph.getNeighbors(i);
        if (neighbors.empty())
            std::cout << "нет рёбер";
        for (size_t j = 0; j < neighbors.size(); j++) {
            std::cout << neighbors[j].first << " (вес " << neighbors[j].second << ")";
            if (j < neighbors.size() - 1)
                std::cout << ", ";
        }
        std::cout << "\n";
    }
}


void printPath(const DijkstraResult& result, int target) {
    if (!isReachable(result, target)) {
        std::cout << "Вершина " << target << " недостижима.\n";
        return;
    }
    double dist = getDistance(result, target);
    std::vector<int> path = getPath(result, target);
    std::cout << "Стоимость: " << dist << "\nМаршрут: ";
    for (size_t i = 0; i < path.size(); i++) {
        std::cout << path[i];
        if (i < path.size() - 1)
            std::cout << " -> ";
    }
    std::cout << "\n";
}


void printAllDistances(const DijkstraResult& result) {
    std::cout << "\nРасстояния от вершины " << result.startVertex << ":\n";
    for (int i = 0; i < result.vertexCount; i++) {
        std::cout << "  " << i << ": ";
        if (isReachable(result, i))
            std::cout << getDistance(result, i);
        else
            std::cout << "недостижима";
        std::cout << "\n";
    }
}


int main() {
    setlocale(LC_ALL, "Russian");

    std::unique_ptr<Graph> graph;
    DijkstraResult result;
    bool dijkstraRun = false;
    int heapType = 1, dValue = 2;


    std::cout << "=== СОЗДАНИЕ ГРАФА ===\n1. Вручную\n2. Случайно\n";
    int choice;
    while (true) {
        std::cout << "Выберите (1-2): ";
        std::cin >> choice;
        if (std::cin.fail() || (choice != 1 && choice != 2)) {
            std::cout << "Ошибка!\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    if (choice == 1) {
        int V;
        while (true) {
            std::cout << "Вершин: ";
            std::cin >> V;
            if (std::cin.fail() || V < 0) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }
        if (V == 0) {
            std::cout << "Пусто.\n";
            return 0;
        }

        int maxE = V * (V - 1) / 2, E;
        while (true) {
            std::cout << "Рёбер (0-" << maxE << "): ";
            std::cin >> E;
            if (std::cin.fail() || E < 0 || E > maxE) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        auto g = std::make_unique<GraphList>(V);
        for (int i = 0; i < E; i++) {
            std::cout << "Ребро " << (i + 1) << "/" << E << ":\n";
            int u, v;
            double w;

            while (true) {
                std::cout << " u: ";
                std::cin >> u;
                if (std::cin.fail() || u < 0 || u >= V) {
                    std::cout << "Ошибка!\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                else {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
            }

            while (true) {
                std::cout << " v: ";
                std::cin >> v;
                if (std::cin.fail() || v < 0 || v >= V) {
                    std::cout << "Ошибка!\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                else {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
            }

            if (u == v) {
                std::cout << "Петли нельзя!\n";
                i--;
                continue;
            }

            while (true) {
                std::cout << " вес: ";
                std::cin >> w;
                if (std::cin.fail() || w < 0) {
                    std::cout << "Ошибка!\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                else {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
            }

            try {
                g->addEdge(u, v, w);
                std::cout << " ok\n";
            }
            catch (...) {
                std::cout << "Ошибка!\n";
                i--;
            }
        }
        graph = std::move(g);

    }
    else {
        int V;
        double den, minW, maxW;
        unsigned seed;

        while (true) {
            std::cout << "Вершин: ";
            std::cin >> V;
            if (std::cin.fail() || V < 0) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        if (V == 0) {
            std::cout << "Пусто.\n";
            return 0;
        }

        while (true) {
            std::cout << "Плотность (0-1): ";
            std::cin >> den;
            if (std::cin.fail() || den < 0 || den > 1) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        while (true) {
            std::cout << "Мин.вес: ";
            std::cin >> minW;
            if (std::cin.fail() || minW < 0) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        while (true) {
            std::cout << "Макс.вес: ";
            std::cin >> maxW;
            if (std::cin.fail() || maxW < minW) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        while (true) {
            std::cout << "Seed: ";
            std::cin >> seed;
            if (std::cin.fail()) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        graph = GraphGenerator::generateConnected(V, den, minW, maxW, seed);
    }

    std::cout << "\nГраф создан!\n";
    printGraph(*graph);

    std::cout << "\n=== КУЧА ===\n1. d-куча\n2. Биномиальная\n";
    while (true) {
        std::cout << "Тип: ";
        std::cin >> heapType;
        if (std::cin.fail() || (heapType != 1 && heapType != 2)) {
            std::cout << "Ошибка!\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    if (heapType == 1) {
        while (true) {
            std::cout << "d (>=2): ";
            std::cin >> dValue;
            if (std::cin.fail() || dValue < 2) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }
    }

    std::cout << "\n=== ДЕЙКСТРА ===\n";
    int VV = graph->getVertexCount();
    int start;

    while (true) {
        std::cout << "Старт (0-" << (VV - 1) << "): ";
        std::cin >> start;
        if (std::cin.fail() || start < 0 || start >= VV) {
            std::cout << "Ошибка!\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    auto un = findUnreachableVertices(*graph, start);
    if (!un.empty()) {
        std::cout << "Не связный! Недостижимы: ";
        for (int v : un)
            std::cout << v << " ";
        std::cout << "\nЗапустить? (1-да,0-нет): ";
        int r;
        std::cin >> r;
        if (r != 1)
            return 0;
    }

    if (heapType == 1)
        result = runDijkstra(*graph, start, std::make_unique<DHeap>(VV));
    else
        result = runDijkstra(*graph, start, std::make_unique<BinomialHeap>(VV));

    dijkstraRun = true;
    std::cout << "Готово!\n";
    printAllDistances(result);

    // ====== ЗАПРОСЫ ======
    do {
        std::cout << "\n1.Путь\n2.Расстояния\n3.Граф\n0.Выход\n";
        while (true) {
            std::cin >> choice;
            if (std::cin.fail() || choice < 0 || choice > 3) {
                std::cout << "Ошибка!\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        if (choice == 1) {
            int t;
            std::cout << "Вершина: ";
            std::cin >> t;
            printPath(result, t);
        }
        else if (choice == 2) {
            printAllDistances(result);
        }
        else if (choice == 3) {
            printGraph(*graph);
        }
    } while (choice != 0);

    std::cout << "Пока!\n";
    return 0;
}