#include "interfase.h"
#include "../lib_graph/graph_list.h"
#include "../lib_graph/graph_matrix.h"
#include "../lib_dijkstra/graph_generator.h"
#include "../lib_dijkstra/connectivity.h"
#include "../lib_heap/d_heap.h"
#include "../lib_heap/binomial_heap.h"
#include <iostream>
#include <limits>
#include <iomanip>

Application::Application()
    : dijkstraRun(false)
    , heapType(1)
    , dValue(2) {
}

void Application::run() {
    createGraph();

    if (!graph || graph->getVertexCount() == 0) {
        std::cout << "Граф пуст. Завершение работы.\n";
        return;
    }
    printGraph();

    chooseHeap();
    runDijkstra1();

    if (dijkstraRun) 
        showResults();
    
}


void Application::createGraph() {
    std::cout << "Cоздаем граф\n";
    std::cout << "1. Вручную\n";
    std::cout << "2. Случайно\n";

    int choice;
    while (true) {
        std::cin >> choice;

        if (std::cin.fail() || (choice != 1 && choice != 2)) {
            std::cout << "  Ошибка! Введите 1 или 2.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    if (choice == 1) {
        createGraphManually();
    }
    else {
        createGraphRandom();
    }
}

void Application::createGraphManually() {
    int V;
    while (true) {
        std::cout << "Вершин: ";
        std::cin >> V;

        if (std::cin.fail() || V < 0) {
            std::cout << "  Ошибка! Введите неотрицательное целое число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    if (V == 0) {
        graph = nullptr;
        return;
    }

    int maxE = V * (V - 1) / 2;
    int E;
    while (true) {
        std::cout << "Рёбер 0-" << maxE;
        std::cin >> E;

        if (std::cin.fail() || E < 0 || E > maxE) {
            std::cout << "  Ошибка! Введите число от 0 до " << maxE << ".\n";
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
        std::cout << "\nРебро " << (i + 1) << "/" << E << ":\n";

        int u, v;
        double w;

        while (true) {
            std::cout << "  u: ";
            std::cin >> u;
            if (std::cin.fail() || u < 0 || u >= V) {
                std::cout << "    Ошибка! Введите число от 0 до " << V - 1 << ".\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        while (true) {
            std::cout << "  v: ";
            std::cin >> v;
            if (std::cin.fail() || v < 0 || v >= V) {
                std::cout << "    Ошибка! Введите число от 0 до " << V - 1 << ".\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        if (u == v) {
            std::cout << "Некоректно\n";
            i--;
            continue;
        }

        while (true) {
            std::cout << "  вес: ";
            std::cin >> w;
            if (std::cin.fail() || w < 0) {
                std::cout << "    Ошибка! Вес должен быть положительный.\n";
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
            std::cout << "  → Ребро добавлено\n";
        }
        catch (const std::exception& e) {
            std::cout << "  Ошибка: " << e.what() << "\n";
            i--;
        }
    }

    graph = std::move(g);
}

void Application::createGraphRandom() {
    int V;
    double density, minWeight, maxWeight;
    unsigned seed;

    while (true) {
        std::cout << "Вершин: ";
        std::cin >> V;
        if (std::cin.fail() || V <= 0) {
            std::cout << "  Ошибка! Введите положительное целое число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        std::cout << "Плотность (0-1): ";
        std::cin >> density;
        if (std::cin.fail() || density < 0 || density > 1) {
            std::cout << "  Ошибка! Плотность от 0 до 1.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        std::cout << "Мин. вес ребра: ";
        std::cin >> minWeight;
        if (std::cin.fail() || minWeight < 0) {
            std::cout << "  Ошибка! Введите положительное число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        std::cout << "Макс. вес ребра: ";
        std::cin >> maxWeight;
        if (std::cin.fail() || maxWeight < minWeight) {
            std::cout << "  Ошибка! Макс. вес должен быть >= мин. веса\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        std::cout << "введите целое зеро рандома";
        std::cin >> seed;
        if (std::cin.fail()) {
            std::cout << "  Ошибка! Введите целое число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    graph = GraphGenerator::generateConnected(V, density, minWeight, maxWeight, seed);
}

void Application::chooseHeap() {
    std::cout << "выберете кучу\n";
    std::cout << "1. d-куча\n";
    std::cout << "2. Биномиальная куча\n";

    while (true) {
        std::cout << "Тип кучи: ";
        std::cin >> heapType;

        if (std::cin.fail() || (heapType != 1 && heapType != 2)) {
            std::cout << "  Ошибка! Введите 1 или 2.\n";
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
            std::cout << "Параметр d (>=2): ";
            std::cin >> dValue;

            if (std::cin.fail() || dValue < 2) {
                std::cout << "  Ошибка! Введите число >= 2.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }
        std::cout << "Выбрана d-куча с d = " << dValue << "\n";
    }
    else {
        std::cout << "Выбрана биномиальная куча\n";
    }
}

void Application::runDijkstra1() {
    int V = graph->getVertexCount();
    int start;

    while (true) {
        std::cout << "Стартовая вершина для алгоритма Дейгстры 0-" << V - 1;
        std::cin >> start;

        if (std::cin.fail() || start < 0 || start >= V) {
            std::cout << "  Ошибка! Введите число от 0 до " << V - 1 << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }

    auto unreachable = findUnreachableVertices(*graph, start);
    if (!unreachable.empty()) {
        std::cout << "\nГраф не связный\n";
        std::cout << "Есть недостижимые вершины: ";
        for (int v : unreachable) 
            std::cout << v << " ";
        
        std::cout << "\n";

        int choice;
        while (true) {
            std::cout << "Продолжить? 1-да, 0-нет: ";
            std::cin >> choice;

            if (std::cin.fail() || (choice != 0 && choice != 1)) {
                std::cout << "  Ошибка! Введите 0 или 1.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        if (choice != 1) {
            std::cout << "Операция отменена.\n";
            return;
        }
    }

    if (heapType == 1) {
        result = runDijkstra(*graph, start, std::make_unique<DHeap>(V));
    }
    else {
        result = runDijkstra(*graph, start, std::make_unique<BinomialHeap>(V));
    }

    dijkstraRun = true;
}

void Application::showResults() {
    if (!dijkstraRun) {
        return;
    }

    int choice;
    do {
        std::cout << "Что хотите сделать?\n";
        std::cout << "1. Найти путь до вершины\n";
        std::cout << "2. Показать все расстояния\n";
        std::cout << "3. Показать граф\n";
        std::cout << "0. Выход\n";

        while (true) {
            std::cout << "Выберите: ";
            std::cin >> choice;

            if (std::cin.fail() || choice < 0 || choice > 3) {
                std::cout << "  Ошибка! Введите число от 0 до 3.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
        }

        switch (choice) {
        case 1: {
            int target;
            while (true) {
                std::cout << "Целевая вершина 0-" << result.vertexCount - 1;
                std::cin >> target;

                if (std::cin.fail() || target < 0 || target >= result.vertexCount) {
                    std::cout << "  Ошибка! Введите число от 0 до " << result.vertexCount - 1 << ".\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                else {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
            }
            printPath(target);
            break;
        }
        case 2:
            printAllDistances();
            break;
        case 3:
            printGraph();
            break;
        case 0:
            break;
        }
    } while (choice != 0);
}

void Application::printGraph() const {
    if (!graph) {
        std::cout << "Графа нет\n";
        return;
    }
    int V = graph->getVertexCount();
    std::cout << "ГРАФ " << V << " вершин\n\n";

    for (int i = 0; i < V; i++) {
        std::cout << "Вершина " << i <<"имеет ребро с ";
        auto neighbors = graph->getNeighbors(i);

        if (neighbors.empty()) {
            std::cout << "нет рёбер";
        }
        else {
            for (size_t j = 0; j < neighbors.size(); j++) {
                std::cout << neighbors[j].first<< ' ' << std::fixed
                    << std::setprecision(2) << neighbors[j].second;
                if (j < neighbors.size() - 1) {
                    std::cout << ", ";
                }
            }
        }
        std::cout << "\n";
    }
}

void Application::printAllDistances() const {
    if (!dijkstraRun) 
        return;
    

    std::cout << "растояния" << result.startVertex << "\n";

    for (int i = 0; i < result.vertexCount; i++) {
        std::cout << "  " << i << ": ";
        if (isReachable(result, i)) 
            std::cout << std::fixed << std::setprecision(2) << getDistance(result, i);
        
        else 
            std::cout << "недостижима";
        
        std::cout << "\n";
    }
}

void Application::printPath(int target) const {
    if (!dijkstraRun) 
        return;
    

    std::cout << "путь до вкршины " << target << "\n\n";

    if (!isReachable(result, target)) {
        std::cout << target << " недостижима из вершины "<< result.startVertex << "\n";
        return;
    }

    double dist = getDistance(result, target);
    std::vector<int> path = getPath(result, target);

    std::cout << "Стоимость пути: " << std::fixed << std::setprecision(2) << dist << "\n";
    std::cout << "Маршрут: ";

    for (size_t i = 0; i < path.size(); i++) {
        std::cout << path[i];
        if (i < path.size() - 1) {
            std::cout << " → ";
        }
    }
    std::cout << "\n";
}