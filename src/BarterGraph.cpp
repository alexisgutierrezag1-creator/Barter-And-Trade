/*
 * File: src/BarterGraph.cpp
 * Responsibility: Directed want graph and DFS cycle detector
 * Complexity: time O(V + E) per search path (up to cycle enumeration on dense graphs); space O(V + E)
 */
#include "../include/BarterGraph.hpp"
#include <iostream>
#include <algorithm>

void BarterGraph::addUser(const std::string& userId) {
    if (adjList.find(userId) == adjList.end()) {
        adjList[userId] = {};
    }
}

void BarterGraph::addTradeWant(const std::string& fromUserId, const std::string& toUserId) {
    addUser(fromUserId);
    addUser(toUserId);

    // Avoid self-loops or duplicate edges
    if (fromUserId == toUserId) {
        return;
    }

    auto& neighbors = adjList[fromUserId];
    if (std::find(neighbors.begin(), neighbors.end(), toUserId) == neighbors.end()) {
        neighbors.push_back(toUserId);
    }
}

void BarterGraph::displayGraph() const {
    std::cout << "\n--- Barter Trade Graph (Wants Edges) ---\n";
    for (const auto& pair : adjList) {
        std::cout << pair.first << " wants items from -> ";
        if (pair.second.empty()) {
            std::cout << "[none]";
        } else {
            for (size_t i = 0; i < pair.second.size(); ++i) {
                std::cout << pair.second[i];
                if (i + 1 < pair.second.size()) {
                    std::cout << ", ";
                }
            }
        }
        std::cout << "\n";
    }
}

void BarterGraph::dfsFindCycles(
    const std::string& startNode,
    const std::string& currentNode,
    std::unordered_set<std::string>& visited,
    std::vector<std::string>& currentPath,
    std::vector<std::vector<std::string>>& foundCycles
) const {
    auto it = adjList.find(currentNode);
    if (it == adjList.end()) {
        return;
    }

    for (const std::string& nextNode : it->second) {
        if (nextNode == startNode && currentPath.size() >= 2) {
            // Complete trade cycle found (at least 2 users swapping)
            std::vector<std::string> cycle = currentPath;
            cycle.push_back(startNode);
            foundCycles.push_back(cycle);
        } else if (visited.find(nextNode) == visited.end()) {
            visited.insert(nextNode);
            currentPath.push_back(nextNode);

            dfsFindCycles(startNode, nextNode, visited, currentPath, foundCycles);

            currentPath.pop_back();
            visited.erase(nextNode);
        }
    }
}

std::vector<std::vector<std::string>> BarterGraph::findCyclesForUser(const std::string& userId) const {
    std::vector<std::vector<std::string>> foundCycles;
    if (adjList.find(userId) == adjList.end()) {
        return foundCycles;
    }

    std::unordered_set<std::string> visited;
    std::vector<std::string> currentPath;

    visited.insert(userId);
    currentPath.push_back(userId);

    dfsFindCycles(userId, userId, visited, currentPath, foundCycles);
    return foundCycles;
}