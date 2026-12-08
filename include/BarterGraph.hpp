#ifndef BARTERGRAPH_HPP
#define BARTERGRAPH_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

class BarterGraph {
private:
    // Adjacency list: traderId -> list of traderIds whose items they want
    std::unordered_map<std::string, std::vector<std::string>> adjList;

    void dfsFindCycles(
        const std::string& startNode,
        const std::string& currentNode,
        std::unordered_set<std::string>& visited,
        std::vector<std::string>& currentPath,
        std::vector<std::vector<std::string>>& foundCycles
    ) const;

public:
    void addUser(const std::string& userId);
    void addTradeWant(const std::string& fromUserId, const std::string& toUserId);
    void displayGraph() const;

    // Finds trade cycles starting and ending at a given user
    std::vector<std::vector<std::string>> findCyclesForUser(const std::string& userId) const;
};

#endif