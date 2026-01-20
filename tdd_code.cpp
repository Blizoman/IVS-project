//======= Copyright (c) 2025, FIT VUT Brno, All rights reserved. ============//
//
// Purpose:     Test Driven Development - graph
//
// $NoKeywords: $ivs_project_1 $tdd_code.cpp
// $Author:     Andrej Bliznak <xblizna00@stud.fit.vutbr.cz>
// $Date:       $2025-02-19
//============================================================================//
/**
 * @file tdd_code.cpp
 * @author Martin Dočekal
 * @author Karel Ondřej
 *
 * @brief Implementace metod tridy reprezentujici graf.
 */

#include "tdd_code.h"

Graph::Graph() : head(nullptr), tail(nullptr) {}

Graph::~Graph() {}

std::vector<Node*> Graph::nodes() {
    std::vector<Node*> nodes;  // vektor ukazatelov pre vsetky
    Node* node_actual = head;  // uzly.

    while (node_actual != nullptr) {      // Loop dokym last->ptr != nullptr
        nodes.push_back(node_actual);     // natlaci do vektoru
        node_actual = node_actual->next;  // prepne na dalsi node...
    }
    return nodes;
}

std::vector<Edge> Graph::edges() const {
    std::vector<Edge> edges;                // to isteako pri uzloch akurat
                                            // nepracujeme s ukazatelmi ale priamo
    for (const auto& edge : this->edge_) {  // s hranami
        edges.push_back(edge);
    }

    return edges;
}

Node* Graph::addNode(size_t nodeId) {
    std::vector<Node*> nodes;
    Node* actual = head;

    while (actual != nullptr) {  // overenie ci uzol neexistuje
        if (actual->id == nodeId) {
            return nullptr;
        }
        actual = actual->next;
    }

    Node* new_node = new Node();  // setup nove uzlu
    new_node->id = nodeId;        // teda nastavenie jeho id
    new_node->color = 0;          // farba (0 = bez farby)
    new_node->next = nullptr;     // naslednika nema

    if (head == nullptr) {  // ak bol list uzlov prazdny
        head = new_node;    // tak automaticky je prave toto
        tail = new_node;    // jediny node ktory mame liste
        return new_node;
    }

    tail->next = new_node;  // novy uzol zaradujem na posledne
    tail = new_node;        // miesto v liste

    return new_node;
}

bool Graph::addEdge(const Edge& edge) {
    if (containsEdge(edge)) {
        return false;  // existujuca hrana
    }
    if (edge.a == edge.b) {
        return false;  // pripad smyciek
    }

    Node* nodeA = getNode(edge.a);  // addition uzlu 'a'
    if (nodeA == nullptr) {
        nodeA = addNode(edge.a);
    }

    Node* nodeB = getNode(edge.b);  // addition uzlu 'b'
    if (nodeB == nullptr) {
        nodeB = addNode(edge.b);
    }

    edge_.push_back(edge);  // posleme hrnau do edge_ vektora
    return true;
}

void Graph::addMultipleEdges(const std::vector<Edge>& edges) {
    for (const auto& boss : edges) {
        if (containsEdge(boss)) {
            continue;  // tymto zabezpecime ze existujucu hranu
        }
        if (boss.a == boss.b) {
            continue;  // alebo smycky preskocime
        }
        // teraz overime existenciu uzlov
        Node* nodeA = getNode(boss.a);
        if (nodeA == nullptr) {
            nodeA = addNode(boss.a);
        }
        Node* nodeB = getNode(boss.b);  // rovnako ako v addEdge()
        if (nodeB == nullptr) {
            nodeB = addNode(boss.b);
        }
        // nakoniec len pridame hranu do grafu ako je pozadovane
        addEdge(boss);
    }
}

Node* Graph::getNode(size_t nodeId) {
    Node* actual = head;

    while (actual != nullptr) {      // precyklime list dokym
        if (actual->id == nodeId) {  // nenarazime na hladane
            return actual;           // ID
        }
        actual = actual->next;
    }
    return nullptr;
}

bool Graph::containsEdge(const Edge& edge) const {
    for (const auto& boss : edge_) {  // prejdeme cez vsetky
        if (boss == edge) {           // hrany a porovnavame
            return true;              // ich s danou hranou
        }
    }
    return false;
}

void Graph::removeNode(size_t nodeId) {
    Node* actual = head;
    Node* tmp = nullptr;
    Node* pmt = nullptr;

    if (head == nullptr) {  // ak je graf prazdny
        throw std::out_of_range("The graph is empty! \n");
    }

    while (actual != nullptr) {
        if (actual->id == nodeId) {
            if (actual == head) {  // case pre zaciatok zoznamu
                head = actual->next;
                if (head != nullptr) {
                    head->prev = nullptr;
                }
            } else if (actual == tail) {  // case pre koniec zoznamu
                tail = actual->prev;
                if (tail != nullptr) {
                    tail->next = nullptr;
                }
            } else {
                pmt = actual->prev;  // pre vsetky ostatne uzly
                tmp = actual->next;
                pmt->next = tmp;
                tmp->prev = pmt;
            }
            auto boss = edge_.begin();
            for (boss; boss != edge_.end(); boss) {            // cyklime cez kontajner
                if (boss->a == nodeId || boss->b == nodeId) {  // vymazeme hranu ktora obsahuje dany uzol
                    boss = edge_.erase(boss);                  // odstranenie hrany nam donatne novu hodnotu
                }  // pre cyklenie
                else {
                    boss++;  // pri nevyskyte hrany ho manualne zvysujeme posuvame
                }
            }
            delete actual;
            return;
        }
        actual = actual->next;  // posun k dalsim uzlom
    }
    // ak sa nenasiel dany node
    throw std::out_of_range("The node is not a part of graph! \n");
}

void Graph::removeEdge(const Edge& edge) {
    auto boss = edge_.begin();
    for (boss; boss != edge_.end(); boss++) {  // cyklime cez kontajner
        if (*boss == edge) {                   // porovname hladanu hranu s s argumentom a vymazeme pri zhode
            edge_.erase(boss);
            return;
        }
    }
    throw std::out_of_range("The edge is not a part of graph! \n");
}

size_t Graph::nodeCount() const {
    auto size = 0;
    Node* active = head;
    while (active != nullptr) {  // po kazden iteracii
        size++;                  // inkrementuje size
        active = active->next;
    }

    return size;
}

size_t Graph::edgeCount() const {
    auto size = 0;
    for (const auto& boss : edge_) {  // prechod cez cely kontajner
        size++;                       // inkrementacia size
    }
    return size;
}

size_t Graph::nodeDegree(size_t nodeId) const {
    bool real_one = false;
    for (const auto& boss : edge_) {                 // prechod cez vsetky hrany, kontrola ci
        if (boss.a == nodeId || boss.b == nodeId) {  // vobec existuje dany uzol na nejakej
            real_one = true;                         // edge
            break;
        }
    }
    if (!real_one) {
        throw std::out_of_range("The node is not a part of graph! \n");
    }

    auto count = 0;
    auto boss = edge_.begin();
    for (boss; boss != edge_.end(); boss++) {          // pocitadlo pre pocet stupnov
        if (boss->a == nodeId || boss->b == nodeId) {  // daneho uzlu
            count++;
        }
    }
    return count;
}

size_t Graph::graphDegree() const {  // boss = edge
    auto top = 0;
    Node* active = head;

    while (active != nullptr) {  // cez kazdy uzol pociatok deg = 0;
        auto degree = 0;

        for (const auto& boss : edge_) {                         // pre kazdy uzol pocet hran + deg.
            if (boss.a == active->id || boss.b == active->id) {  // vlastne jedna hrana moze
                degree++;                                        // jeden uzol obsahovat iba raz
            }
        }
        if (degree > top) {  // ak deg aktivneho uzla > max, max = stupen aktivneho uzla
            top = degree;
        }

        active = active->next;
    }

    return top;
}

void Graph::coloring() {  // boss = edge
    Node* active = head;

    while (active != nullptr) {
        std::set<int> neighborColors;  // vektor susedov

        for (const auto& boss : edge_) {          // je potreba skotrolovat obe strany hran
            if (boss.a == active->id) {           // zhoda s aktualne vybranym uzlom, nastavenie suseda
                auto neighbor = getNode(boss.b);  // nasledne priradenie jeho farby
                if (neighbor != nullptr) {        // do nasho vektora farieb
                    neighborColors.insert(neighbor->color);
                }
            }
            if (boss.b == active->id) {
                auto neighbor = getNode(boss.a);
                if (neighbor != nullptr) {
                    neighborColors.insert(neighbor->color);  // to iste len s uzlom na druhej
                }  // strane hrany
            }
        }
        // po naplneni mame vektor farieb tak je nutne zafarbit jednotlive uzly
        auto color = 1;                                               // budeme skusat od najmensich farieb s tym ze testy ocakavaju ze
                                                                      // ze 0 je neofarbeny uzol
        while (neighborColors.find(color) != neighborColors.end()) {  // ak sa farba nachadza
            color++;                                                  // u nejakeho suseda nemozno
        }  // ju pouzit preto ju zvysujeme o 1
        active->color = color;
        active = active->next;

        if (color == graphDegree() + 1) {  // obmedzenie poctu farieb podla zadania
            return;
        }
    }
}

void Graph::clear() {
    Node* active = head;
    Node* tmp = head;

    while (active != nullptr) {  // prechod vsetkych uzlov postupne nullovanie
        tmp = active->next;
        delete active;
        active = tmp;
    }
    head = nullptr;
    tail = nullptr;

    edge_.clear();  // vyprazdni vektor obsahujuci hrany

    return;
}

/*** Konec souboru tdd_code.cpp ***/
