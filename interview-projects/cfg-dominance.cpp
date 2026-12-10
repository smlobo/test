#include "../C++/utilities.h"

#include <iostream>
#include <stack>
#include <unordered_set>
#include <vector>
#include <list>
#include <ranges>

void print_adj_list(const std::vector<std::list<unsigned>>& adj) {
    // iterate over blocks
    for (unsigned b = 0; b < adj.size(); b++) {
        std::cout << b << ": {";
        // iterate over edges
        for (unsigned to : adj[b]) {
            std::cout << to << ", ";
        }
        std::cout << "}\n";
    }
}

void get_postorder(const std::vector<std::list<unsigned>>& succ, 
    std::vector<bool>& visited, std::vector<unsigned>& postorder, 
    unsigned bNum) {

    // Previously visited
    if (visited[bNum]) {
        return;
    }

    visited[bNum] = true;
    for (unsigned to : succ[bNum]) {
        get_postorder(succ, visited, postorder, to);
    }

    postorder.emplace_back(bNum);
}

void get_rpo(const std::vector<std::list<unsigned>>& succ, 
    std::vector<unsigned>& rpo) {

    std::vector<bool> visited(succ.size(), false);

    // Run DFS
    std::vector<unsigned> postorder = {};
    get_postorder(succ, visited, postorder, 0);

    // Reverse postorder
    for (unsigned b : postorder | std::views::reverse) {
        rpo.emplace_back(b);
    }
}

unsigned intersect(const std::vector<unsigned>& rpo_num, 
    const std::vector<unsigned>& idom, unsigned p1, unsigned p2) {
    while (p1 != p2) {
        while (rpo_num[p1] > rpo_num[p2])
            p1 = idom[p1];
        while (rpo_num[p2] > rpo_num[p1])
            p2 = idom[p2];
    }
    return p1;
}

// Dominance test
bool dominates(const std::vector<unsigned>& idom, unsigned tgt, unsigned src) {
    while (true) {
        if (src == tgt)
            return true;
        if (src == 0)
            return false;
        src = idom[src];
    }
}

int main() {
    // Graph
    std::vector<std::list<unsigned>> succ(4, std::list<unsigned>{});
    succ[0].emplace_back(1);
    succ[1].emplace_back(2);
    succ[2].emplace_back(1);
    succ[2].emplace_back(3);

    // Build predecessors
    std::vector<std::list<unsigned>> pred = {};
    for (unsigned b = 0; b < succ.size(); b++) {
        pred.emplace_back(std::list<unsigned>{});
    }
    // iterate over blocks
    for (unsigned b = 0; b < pred.size(); b++) {
        // iterate over edges
        for (unsigned to : succ[b]) {
            pred[to].emplace_back(b);
        }
    }

    std::cout << "Successor list:\n";
    print_adj_list(succ);
    std::cout << "Predecessor list:\n";
    print_adj_list(pred);

    // RPO
    std::vector<unsigned> rpo = {};
    get_rpo(succ, rpo);
    std::vector<unsigned> rpo_num(succ.size(), 0);
    for (unsigned i = 0; i < rpo.size(); i++) {
        rpo_num[rpo[i]] = i;
    }
    std::cout << "RPO: " << rpo << "\n";
    std::cout << "RPO num: " << rpo_num << "\n";

    // Compute immediate dominators
    const int UNDEFINED = 1000;
    std::vector<unsigned> idom(succ.size(), UNDEFINED);
    idom[0] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        // Iterate in RPO
        for (unsigned b : rpo) {
            // Skip entry
            if (b == 0)
                continue;

            unsigned new_idom = UNDEFINED;
            for (unsigned p : pred[b]) {
                if (idom[p] == UNDEFINED)
                    continue;   // skip it
                if (new_idom == UNDEFINED)
                    new_idom = p;
                else
                    new_idom = intersect(rpo_num, idom, p, new_idom);
            }
            if (idom[b] != new_idom) {
                idom[b] = new_idom;
                changed = true;
            }
        }
    }
    std::cout << "Immediate Dominators: " << idom << "\n";

    // Back edges
    std::vector<std::pair<unsigned, unsigned>> back_edges = {};
    for (unsigned b = 0; b < succ.size(); b++) {
        for (unsigned to : succ[b]) {
            if (dominates(idom, to, b))
                back_edges.emplace_back(b, to);
        }
    }
    std::cout << "Back edges: " << back_edges << "\n";

    // Collect each (the sole) back edge body
    const std::pair<unsigned, unsigned>& back_edge = back_edges.back();
    std::unordered_set<unsigned> body = {back_edge.second};
    std::stack<unsigned> worklist;
    worklist.push(back_edge.first);
    while (!worklist.empty()) {
        unsigned n = worklist.top();
        worklist.pop();
        if (!body.contains(n)) {
            body.emplace(n);
            for (unsigned p : pred[n])
                worklist.push(p);
        }
    }
    std::cout << "Loop body: " << body << "\n";
}
