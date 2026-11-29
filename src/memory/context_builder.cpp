// src/memory/context_builder.cpp — YOU IMPLEMENT. Spec §4.4.

#include "memory/context_builder.h"
#include "util/min_heap.h"

// keep messages in the context as long as the tokens fit within budget
ContextPlan select_context(const std::vector<ContextItem>& items,
                           std::size_t budget, std::size_t keep_recent) {
    std::size_t total = 0;
    for (const ContextItem& item : items) {
        total += item.tokens;   // sum all tokens
    }

    std::vector<bool> keep(items.size(), true);  // messages to keep
    bool over_budget = total > budget;

    if (over_budget) {
        std::size_t recent_start = 0;
        if (keep_recent < items.size()) {   // make sure recent_start does not go negative
            recent_start = items.size() - keep_recent;  // recent_start: start of "untouchable" recent messages
        }
        MinHeap<std::pair<int, std::size_t>> heap;  // minheap ranked by rank first, age second
        for (std::size_t i = 0; i < recent_start; i++) {
            if (items[i].role == Role::System) { // never drop system messages
                continue;
            }
            if (items[i].pinned) {  // never drop pinned messages
                continue;
            }
            heap.push(std::pair<int, std::size_t>(drop_rank(items[i].role), i));   // add pair to heap
        }
        while (over_budget && !heap.empty()) {  // pop heap until tokens within budget or heap empty
            std::size_t idx = heap.pop().second;
            keep[idx] = false;  // set popped messages to "false" in keep vector
            total -= items[idx].tokens;
            over_budget = total > budget;
        }
    }
    ContextPlan plan;
    for (std::size_t i = 0; i < items.size(); i++) {
        if (keep[i]) {
            plan.keep.push_back(i); // add all "true" items from keep to plan
        }
    }
    plan.total_tokens = total;
    plan.over_budget = over_budget;
    return plan;
}
