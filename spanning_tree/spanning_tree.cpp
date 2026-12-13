#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <string>
#include <clocale>
#include <limits>
#include <utility>

//Структура ребра
struct Edge
{
    int from; //Откуда идёт ребро
    int to; //Куда идёт ребро
    int weight; //Вес ребра

    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

//Структура размеров графа
struct GraphSize
{
    int vertexCount;
    int edgeCount;
};

//Функиция очистки буффера
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

//Функция поиска, которая создает массив минимальных ребер, которые идут к i вершине
std::vector<std::vector<std::pair<int, int>>> findMinEdges(std::vector<Edge>& graph, GraphSize& size) {
    std::vector<std::vector<std::pair<int, int>>> minEdges(size.vertexCount + 1);
    for (const auto& edge : graph) {
        minEdges[edge.from].push_back({ edge.to, edge.weight });
        minEdges[edge.to].push_back({ edge.from, edge.weight });
    }

    return minEdges;
}

void primMST(GraphSize& size, std::vector<Edge>& graph) {
    std::vector<std::vector<std::pair<int, int>>> minEdges = findMinEdges(graph, size);
    std::vector<bool> visitedVertex(size.vertexCount + 1, false);
    std::vector<Edge> path;

    visitedVertex[1] = true;
    int totalWeight = 0;

    for (int i = 0; i < size.vertexCount - 1; ++i) {
        int minWeight = INT_MAX;
        int bestFrom = -1;
        int bestTo = -1;

        for (int from = 1; from <= size.vertexCount; ++from) {
            if (!visitedVertex[from]) continue;

            for (const auto& edge : minEdges[from]) {
                int to = edge.first;
                int weight = edge.second;

                if (!visitedVertex[to] && weight < minWeight) {
                    minWeight = weight;
                    bestFrom = from;
                    bestTo = to;
                }
            }
        }

        if (bestTo == -1) break;

        visitedVertex[bestTo] = true;
        path.push_back({ bestFrom, bestTo, minWeight });
        totalWeight += minWeight;
        std::cout << "\nДобавлено ребро: " << bestFrom << " - " << bestTo
            << " (вес " << minWeight << ")\n";
    }

    if (static_cast<int>(path.size()) != size.vertexCount - 1) {
        std::cout << "Граф несвязный, остовного дерева не существует.\n";
    }
    else {
        std::cout << "\nМинимальное остовное дерево (Прим):\n";
        for (const Edge& e : path) {
            std::cout << e.from << " - " << e.to << " (вес " << e.weight << ")\n";
        }
        std::cout << "Суммарный вес: " << totalWeight << "\n";
    }
}

//Функция ввода размеров графа
GraphSize inputGraphSize() {
    std::cout << "Введите количество вершин и ребер. Формат ввода (int int).\n";
    GraphSize size;
    if (!(std::cin >> size.vertexCount >> size.edgeCount)) {
        throw std::invalid_argument("Ошибка формата ввода. Требуется написать 2 целых числа через пробел.");
    }
    if (size.vertexCount <= 0) {
        throw std::invalid_argument("Количество вершин должно быть строго больше 0.");
    }
    if (size.edgeCount < 0) {
        throw std::invalid_argument("Количество ребер должно быть не меньше 0.");
    }

    return size;
}

//Функция ввода ребер
std::vector<Edge> inputEdges(GraphSize& size) {
    std::vector<Edge> graph(size.edgeCount);
    std::cout << "Введите вершины и ребра. Формат ввода (откуда куда вес).\n";

    for (int i = 0; i < size.edgeCount; ++i) {
        if (!(std::cin >> graph[i].from >> graph[i].to >> graph[i].weight)) {
            throw std::invalid_argument("Некорректный формат данных ребра");
        }
        if (graph[i].from < 1 || graph[i].from > size.vertexCount || graph[i].to < 1 || graph[i].to > size.vertexCount) {
            throw std::invalid_argument("Номер вершины должен быть в пределах от 1 до " + std::to_string(size.vertexCount));
        }
    }
    return graph;
}

//Граф по умолчанию: 5 вершин, 7 рёбер
GraphSize getDefaultSize() {
    GraphSize size;
    size.vertexCount = 5;
    size.edgeCount = 7;
    return size;
}

std::vector<Edge> getDefaultGraph() {
    return {
        {1, 2, 2},
        {1, 3, 3},
        {2, 3, 1},
        {2, 4, 4},
        {3, 4, 5},
        {3, 5, 6},
        {4, 5, 7}
    };
}

void findMinSpanningTree(std::vector<Edge>& graph, GraphSize size) {
    std::sort(graph.begin(), graph.end());
    std::vector<int> componentId(size.vertexCount + 1);

    for (int i = 0; i < static_cast<int>(componentId.size()); ++i) {
        componentId[i] = i;
    }

    std::vector<Edge> path;
    int totalWeight = 0;

    for (int i = 0; i < static_cast<int>(graph.size()); ++i) {
        if (componentId[graph[i].from] == componentId[graph[i].to]) {
            continue;
        }
        else {
            path.push_back(graph[i]);
            totalWeight += graph[i].weight;
            std::cout << "\nДобавлено ребро: " << graph[i].from << " - " << graph[i].to
                << " (вес " << graph[i].weight << ")\n";
            int newId = componentId[graph[i].from];
            int oldId = componentId[graph[i].to];
            for (int j = 1; j < static_cast<int>(componentId.size()); ++j) {
                if (componentId[j] == oldId) {
                    std::cout << "  componentId[" << j << "]: " << oldId << " -> " << newId << "\n";
                    componentId[j] = newId;
                }
            }
        }

        if (path.size() == static_cast<size_t>(size.vertexCount - 1)) {
            break;
        }
    }

    if (path.size() != static_cast<size_t>(size.vertexCount - 1)) {
        std::cout << "Граф несвязный, остовного дерева не существует.\n";
    }
    else {
        std::cout << "\nМинимальное остовное дерево:\n";
        for (const Edge& e : path) {
            std::cout << e.from << " - " << e.to << " (вес " << e.weight << ")\n";
        }
        std::cout << "Суммарный вес: " << totalWeight << "\n";
    }
}

void dfs(int curr, std::vector<Edge>& graph, std::vector<bool>& visited) {
    visited[curr - 1] = true;
    for (const auto& edge : graph) {
        if (edge.from == curr && !visited[edge.to - 1]) {
            dfs(edge.to, graph, visited);
        }
        else if (edge.to == curr && !visited[edge.from - 1]) {
            dfs(edge.from, graph, visited);
        }
    }
}

bool isConnected(std::vector<Edge>& graph, GraphSize& size) {
    if (size.vertexCount <= 1) return true;

    std::vector<bool> visited(size.vertexCount, false);
    dfs(1, graph, visited);

    for (int i = 0; i < size.vertexCount; ++i) {
        if (visited[i] != true) {
            return false;
        }
    }
    return true;
}

void deleteEdges(std::vector<Edge> graph, GraphSize& size) {
    if (!isConnected(graph, size)) {
        std::cout << "Граф несвязный, остовного дерева не существует";
        return;
    }

    std::sort(graph.begin(), graph.end(), [](const Edge& a, const Edge& b) {
        return a.weight > b.weight;
        });

    auto it = graph.begin();
    while (graph.size() != static_cast<size_t>(size.vertexCount - 1) && it != graph.end()) {

        std::cout << "\nУдалено ребро: " << it->from << " - " << it->to << " (вес " << it->weight << ")\n";
        int copy_from = it->from;
        int copy_to = it->to;
        int copy_weight = it->weight;
        it = graph.erase(it);

        if (!isConnected(graph, size)) {
            it = graph.insert(it, { copy_from, copy_to, copy_weight });
            ++it;
            std::cout << "\nВернули ребро: " << copy_from << " - " << copy_to << " (вес " << copy_weight << ")\n";
        }
    }

    int totalWeight = 0;
    std::cout << "\nМинимальное остовное дерево (обратное удаление):\n";
    for (const Edge& e : graph) {
        totalWeight += e.weight;
        std::cout << e.from << " - " << e.to << " (вес " << e.weight << ")\n";
    }
    std::cout << "Суммарный вес: " << totalWeight << "\n";
}

void boruvkaMST(std::vector<Edge>& graph, GraphSize& size) {
    std::vector<int> componentId(size.vertexCount + 1);
    for (int i = 1; i <= size.vertexCount; ++i) {
        componentId[i] = i;
    }

    std::vector<Edge> path;
    int totalWeight = 0;
    int numComponents = size.vertexCount;

    while (numComponents > 1) {
        std::vector<int> cheapestEdge(size.vertexCount + 1, -1);

        for (int i = 0; i < static_cast<int>(graph.size()); ++i) {
            int compFrom = componentId[graph[i].from];
            int compTo = componentId[graph[i].to];

            if (compFrom == compTo) continue;

            if (cheapestEdge[compFrom] == -1 || graph[i].weight < graph[cheapestEdge[compFrom]].weight) {
                cheapestEdge[compFrom] = i;
            }
            if (cheapestEdge[compTo] == -1 || graph[i].weight < graph[cheapestEdge[compTo]].weight) {
                cheapestEdge[compTo] = i;
            }
        }

        bool addedAny = false;

        for (int comp = 1; comp <= size.vertexCount; ++comp) {
            int edgeIdx = cheapestEdge[comp];
            if (edgeIdx == -1) continue;

            int compFrom = componentId[graph[edgeIdx].from];
            int compTo = componentId[graph[edgeIdx].to];

            if (compFrom == compTo) continue;

            path.push_back(graph[edgeIdx]);
            totalWeight += graph[edgeIdx].weight;
            addedAny = true;
            std::cout << "\nДобавлено ребро: " << graph[edgeIdx].from << " - " << graph[edgeIdx].to
                << " (вес " << graph[edgeIdx].weight << ")\n";

            int newId = compFrom;
            int oldId = compTo;
            for (int j = 1; j <= size.vertexCount; ++j) {
                if (componentId[j] == oldId) {
                    componentId[j] = newId;
                }
            }
            --numComponents;
        }

        if (!addedAny) {
            break;
        }
    }

    if (static_cast<int>(path.size()) != size.vertexCount - 1) {
        std::cout << "Граф несвязный, остовного дерева не существует.\n";
    }
    else {
        std::cout << "\nМинимальное остовное дерево (Борувка):\n";
        for (const Edge& e : path) {
            std::cout << e.from << " - " << e.to << " (вес " << e.weight << ")\n";
        }
        std::cout << "Суммарный вес: " << totalWeight << "\n";
    }
}

int main()
{
    std::setlocale(LC_ALL, "Russian");

    GraphSize size;
    std::vector<Edge> graph;

    std::cout << "Выберите способ задания графа:\n";
    std::cout << "  1 - Ввести граф вручную\n";
    std::cout << "  2 - Использовать граф по умолчанию (5 вершин, 7 рёбер)\n";
    std::cout << "Ваш выбор: ";

    int choice = 0;
    while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cerr << "Ошибка: введите 1 или 2.\n";
        clearInputBuffer();
        std::cout << "Ваш выбор: ";
    }

    if (choice == 2) {
        size = getDefaultSize();
        graph = getDefaultGraph();
        std::cout << "\nИспользуется граф по умолчанию:\n";
        std::cout << "Вершин: " << size.vertexCount << ", рёбер: " << size.edgeCount << "\n";
        std::cout << "Рёбра (откуда куда вес):\n";
        for (const auto& e : graph) {
            std::cout << "  " << e.from << " " << e.to << " " << e.weight << "\n";
        }
    }
    else {
        while (true) {
            try {
                size = inputGraphSize();
                break;
            }
            catch (std::invalid_argument& e) {
                std::cerr << "Ошибка: " << e.what() << "\nПопробуйте заново.\n\n";
                clearInputBuffer();
            }
        }

        while (true) {
            try {
                graph = inputEdges(size);
                break;
            }
            catch (std::invalid_argument& e) {
                std::cerr << "Ошибка: " << e.what() << "\nВведите все рёбра заново.\n\n";
                clearInputBuffer();
            }
        }
    }

    std::cout << "\nДанные успешно обработаны!\n";

    std::cout << "\n=== Краскал ===\n";
    findMinSpanningTree(graph, size);

    std::cout << "\n=== Прим ===\n";
    primMST(size, graph);

    std::cout << "\n=== Обратное удаление ===\n";
    deleteEdges(graph, size);

    std::cout << "\n=== Борувка ===\n";
    boruvkaMST(graph, size);

    return 0;
}